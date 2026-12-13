"""Darkest Dungeon text client.

Connects to an Archipelago server as a Darkest Dungeon slot, keeps track of received items and checked
locations, and talks to the game side through two plain files in a "bridge" folder:

    to_game.json     written by this client whenever something changes (connection state, received items,
                     checked locations, slot data). The game side only ever reads it.
    from_game.jsonl  appended to by the game side, one JSON object per line:
                         {"cmd": "check", "location": "Tavern (Bar) - Upgrade 1"}
                         {"cmd": "check", "locations": ["...", "..."]}      (names or numeric ids)
                         {"cmd": "goal"}

You can drive it by hand too: type /check, /goal, /items, /missing, /status in the client window.
"""
import asyncio
import json
import logging
import os
import typing
from collections import Counter
from pathlib import Path

import Utils
from CommonClient import (ClientCommandProcessor, CommonContext, get_base_parser, gui_enabled, handle_url_arg,
                          logger, server_loop)
from MultiServer import mark_raw
from NetUtils import ClientStatus

from .Locations import location_name_to_id

GAME = "Darkest Dungeon"
BRIDGE_VERSION = 1
DEFAULT_BRIDGE_DIR = Path.home() / "darkest_ap_bridge"


def match_locations(query: str, names: typing.Iterable[str]) -> typing.List[str]:
    """Exact (case-insensitive) match wins; otherwise every name containing all the words of the query."""
    names = list(names)
    q = query.strip().lower()
    exact = [n for n in names if n.lower() == q]
    if exact:
        return exact
    words = q.split()
    return [n for n in names if all(w in n.lower() for w in words)] if words else []


class DarkestDungeonCommandProcessor(ClientCommandProcessor):

    def _cmd_status(self) -> bool:
        """Show connection state, goal and check progress."""
        ctx: DarkestDungeonContext = self.ctx
        if ctx.slot is None:
            self.output("Not connected.")
            return True
        total = len(ctx.server_locations)
        self.output(f"Connected as {ctx.player_names.get(ctx.slot, '?')} (slot {ctx.slot}, seed {ctx.seed_name}).")
        self.output(f"Locations checked: {len(ctx.checked_locations)} / {total}.")
        self.output(f"Items received: {len(ctx.items_received)}.")
        self.output(f"Goal reported: {'yes' if ctx.goal_sent else 'no'}.")
        self.output(f"Bridge folder: {ctx.bridge_dir}")
        return True

    def _cmd_items(self) -> bool:
        """List the items received so far, with counts."""
        ctx: DarkestDungeonContext = self.ctx
        if not ctx.items_received:
            self.output("No items received yet.")
            return True
        for name, count in sorted(ctx.item_counts().items()):
            self.output(f"  {count} x {name}")
        return True

    @mark_raw
    def _cmd_missing(self, filter: str = "") -> bool:
        """List locations not checked yet. Optional text filters the list: /missing necromancer"""
        ctx: DarkestDungeonContext = self.ctx
        names = sorted(ctx.location_names.lookup_in_game(loc) for loc in ctx.missing_locations)
        if filter.strip():
            names = match_locations(filter, names)
        for name in names[:60]:
            self.output(f"  {name}")
        if len(names) > 60:
            self.output(f"  ... and {len(names) - 60} more (add a filter)")
        if not names:
            self.output("Nothing matches.")
        return True

    @mark_raw
    def _cmd_check(self, location: str = "") -> bool:
        """Manually send a location check (for testing without the game): /check Tavern (Bar) - Upgrade 1"""
        ctx: DarkestDungeonContext = self.ctx
        if not location.strip():
            self.output("Usage: /check <location name or unique part of it>")
            return False
        Utils.async_start(ctx.check_by_name(location))
        return True

    def _cmd_goal(self) -> bool:
        """Tell the server you completed your goal."""
        Utils.async_start(self.ctx.send_goal())
        return True

    def _cmd_bridge(self) -> bool:
        """Show where the bridge files live."""
        ctx: DarkestDungeonContext = self.ctx
        self.output(f"Client -> game : {ctx.bridge_dir / 'to_game.json'}")
        self.output(f"Game -> client : {ctx.bridge_dir / 'from_game.jsonl'}")
        return True


class DarkestDungeonContext(CommonContext):
    command_processor = DarkestDungeonCommandProcessor
    game = GAME
    items_handling = 0b111  # items from other worlds, from our own world, and starting items
    want_slot_data = True

    def __init__(self, server_address: typing.Optional[str], password: typing.Optional[str],
                 bridge_dir: typing.Union[str, Path] = DEFAULT_BRIDGE_DIR) -> None:
        super().__init__(server_address, password)
        self.bridge_dir = Path(bridge_dir)
        self.bridge_dir.mkdir(parents=True, exist_ok=True)
        self.slot_data: typing.Dict[str, typing.Any] = {}
        self.goal_sent = False
        self.bridge_task: typing.Optional[asyncio.Task] = None
        self._from_game_offset = 0

    # -- connection ------------------------------------------------------------------------------------

    async def server_auth(self, password_requested: bool = False) -> None:
        if password_requested and not self.password:
            await super().server_auth(password_requested)
        await self.get_username()
        await self.send_connect()

    def on_package(self, cmd: str, args: dict) -> None:
        if cmd == "Connected":
            self.slot_data = args.get("slot_data", {})
            self.goal_sent = False
            logger.info(f"Connected. Seed options: {self.slot_data}")
            self.write_bridge_state()
            if self.bridge_task is None or self.bridge_task.done():
                self.bridge_task = asyncio.create_task(self.watch_bridge(), name="bridge watcher")
        elif cmd == "ReceivedItems":
            start = args["index"]
            for offset, item in enumerate(args["items"]):
                name = self.item_names.lookup_in_slot(item[0], self.slot)
                sender = self.player_names.get(item[2], "?")
                where = self.location_names.lookup_in_slot(item[1], item[2]) if item[1] > 0 else "start"
                logger.info(f"[#{start + offset + 1}] Received {name} from {sender} ({where})")
            self.write_bridge_state()
        elif cmd == "RoomUpdate":
            self.write_bridge_state()

    async def disconnect(self, allow_autoreconnect: bool = False) -> None:
        await super().disconnect(allow_autoreconnect)
        self.write_bridge_state()

    async def shutdown(self) -> None:
        if self.bridge_task:
            self.bridge_task.cancel()
        await super().shutdown()

    # -- state -------------------------------------------------------------------------------------------

    def item_counts(self) -> typing.Dict[str, int]:
        return dict(Counter(self.item_names.lookup_in_slot(i.item, self.slot) for i in self.items_received))

    def bridge_state(self) -> dict:
        connected = self.slot is not None
        items = []
        if connected:
            for index, item in enumerate(self.items_received):
                items.append({
                    "index": index,
                    "item": self.item_names.lookup_in_slot(item.item, self.slot),
                    "item_id": item.item,
                    "from": self.player_names.get(item.player, "?"),
                    "location": (self.location_names.lookup_in_slot(item.location, item.player)
                                 if item.location > 0 else None),
                    "flags": item.flags,
                })
        return {
            "bridge_version": BRIDGE_VERSION,
            "connected": connected,
            "slot": self.slot,
            "slot_name": self.player_names.get(self.slot) if connected else None,
            "seed_name": self.seed_name,
            "slot_data": self.slot_data,
            "item_count": len(items),
            "items": items,
            "item_totals": self.item_counts() if connected else {},
            "checked_locations": (sorted(self.location_names.lookup_in_game(loc) for loc in self.checked_locations)
                                  if connected else []),
            "goal_reported": self.goal_sent,
        }

    def write_bridge_state(self) -> None:
        """Atomic write, so the game side never reads half a file."""
        target = self.bridge_dir / "to_game.json"
        tmp = target.with_suffix(".tmp")
        tmp.write_text(json.dumps(self.bridge_state(), indent=2), encoding="utf-8")
        os.replace(tmp, target)

    # -- actions -----------------------------------------------------------------------------------------

    def resolve_locations(self, entries: typing.Iterable[typing.Union[str, int]]) -> typing.List[int]:
        """Names (exact or unique partial match) or numeric ids -> location ids. Unknown entries are reported."""
        ids: typing.List[int] = []
        for entry in entries:
            if isinstance(entry, int):
                ids.append(entry)
                continue
            if str(entry).isdigit():
                ids.append(int(entry))
                continue
            found = match_locations(str(entry), location_name_to_id)
            if len(found) == 1:
                ids.append(location_name_to_id[found[0]])
            elif not found:
                logger.warning(f"No location matches '{entry}'.")
            else:
                shown = ", ".join(found[:6]) + (" ..." if len(found) > 6 else "")
                logger.warning(f"'{entry}' is ambiguous ({len(found)} matches): {shown}")
        return ids

    async def send_checks(self, ids: typing.Iterable[int]) -> typing.Set[int]:
        ids = set(ids)
        outside = ids - self.server_locations
        for loc in sorted(outside):
            logger.info(f"Skipped {self.location_names.lookup_in_game(loc)}: not part of this seed.")
        new = await self.check_locations(ids & self.server_locations)
        for loc in sorted(new):
            logger.info(f"Checked: {self.location_names.lookup_in_game(loc)}")
        return new

    async def check_by_name(self, query: str) -> typing.Set[int]:
        if self.slot is None:
            logger.warning("Not connected.")
            return set()
        return await self.send_checks(self.resolve_locations([query]))

    async def send_goal(self) -> None:
        if self.slot is None:
            logger.warning("Not connected.")
            return
        await self.send_msgs([{"cmd": "StatusUpdate", "status": ClientStatus.CLIENT_GOAL}])
        self.goal_sent = True
        self.write_bridge_state()
        logger.info("Goal reported to the server.")

    # -- game -> client ------------------------------------------------------------------------------------

    async def handle_game_message(self, message: dict) -> None:
        cmd = message.get("cmd")
        if cmd == "check":
            entries = message.get("locations") or [message.get("location") or message.get("location_id")]
            await self.send_checks(self.resolve_locations([e for e in entries if e is not None]))
        elif cmd == "goal":
            await self.send_goal()
        else:
            logger.warning(f"Unknown bridge command: {message}")

    async def watch_bridge(self) -> None:
        """Tail from_game.jsonl. Lines are only consumed while connected, so nothing is lost offline."""
        path = self.bridge_dir / "from_game.jsonl"
        while True:
            await asyncio.sleep(0.5)
            if self.slot is None:
                continue
            try:
                size = path.stat().st_size
            except FileNotFoundError:
                self._from_game_offset = 0
                continue
            if size < self._from_game_offset:  # file was truncated or replaced
                self._from_game_offset = 0
            if size == self._from_game_offset:
                continue
            with open(path, "rb") as handle:
                handle.seek(self._from_game_offset)
                data = handle.read()
            end = data.rfind(b"\n")
            if end < 0:  # the game is mid-write; wait for the newline
                continue
            self._from_game_offset += end + 1
            for line in data[:end + 1].decode("utf-8", "replace").splitlines():
                if not line.strip():
                    continue
                try:
                    message = json.loads(line)
                except ValueError:
                    logger.warning(f"Ignoring malformed bridge line: {line[:80]}")
                    continue
                await self.handle_game_message(message)

    def run_gui(self) -> None:
        from kvui import GameManager

        class DarkestDungeonManager(GameManager):
            logging_pairs = [("Client", "Archipelago")]
            base_title = "Archipelago Darkest Dungeon Client"

        self.ui = DarkestDungeonManager(self)
        self.ui_task = asyncio.create_task(self.ui.async_run(), name="UI")


def launch(*launch_args: str) -> None:
    async def main(args) -> None:
        ctx = DarkestDungeonContext(args.connect, args.password, args.bridge_dir)
        ctx.auth = args.name
        ctx.server_task = asyncio.create_task(server_loop(ctx), name="server loop")
        if gui_enabled:
            ctx.run_gui()
        ctx.run_cli()
        await ctx.exit_event.wait()
        await ctx.shutdown()

    import colorama

    parser = get_base_parser(description="Darkest Dungeon Archipelago client.")
    parser.add_argument("--name", default=None, help="Slot name to connect as.")
    parser.add_argument("--bridge-dir", dest="bridge_dir",
                        default=os.environ.get("DD_AP_BRIDGE_DIR", str(DEFAULT_BRIDGE_DIR)),
                        help="Folder for the files shared with the game (default: ~/darkest_ap_bridge).")
    parser.add_argument("url", nargs="?", help="Archipelago connection url")
    args = parser.parse_args(launch_args)
    args = handle_url_arg(args, parser=parser)

    colorama.just_fix_windows_console()
    asyncio.run(main(args))
    colorama.deinit()


if __name__ == "__main__":
    logging.getLogger().setLevel(logging.INFO)
    import sys
    launch(*sys.argv[1:])
