import json
from typing import Dict, List, Any, Union
from BaseClasses import Region, Location, Item, Tutorial, ItemClassification
from Options import OptionError
from worlds.AutoWorld import World, WebWorld
from .Items import ItemType, base_id, item_list, item_groups
from .Locations import LocationType,location_list,location_groups
from .Rules import DarkestRules
from .Options import DarkestOptions, option_groups
import os

class DarkestItem(Item):
    game: str = "Darkest Dungeon"

class DarkestLocation(Location):
    game: str = "Darkest Dungeon"

class DarkestWeb(WebWorld):
    tutorials=[
        
    ]
    option_groups = option_groups

class DarkestWorld(World):
    
    game = "Darkest Dungeon"
    web = DarkestWeb()

    item_name_to_id = {item.name: (base_id + index) for index, item in enumerate(item_list)}
    location_name_to_id = {loc.name: (base_id + index) for index, loc in enumerate(location_list)}

    item_name_groups = item_groups
    item_name_groups = item_groups
    location_name_groups = location_groups
    options_dataclass = DarkestOptions
    options: DarkestOptions

    required_client_version = (0, 6, 7)

    dd_can_gen_without_yaml = False


    def __init__(self, multiworld, player):
        super(DarkestWorld, self).__init__(multiworld, player)

        self.skipped_location_types: List[LocationType] = []

        self.item_classifications: Dict[ItemType, Union[ItemClassification, None]] = {}
        self.item_classifications[ItemType.BuildingUpgrade] = ItemClassification.progression
        self.item_classifications[ItemType.BossCredit] = ItemClassification.progression
        self.item_classifications[ItemType.DDAssaultCredit] = ItemClassification.progression
        self.item_classifications[ItemType.Trinket] = ItemClassification.useful
        self.item_classifications[ItemType.Lore] = ItemClassification.filler

        self.game_id_to_long: Dict[str, int] = {}


    def set_rules(self):
        DarkestRules(self).set_rules()

    def create_item(self,name: str) -> DarkestItem:
        item_id: int = self.item_name_to_id[name]
        id = item_id - base_id
        classification = ItemClassification.filler
        if self.item_classifications[item_list[id].type] != None:
            classification = self.item_classifications[item_list[id].type]

        return DarkestItem(name, classification, item_id, self.player)

    def create_location(self,name: str,region: Region) -> DarkestLocation:
        return DarkestLocation(self.player,name,self.location_name_to_id[name],region)
    
    def create_event(self, event: str):
        return DarkestItem(event, ItemClassification.progression_skip_balancing, None, self.player)
    
    def create_items(self):
        pool=[]
        #ADD ITEMS
        for item in item_list:
            valid=False
            if item.type==ItemType.BossCredit:
                for tag in item.tracker_strings:
                    if tag in self.options.bosses.value:
                        valid=True
            if item.type==ItemType.BuildingUpgrade:
                for tag in item.tracker_strings:
                    if tag in self.options.buildings.value:
                        valid=True
            if item.type==ItemType.Lore:
                if bool(self.options.lore.value):
                    valid=True
            if item.type==ItemType.DDAssaultCredit:
                if bool(self.options.ddcredit.value):
                    valid=True
            if item.type==ItemType.Trinket:    
                for tag in item.tracker_strings:
                    if tag in self.options.trinkets.value:
                        valid=True   
            if valid:
                for _ in range(item.count):
                    pool.append(self.create_item(item.name))
        
        self.multiworld.itempool += pool

        self.created_item_names = {i.name for i in pool}

        self.generated_locations=[]
        ##ADD LOCATIONS
        region = Region("Menu", self.player, self.multiworld)
        for location in location_list: 
            valid=False
            if location.type==LocationType.Boss:
                for tag in location.tracker_strings:
                    if tag in self.options.bosses.value:
                        valid=True
            if location.type==LocationType.BuildingUpgrade:
                for tag in location.tracker_strings:
                    if tag in self.options.buildings.value:
                        valid=True
            if location.type==LocationType.Lore:
                if bool(self.options.lore.value):
                    valid=True
            if location.type==LocationType.DDAssault:
                if bool(self.options.ddcredit.value):
                    valid=True
            if location.type==LocationType.Trinket:    
                for tag in location.tracker_strings:
                    if tag in self.options.trinkets.value:
                        valid=True   
            if valid:
                region.locations.append(self.create_location(location.name,region))
                self.generated_locations.append(location.name)
        self.multiworld.regions.append(region)

        
        if self.options.goal.value == 0:
            goal_names = ["Complete Darkest Dungeon Assault 4"]
        else:
            goal_names = [
                "Defeat Crew - 3", "Defeat Siren - 3", "Defeat Hag - 3",
                "Defeat Pounder - 3", "Defeat Necromancer - 3", "Defeat Prophet - 3",
                "Defeat Swine - 3", "Defeat Flesh - 3", "Defeat Vvulf",
            ]

        victory = DarkestLocation(self.player, "Victory", None, region)   # address None = event
        victory.access_rule = lambda state, names=goal_names: all(
            state.can_reach_location(n, self.player) for n in names
        )
        region.locations.append(victory)
        victory.place_locked_item(self.create_event("Victory"))

        self.multiworld.completion_condition[self.player] = lambda state: state.has("Victory", self.player)

        
    
    def generate_early(self):
        re_gen_passthrough = getattr(self.multiworld, "re_gen_passthrough", {})
        if re_gen_passthrough and self.game in re_gen_passthrough:
            slot_data: Dict[str, Any] = re_gen_passthrough[self.game]
            self.options.goal.value = slot_data.get("goal", self.options.goal_level.default)
            self.options.talismant.value = slot_data.get("talismant", self.options.talismant.default)
            self.options.trinkets.value = slot_data.get("trinkets", self.options.trinkets.default)
            self.options.buildings.value = slot_data.get("buildings", self.options.buildings.default)
            self.options.bosses.value = slot_data.get("bosses", self.options.bosses.default)
            self.options.lore.value = slot_data.get("lore", self.options.lore.default)
            self.options.ddcredit.value = slot_data.get("ddcredit", self.options.ddcredit.default)
            self.options.death_link.value = slot_data.get("death_link", self.options.death_link.default)
            self.options.amnesty.value = slot_data.get("amnesty", self.options.amnesty.default)



    def write_spoiler_header(self, spoiler_handle):
        pass

    
    def get_filler_item_name(self):
        pass

    
    def fill_slot_data(self) -> Dict[str, Any]:
        slot_data: Dict[str, Any] = {
            "version": self.world_version.as_simple_string(),
            "goal": bool(self.options.goal.value),
            "talismant": bool(self.options.talismant.value),
            "trinkets": self.options.trinkets.value,
            "buildings": self.options.buildings.value,
            "bosses": self.options.bosses.value,
            "lore": self.options.lore.value,
            "ddcredit": bool(self.options.ddcredit.value),
            "death_link": bool(self.options.death_link.value),
            "amnesty": self.options.amnesty.value,
        }
        return slot_data
    
    def interpret_slot_data(slot_data: Dict[str, Any]) -> Dict[str, Any]:
        return slot_data

    def generate_output(self, output_directory: str):
        replacements = []
        for loc in self.multiworld.get_locations(self.player):
            if loc.address is None:  # skip event locations
                continue
            replacements.append(f"{loc.name},{loc.item.player}{loc.item.name}")

            
        names = [self.multiworld.get_player_name(p) for p in self.multiworld.player_ids]
        base = self.multiworld.get_out_file_name_base(self.player)
        path = os.path.join(output_directory, f"{base}.csv")
        with open(path, "w", encoding="utf-8") as f:
            f.write("\n".join(replacements))
            f.write("\nPlayers,")
            f.write(",".join(names))