from typing import Any, Dict

from BaseClasses import (
    Item,
    Region,
    Entrance,
    Location,
    ItemClassification
)

from worlds.AutoWorld import World
from worlds.LauncherComponents import Component, Type, components, launch as launch_component

from .Items import (
    item_list,
    item_groups,
    item_usefulness,
    PROGRESSION,
    USEFUL,
    ItemType,
    filler_item_names,
    FILLER_ID_OFFSET
)

from .Locations import (
    location_list,
    location_name_to_id,
    location_name_groups,
    LocationType
)

from .Regions import Regions

from .Options import DarkestDungeonOptions

from .Rules import set_rules



def launch_client(*args: str) -> None:
    from .Client import launch
    launch_component(launch, name="Darkest Dungeon Client", args=args)


components.append(Component("Darkest Dungeon Client", func=launch_client, component_type=Type.CLIENT,
                            game_name="Darkest Dungeon"))

# The four Shrieker's Prize rewards live in the Weald but are not boss trinkets.
SHRIEKER_TRINKETS = {
    "Callous Talon",
    "Distended Crowseye",
    "Molted Tailfeather",
    "Molted Wingfeather",
}

DUNGEON_TAGS = ("ruins", "weald", "warrens", "cove", "brigands")


class DarkestDungeonWorld(World):

    game = "Darkest Dungeon"

    topology_present = True

    options_dataclass = DarkestDungeonOptions
    options: DarkestDungeonOptions

    # --------------------------------------------------
    # ITEM AND LOCATION IDS
    # --------------------------------------------------

    item_name_to_id = {
        **{
            item.name: 2006000 + index
            for index, item in enumerate(item_list)
        },
        **{
            name: 2006000 + FILLER_ID_OFFSET + index
            for index, name in enumerate(filler_item_names)
        },
    }

    location_name_to_id = location_name_to_id

    item_name_groups = item_groups
    location_name_groups = location_name_groups

    # --------------------------------------------------
    # SHARED ENABLE LOGIC
    # Items and locations are filtered by the SAME helpers so the two lists
    # cannot drift apart when an option is switched off.
    # --------------------------------------------------

    def dungeon_enabled(self, tags) -> bool:

        dungeon_options = {
            "ruins": self.options.ruins,
            "weald": self.options.weald,
            "warrens": self.options.warrens,
            "cove": self.options.cove,
            "brigands": self.options.brigands,
        }

        return all(
            bool(dungeon_options[tag].value)
            for tag in tags
            if tag in dungeon_options
        )

    def building_enabled(self, name: str) -> bool:

        building_options = {
            "Tavern": self.options.tavern,
            "Stage Coach": self.options.stage_coach,
            "Nomad Wagon": self.options.nomad_wagon,
            "Survivalist": self.options.survivalist,
            "Blacksmith": self.options.blacksmith,
            "Guild": self.options.guild,
            "Sanitarium": self.options.sanitarium,
            "Abbey": self.options.abbey,
        }

        for building, option in building_options.items():
            if name.startswith(building):
                return bool(option.value)

        return False

    def trinket_enabled(self, name: str, tracker_strings) -> bool:

        name = name.removeprefix("Find ")
        tags = {tag.lower() for tag in (tracker_strings or [])}

        if "shuffler" in tags:
            return bool(self.options.shuffler_trinkets.value)

        if "ancestor" in tags:
            return bool(self.options.ancestor_trinkets.value)

        if name in SHRIEKER_TRINKETS:
            return bool(self.options.shrieker_trinkets.value) and self.dungeon_enabled(tags)

        if "miniboss" in tags:
            return bool(self.options.mini_boss_trinkets.value) and self.dungeon_enabled(tags)

        if tags & set(DUNGEON_TAGS):
            return bool(self.options.boss_trinkets.value) and self.dungeon_enabled(tags)

        return True

    def location_enabled(self, location_data) -> bool:

        if location_data.type == LocationType.BuildingUpgrade:
            return self.building_enabled(location_data.name)

        if location_data.type == LocationType.Lore:
            return bool(self.options.lore.value)

        if location_data.type == LocationType.Trinket:
            return self.trinket_enabled(location_data.name, location_data.tracker_strings)

        if location_data.type == LocationType.Boss:
            return self.dungeon_enabled(location_data.tracker_strings)

        return True

    def item_enabled(self, item_name: str) -> bool:

        item_data = next(
            (item for item in item_list if item.name == item_name),
            None
        )

        if item_data is None:
            return False

        if item_data.type == ItemType.BuildingUpgrade:
            return self.building_enabled(item_name)

        if item_data.type == ItemType.Lore:
            return bool(self.options.lore.value)

        if item_data.type == ItemType.BossCredit:
            return bool(self.options.boss_credits.value) and self.dungeon_enabled(item_data.tracker_strings)

        if item_data.type == ItemType.DDAssaultCredit:
            return bool(self.options.dd_credits.value)

        if item_data.type == ItemType.Trinket:
            return self.trinket_enabled(item_name, item_data.tracker_strings)

        return True

    # --------------------------------------------------
    # EARLY GENERATION
    # --------------------------------------------------

    def generate_early(self):

        self.enabled_items = [
            item for item in item_list
            if self.item_enabled(item.name)
        ]

        self.enabled_locations = [
            location for location in location_list
            if self.location_enabled(location)
        ]

        # Used by Rules.py so it never touches a location that was switched off.
        self.enabled_location_names = {
            location.name for location in self.enabled_locations
        }

    # --------------------------------------------------
    # CREATE REGIONS
    # --------------------------------------------------

    def create_regions(self):

        # Menu
        menu = Region(
            "Menu",
            self.player,
            self.multiworld
        )

        self.multiworld.regions.append(menu)

        # Create all regions
        for region_data in Regions.all_regions:

            region = Region(
                region_data.full_name,
                self.player,
                self.multiworld
            )

            self.multiworld.regions.append(region)

            # Connect Menu to every region
            entrance = Entrance(
                self.player,
                f"Enter {region_data.full_name}",
                menu
            )

            menu.exits.append(entrance)
            entrance.connect(region)

        # Create locations
        for location_data in self.enabled_locations:

            # Find the appropriate region
            region_name = None

            # Specific dungeon regions take priority
            for tag in location_data.tracker_strings:

                region_data = Regions.get_from_short_name(tag)

                if region_data is not None:
                    region_name = region_data.full_name
                    break

            # General trinkets
            if region_name is None:

                if "trinket" in location_data.tracker_strings:
                    region_name = Regions.trinkets.full_name

            # Lore
            if region_name is None:

                if "lore" in location_data.tracker_strings:
                    region_name = Regions.lore.full_name

            # Building locations
            if region_name is None:

                building_tags = [
                    "coach",
                    "wagon",
                    "sanitarium",
                    "blacksmith",
                    "tavern",
                    "abbey",
                    "guild",
                    "survivalist"
                ]

                for tag in building_tags:

                    if tag in location_data.tracker_strings:
                        region_data = Regions.get_from_short_name(tag)

                        if region_data:
                            region_name = region_data.full_name
                            break

            if region_name is None:
                raise Exception(
                    f"Could not assign location: {location_data.name}"
                )

            region = self.multiworld.get_region(
                region_name,
                self.player
            )

            location = Location(
                self.player,
                location_data.name,
                location_name_to_id[location_data.name],
                region
            )

            region.locations.append(location)

    # --------------------------------------------------
    # CREATE ITEMS
    # --------------------------------------------------

    def create_items(self):

        pool = []

        for item_data in self.enabled_items:

            for _ in range(item_data.count):

                pool.append(
                    self.create_item(item_data.name)
                )

        # Options can remove items without removing the matching locations
        # (and the other way round). Balance the pool so fill always works.
        location_count = len(self.enabled_locations)

        if len(pool) < location_count:

            for _ in range(location_count - len(pool)):
                pool.append(self.create_filler())

        elif len(pool) > location_count:

            excess = len(pool) - location_count

            removable = [item for item in pool if not item.advancement]
            self.random.shuffle(removable)
            # drop plain filler first, "useful" items only if that is not enough
            removable.sort(key=lambda item: item.useful)

            if len(removable) < excess:
                raise Exception(
                    f"Darkest Dungeon: {excess} more items than locations "
                    f"and only {len(removable)} non-progression items to drop."
                )

            for item in removable[:excess]:
                pool.remove(item)

        self.multiworld.itempool += pool

    # --------------------------------------------------
    # CREATE ITEM
    # --------------------------------------------------

    def create_item(self, name):

        classification = ItemClassification.filler

        # Usefulness comes from the sheet (see Items.py): progression / useful / filler.
        usefulness = item_usefulness.get(name, "filler")

        # Boss credit 3 is the spare credit: it only counts as progression when the goal is "all bosses".
        if (name.endswith(" Credit - 3") and usefulness == USEFUL
                and self.options.goal.value == self.options.goal.option_all_bosses):
            usefulness = PROGRESSION

        if usefulness == PROGRESSION:
            classification = ItemClassification.progression
        elif usefulness == USEFUL:
            classification = ItemClassification.useful

        return Item(
            name,
            classification,
            self.item_name_to_id[name],
            self.player
        )

    def get_filler_item_name(self) -> str:
        return self.random.choice(filler_item_names)

    # --------------------------------------------------
    # RULES
    # --------------------------------------------------

    def set_rules(self):
        set_rules(self)

    # --------------------------------------------------
    # SLOT DATA (what the in-game mod needs to know about this seed)
    # --------------------------------------------------

    def fill_slot_data(self) -> Dict[str, Any]:

        data = self.options.as_dict(*DarkestDungeonOptions.__annotations__.keys())
        data["world_version"] = self.world_version.as_simple_string()

        return data
