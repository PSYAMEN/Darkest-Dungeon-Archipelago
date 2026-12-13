
from typing import List, Dict, Set
from dataclasses import dataclass, field
from enum import Enum


base_id = 2007000


class LocationType(Enum):
    BuildingUpgrade = 0
    Boss = 1
    Trinket = 2
    Lore = 3
    Dungeon = 4
    Other = 5


@dataclass
class DDLocation:
    name: str
    type: LocationType
    tracker_strings: List[str] = field(default_factory=list)


location_list: List[DDLocation] = [

    # BUILDING UPGRADES

    # Tavern
    DDLocation("Tavern (Bar) - Upgrade 1", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Bar) - Upgrade 2", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Bar) - Upgrade 3", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Bar) - Upgrade 4", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Bar) - Upgrade 5", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Bar) - Upgrade 6", LocationType.BuildingUpgrade, ["tavern"]),

    DDLocation("Tavern (Gambling) - Upgrade 1", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Gambling) - Upgrade 2", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Gambling) - Upgrade 3", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Gambling) - Upgrade 4", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Gambling) - Upgrade 5", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Gambling) - Upgrade 6", LocationType.BuildingUpgrade, ["tavern"]),

    DDLocation("Tavern (Brothel) - Upgrade 1", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Brothel) - Upgrade 2", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Brothel) - Upgrade 3", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Brothel) - Upgrade 4", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Brothel) - Upgrade 5", LocationType.BuildingUpgrade, ["tavern"]),
    DDLocation("Tavern (Brothel) - Upgrade 6", LocationType.BuildingUpgrade, ["tavern"]),

    # Stage Coach
    DDLocation("Stage Coach (Network) - Upgrade 1", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Network) - Upgrade 2", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Network) - Upgrade 3", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Network) - Upgrade 4", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Network) - Upgrade 5", LocationType.BuildingUpgrade, ["coach"]),

    DDLocation("Stage Coach (Barracks) - Upgrade 1", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Barracks) - Upgrade 2", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Barracks) - Upgrade 3", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Barracks) - Upgrade 4", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Barracks) - Upgrade 5", LocationType.BuildingUpgrade, ["coach"]),

    DDLocation("Stage Coach (Recruits) - Upgrade 1", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Recruits) - Upgrade 2", LocationType.BuildingUpgrade, ["coach"]),
    DDLocation("Stage Coach (Recruits) - Upgrade 3", LocationType.BuildingUpgrade, ["coach"]),

    # Nomad Wagon
    DDLocation("Nomad Wagon (Size) - Upgrade 1", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Size) - Upgrade 2", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Size) - Upgrade 3", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Size) - Upgrade 4", LocationType.BuildingUpgrade, ["wagon"]),

    DDLocation("Nomad Wagon (Network) - Upgrade 1", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Network) - Upgrade 2", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Network) - Upgrade 3", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Network) - Upgrade 4", LocationType.BuildingUpgrade, ["wagon"]),
    DDLocation("Nomad Wagon (Network) - Upgrade 5", LocationType.BuildingUpgrade, ["wagon"]),

    # Survivalist
    DDLocation("Survivalist (Bonfire) - Upgrade 1", LocationType.BuildingUpgrade, ["survivalist"]),
    DDLocation("Survivalist (Bonfire) - Upgrade 2", LocationType.BuildingUpgrade, ["survivalist"]),
    DDLocation("Survivalist (Bonfire) - Upgrade 3", LocationType.BuildingUpgrade, ["survivalist"]),
    DDLocation("Survivalist (Bonfire) - Upgrade 4", LocationType.BuildingUpgrade, ["survivalist"]),
    DDLocation("Survivalist (Bonfire) - Upgrade 5", LocationType.BuildingUpgrade, ["survivalist"]),

    # Blacksmith
    DDLocation("Blacksmith (Weaponsmithing) - Upgrade 1", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Weaponsmithing) - Upgrade 2", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Weaponsmithing) - Upgrade 3", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Weaponsmithing) - Upgrade 4", LocationType.BuildingUpgrade, ["blacksmith"]),
    
    DDLocation("Blacksmith (Armorsmithing) - Upgrade 1", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Armorsmithing) - Upgrade 2", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Armorsmithing) - Upgrade 3", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Armorsmithing) - Upgrade 4", LocationType.BuildingUpgrade, ["blacksmith"]),

    DDLocation("Blacksmith (Furnace) - Upgrade 1", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Furnace) - Upgrade 2", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Furnace) - Upgrade 3", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Furnace) - Upgrade 4", LocationType.BuildingUpgrade, ["blacksmith"]),
    DDLocation("Blacksmith (Furnace) - Upgrade 5", LocationType.BuildingUpgrade, ["blacksmith"]),

    # Guild
    DDLocation("Guild (Instructor) - Upgrade 1", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Instructor) - Upgrade 2", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Instructor) - Upgrade 3", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Instructor) - Upgrade 4", LocationType.BuildingUpgrade, ["guild"]),

    DDLocation("Guild (Training) - Upgrade 1", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Training) - Upgrade 2", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Training) - Upgrade 3", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Training) - Upgrade 4", LocationType.BuildingUpgrade, ["guild"]),
    DDLocation("Guild (Training) - Upgrade 5", LocationType.BuildingUpgrade, ["guild"]),

    # Sanitarium
    DDLocation("Sanitarium (Treatment) - Upgrade 1", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Treatment) - Upgrade 2", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Treatment) - Upgrade 3", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Treatment) - Upgrade 4", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Treatment) - Upgrade 5", LocationType.BuildingUpgrade, ["sanitarium"]),

    DDLocation("Sanitarium (Medical) - Upgrade 1", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Medical) - Upgrade 2", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Medical) - Upgrade 3", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Medical) - Upgrade 4", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Medical) - Upgrade 5", LocationType.BuildingUpgrade, ["sanitarium"]),

    DDLocation("Sanitarium (Cells) - Upgrade 1", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Cells) - Upgrade 2", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Cells) - Upgrade 3", LocationType.BuildingUpgrade, ["sanitarium"]),
    DDLocation("Sanitarium (Cells) - Upgrade 4", LocationType.BuildingUpgrade, ["sanitarium"]),

    # Abbey
    DDLocation("Abbey (Cloister) - Upgrade 1", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Cloister) - Upgrade 2", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Cloister) - Upgrade 3", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Cloister) - Upgrade 4", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Cloister) - Upgrade 5", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Cloister) - Upgrade 6", LocationType.BuildingUpgrade, ["abbey"]),

    DDLocation("Abbey (Transept) - Upgrade 1", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Transept) - Upgrade 2", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Transept) - Upgrade 3", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Transept) - Upgrade 4", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Transept) - Upgrade 5", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Transept) - Upgrade 6", LocationType.BuildingUpgrade, ["abbey"]),

    DDLocation("Abbey (Penance) - Upgrade 1", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Penance) - Upgrade 2", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Penance) - Upgrade 3", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Penance) - Upgrade 4", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Penance) - Upgrade 5", LocationType.BuildingUpgrade, ["abbey"]),
    DDLocation("Abbey (Penance) - Upgrade 6", LocationType.BuildingUpgrade, ["abbey"]),

    # BOSSES

    # Ruins
    DDLocation("Defeat Necromancer - Apprentice", LocationType.Boss, ["ruins", "boss"]),
    DDLocation("Defeat Necromancer - Veteran", LocationType.Boss, ["ruins", "boss"]),
    DDLocation("Defeat Necromancer - Champion", LocationType.Boss, ["ruins", "boss"]),

    DDLocation("Defeat Prophet - Apprentice", LocationType.Boss, ["ruins", "boss"]),
    DDLocation("Defeat Prophet - Veteran", LocationType.Boss, ["ruins", "boss"]),
    DDLocation("Defeat Prophet - Champion", LocationType.Boss, ["ruins", "boss"]),

    # Weald
    DDLocation("Defeat Hag - Apprentice", LocationType.Boss, ["weald", "boss"]),
    DDLocation("Defeat Hag - Veteran", LocationType.Boss, ["weald", "boss"]),
    DDLocation("Defeat Hag - Champion", LocationType.Boss, ["weald", "boss"]),

    DDLocation("Defeat Brigand Pounder - Apprentice", LocationType.Boss, ["weald", "boss"]),
    DDLocation("Defeat Brigand Pounder - Veteran", LocationType.Boss, ["weald", "boss"]),
    DDLocation("Defeat Brigand Pounder - Champion", LocationType.Boss, ["weald", "boss"]),

    # Warrens
    DDLocation("Defeat Swine Prince - Apprentice", LocationType.Boss, ["warrens", "boss"]),
    DDLocation("Defeat Swine Prince - Veteran", LocationType.Boss, ["warrens", "boss"]),
    DDLocation("Defeat Swine Prince - Champion", LocationType.Boss, ["warrens", "boss"]),


    DDLocation("Defeat Flesh Prince - Apprentice", LocationType.Boss, ["warrens", "boss"]),
    DDLocation("Defeat Flesh Prince - Veteran", LocationType.Boss, ["warrens", "boss"]),
    DDLocation("Defeat Flesh Prince - Champion", LocationType.Boss, ["warrens", "boss"]),

    # Cove
    DDLocation("Defeat Siren - Apprentice", LocationType.Boss, ["cove", "boss"]),
    DDLocation("Defeat Siren - Veteran", LocationType.Boss, ["cove", "boss"]),
    DDLocation("Defeat Siren - Champion", LocationType.Boss, ["cove", "boss"]),

    DDLocation("Defeat Crew - Apprentice", LocationType.Boss, ["cove", "boss"]),
    DDLocation("Defeat Crew - Veteran", LocationType.Boss, ["cove", "boss"]),
    DDLocation("Defeat Crew - Champion", LocationType.Boss, ["cove", "boss"]),

    # TRINKETS
    #Boss reward
    DDLocation("Find Crew's Bell", LocationType.Trinket, ["trinket", "cove"]),
    DDLocation("Find Flesh's Heart", LocationType.Trinket, ["trinket", "warrens"]),
    DDLocation("Find Fuseman's Matchstick", LocationType.Trinket, ["trinket", "weald"]),
    DDLocation("Find Hag's Ladle", LocationType.Trinket, ["trinket", "weald"]),
    DDLocation("Find Necromancer's Collar", LocationType.Trinket, ["trinket", "ruins"]),
    DDLocation("Find Prophet's Eye", LocationType.Trinket, ["trinket", "ruins"]),
    DDLocation("Find Siren's Conch", LocationType.Trinket, ["trinket", "cove"]),
    DDLocation("Find Vvulf's Tassel", LocationType.Trinket, ["trinket", "brigands"]),
    DDLocation("Find Wilbur's Flag", LocationType.Trinket, ["trinket", "warrens"]),

    # Ancestor Trinkets
    DDLocation("Find Ancestor's Coat", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Handkerchief", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Lantern", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Mustache Cream", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Musket Ball", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Pen", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Pistol", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Portrait", LocationType.Trinket, ["trinket", "ancestor"]),
    DDLocation("Find Ancestor's Signet Ring", LocationType.Trinket, ["trinket", "ancestor"]),


    DDLocation("Find Ancestor's Bottle", LocationType.Trinket, ["trinket", "shuffler"]),
    DDLocation("Find Ancestor's Candle", LocationType.Trinket, ["trinket", "shuffler"]),
    DDLocation("Find Ancestor's Map", LocationType.Trinket, ["trinket", "shuffler"]),
    DDLocation("Find Ancestor's Scroll", LocationType.Trinket, ["trinket", "shuffler"]),
    DDLocation("Find Ancestor's Tentacle Idol", LocationType.Trinket, ["trinket", "shuffler"]),



    DDLocation("Find Barristan's Head",LocationType.Trinket,["trinket","miniBoss"]),
    DDLocation("Find Dismas's Head",LocationType.Trinket,["trinket","miniBoss"]),
    DDLocation("Find Junia's Head",LocationType.Trinket,["trinket","miniBoss"]),
    DDLocation("Find Aria Box",LocationType.Trinket,["trinket","miniBoss"]),
    DDLocation("Find Crescendo Box",LocationType.Trinket,["trinket","miniBoss"]),
    DDLocation("Find Overture Box",LocationType.Trinket,["trinket","miniBoss"]),
    DDLocation("Find Tempting Goblet",LocationType.Trinket,["trinket","ruins","miniBoss"]),

    #DD Relics
    DDLocation("Find Talisman of the Flame 1",LocationType.Trinket,["trinket","dd"]),
    DDLocation("Find Talisman of the Flame 2",LocationType.Trinket,["trinket","dd"]),
    DDLocation("Find Talisman of the Flame 3",LocationType.Trinket,["trinket","dd"]),

    #Shreik Relics
    DDLocation("Find Callous Talon",LocationType.Trinket,["trinket","weald"]),
    DDLocation("Find Distended Crowseye",LocationType.Trinket,["trinket","weald"]),
    DDLocation("Find Molted Tailfeather",LocationType.Trinket,["trinket","weald"]),
    DDLocation("Find Molted Wingfeather",LocationType.Trinket,["trinket","weald"]),

    # LORE
    DDLocation("Find A Trampled Journal 1", LocationType.Lore, ["lore"]),
    DDLocation("Find A Trampled Journal 2", LocationType.Lore, ["lore"]),
    DDLocation("Find A Trampled Journal 3", LocationType.Lore, ["lore"]),
    DDLocation("Find A Trampled Journal 4", LocationType.Lore, ["lore"]),

    DDLocation("Find Blood Soaked Pages 1", LocationType.Lore, ["lore"]),
    DDLocation("Find Blood Soaked Pages 2", LocationType.Lore, ["lore"]),
    DDLocation("Find Blood Soaked Pages 3", LocationType.Lore, ["lore"]),
    DDLocation("Find Blood Soaked Pages 4", LocationType.Lore, ["lore"]),
    DDLocation("Find Blood Soaked Pages 5", LocationType.Lore, ["lore"]),
    DDLocation("Find Blood Soaked Pages 6", LocationType.Lore, ["lore"]), 

    DDLocation("Find Journal of Darius 1", LocationType.Lore, ["lore"]),
    DDLocation("Find Journal of Darius 2", LocationType.Lore, ["lore"]),
    DDLocation("Find Journal of Darius 3", LocationType.Lore, ["lore"]),
    DDLocation("Find Journal of Darius 4", LocationType.Lore, ["lore"]),
    DDLocation("Find Journal of Darius 5", LocationType.Lore, ["lore"]),
    DDLocation("Find Journal of Darius 6", LocationType.Lore, ["lore"]), 

    DDLocation("Find The Blackest of Fates 1", LocationType.Lore, ["lore"]),
    DDLocation("Find The Blackest of Fates 2", LocationType.Lore, ["lore"]),
    DDLocation("Find The Blackest of Fates 3", LocationType.Lore, ["lore"]),
    DDLocation("Find The Blackest of Fates 4", LocationType.Lore, ["lore"]),
    DDLocation("Find The Blackest of Fates 5", LocationType.Lore, ["lore"]),

    # DARKEST DUNGEON
    DDLocation("Complete Darkest Dungeon Assault 1", LocationType.Dungeon, ["dd"]),
    DDLocation("Complete Darkest Dungeon Assault 2", LocationType.Dungeon, ["dd"]),
    DDLocation("Complete Darkest Dungeon Assault 3", LocationType.Dungeon, ["dd"]),
]


# =========================
# AUTOMATIC ITEM GROUPS
# =========================

location_name_groups: Dict[str, Set[str]] = {}

for location in location_list:
    for tracker in location.tracker_strings:
        location_name_groups.setdefault(tracker, set()).add(location.name)


# =========================
# AUTOMATIC LOCATION IDS
# =========================

location_name_to_id = {
    location.name: base_id + i
    for i, location in enumerate(location_list)
}


# =========================
# LOCATION LOOKUP
# =========================

location_table: Dict[str, DDLocation] = {
    location.name: location
    for location in location_list
}
