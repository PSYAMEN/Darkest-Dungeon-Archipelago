
from typing import TYPE_CHECKING

from .Items import item_usefulness, PROGRESSION

if TYPE_CHECKING:
    from . import DarkestDungeonWorld


def set_rules(world: "DarkestDungeonWorld") -> None:

    multiworld = world.multiworld
    player = world.player
    enabled = world.enabled_location_names

    def get_location(name: str):
        return multiworld.get_location(name, player)

    # =========================
    # HELPER FUNCTIONS
    # =========================

    def has_item(state, item_name: str, count: int = 1) -> bool:
        return state.count(item_name, player) >= count

    def has_upgrade(state, upgrade_name: str, count: int = 1) -> bool:
        return state.count(upgrade_name, player) >= count

    # =========================
    # BUILDING UPGRADE RULES
    # =========================
    # Upgrade N of a track needs N-1 copies of that track's item. Only the tracks the sheet marks as
    # Progression get this rule: Archipelago only counts progression items in `state`, so a rule on a
    # "Useful" item could never be satisfied and would make those locations unreachable.

    building_upgrades = {
        "Tavern (Bar) - Upgrade": 6,
        "Tavern (Gambling) - Upgrade": 6,
        "Tavern (Brothel) - Upgrade": 6,

        "Stage Coach (Network) - Upgrade": 5,
        "Stage Coach (Barracks) - Upgrade": 5,
        "Stage Coach (Recruits) - Upgrade": 3,

        "Nomad Wagon (Size) - Upgrade": 4,
        "Nomad Wagon (Network) - Upgrade": 5,

        "Survivalist (Bonfire) - Upgrade": 5,

        "Blacksmith (Weaponsmithing) - Upgrade": 4,
        "Blacksmith (Armorsmithing) - Upgrade": 4,
        "Blacksmith (Furnace) - Upgrade": 5,

        "Guild (Instructor) - Upgrade": 4,
        "Guild (Training) - Upgrade": 5,

        "Sanitarium (Treatment) - Upgrade": 5,
        "Sanitarium (Medical) - Upgrade": 5,
        "Sanitarium (Cells) - Upgrade": 4,

        "Abbey (Cloister) - Upgrade": 6,
        "Abbey (Transept) - Upgrade": 6,
        "Abbey (Penance) - Upgrade": 6,
    }

    for upgrade_name, max_level in building_upgrades.items():

        if item_usefulness.get(upgrade_name) != PROGRESSION:
            continue

        for level in range(2, max_level + 1):

            location_name = upgrade_name.replace(
                " - Upgrade",
                f" - Upgrade {level}"
            )

            if location_name not in enabled:
                continue

            get_location(location_name).access_rule = (
                lambda state, name=upgrade_name, required=level - 1:
                has_upgrade(state, name, required)
            )

    # =========================
    # BOSS PROGRESSION
    # =========================
    # location boss name -> prefix of its credit items ("<prefix> Credit - <n>")
    bosses = {
        "Necromancer": "Necromancer",
        "Prophet": "Prophet",
        "Hag": "Hag",
        "Brigand Pounder": "Pounder",
        "Swine Prince": "Swine",
        "Flesh Prince": "Flesh",
        "Siren": "Siren",
        "Crew": "Crew",
    }

    # Credits only gate bosses if they are actually in the pool.
    # Tier 1 (Apprentice) is always open, tier 2 (Veteran) needs the boss's Credit - 1 and tier 3 (Champion)
    # needs Credit - 2. Credit - 3 is a spare (keeps items == locations) except where a dependent boss needs it.
    tiers = {"Apprentice": 1, "Veteran": 2, "Champion": 3}

    # Some bosses are locked behind another boss: boss -> credit prefix of the boss it depends on.
    # Tier N of the dependent boss needs the other boss's Credit - N (Prophet 1 needs Necromancer 1,
    # Prophet 2 needs Prophet 1 + Necromancer 2, Prophet 3 needs Prophet 2 + Necromancer 3).
    boss_depends_on = {
        "Prophet": "Necromancer",
        "Crew": "Siren",
        "Brigand Pounder": "Hag",
    }

    if world.options.boss_credits.value:
        for boss, prefix in bosses.items():

            for tier, number in tiers.items():

                name = f"Defeat {boss} - {tier}"

                if name not in enabled:
                    continue

                needs = []
                if number >= 2:
                    needs.append(f"{prefix} Credit - {number - 1}")
                if boss in boss_depends_on:
                    needs.append(f"{boss_depends_on[boss]} Credit - {number}")

                if needs:
                    get_location(name).access_rule = (
                        lambda state, req=tuple(needs): all(has_item(state, n) for n in req)
                    )

    # =========================
    # BOSS TRINKETS
    # =========================
    # Sheet: "Crew's Bell - Beat Crew 3" etc. The trinket drops on the third (Champion) tier,
    # so it has exactly the Champion location's requirement. Vvulf has no tier in the sheet.
    boss_trinkets = {
        "Find Crew's Bell": "Crew",
        "Find Flesh's Heart": "Flesh Prince",
        "Find Fuseman's Matchstick": "Brigand Pounder",
        "Find Hag's Ladle": "Hag",
        "Find Necromancer's Collar": "Necromancer",
        "Find Prophet's Eye": "Prophet",
        "Find Siren's Conch": "Siren",
        "Find Wilbur's Flag": "Swine Prince",
    }

    for trinket, boss in boss_trinkets.items():

        if trinket not in enabled:
            continue

        get_location(trinket).access_rule = get_location(f"Defeat {boss} - Champion").access_rule

    # =========================
    # DARKEST DUNGEON
    # =========================

    for assault in range(2, 4) if world.options.dd_credits.value else []:

        get_location(f"Complete Darkest Dungeon Assault {assault}").access_rule = (
            lambda state, required=assault - 1:
            has_item(
                state,
                f"Darkest Dungeon Assault Credit - {required}"
            )
        )

    # =========================
    # VICTORY CONDITIONS
    # =========================
    # The completion condition is only the *logic* check "can this seed be finished at all".
    # The game itself reports victory to the server when the mod sends the goal status.

    if world.options.goal.value == world.options.goal.option_darkest_dungeon:

        final = "Complete Darkest Dungeon Assault 3"
        multiworld.completion_condition[player] = lambda state: state.can_reach_location(final, player)

    else:  # all bosses

        champion_locations = [f"Defeat {boss} - Champion" for boss in bosses if f"Defeat {boss} - Champion" in enabled]
        multiworld.completion_condition[player] = lambda state: all(
            state.can_reach_location(name, player) for name in champion_locations
        )
