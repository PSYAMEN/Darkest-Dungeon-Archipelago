from typing import List, Dict, Set
from dataclasses import dataclass
from enum import Enum


base_id = 2006000


class ItemType(Enum):
    BuildingUpgrade = 0
    BossCredit = 1
    Trinket = 2
    DDAssaultCredit = 3
    Lore = 4


# Item usefulness, straight from the "Item Usefullness" column of Item-Location_Sheet.ods.
PROGRESSION = "progression"
USEFUL = "useful"
FILLER = "filler"


@dataclass
class DDItem:
    name: str
    type: ItemType
    tracker_strings: List[str] = None
    count: int = 1
    usefulness: str = USEFUL

item_list: List [DDItem] = [

    #Building upgrades

    #Tavern
    DDItem("Tavern (Bar) - Upgrade",ItemType.BuildingUpgrade,["tavern","progressive"],6,usefulness=PROGRESSION),

    DDItem("Tavern (Gambling) - Upgrade",ItemType.BuildingUpgrade,["tavern","progressive"],6,usefulness=PROGRESSION),

    DDItem("Tavern (Brothel) - Upgrade",ItemType.BuildingUpgrade,["tavern","progressive"],6,usefulness=PROGRESSION),

    #Coach
    DDItem("Stage Coach (Network) - Upgrade",ItemType.BuildingUpgrade,["coach","progressive"],5,usefulness=PROGRESSION),

    DDItem("Stage Coach (Barracks) - Upgrade",ItemType.BuildingUpgrade,["coach","progressive"],5,usefulness=PROGRESSION),

    DDItem("Stage Coach (Recruits) - Upgrade",ItemType.BuildingUpgrade,["coach","progressive"],3,usefulness=PROGRESSION),

    #Wagon
    DDItem("Nomad Wagon (Size) - Upgrade",ItemType.BuildingUpgrade,["wagon","progressive"],4,usefulness=PROGRESSION),
 
    DDItem("Nomad Wagon (Network) - Upgrade",ItemType.BuildingUpgrade,["wagon","progressive"],5,usefulness=PROGRESSION),

    #Survivalist
    DDItem("Survivalist (Bonfire) - Upgrade",ItemType.BuildingUpgrade,["survivalist","progressive"],5,usefulness=PROGRESSION),

    #Blacksmith
    DDItem("Blacksmith (Weaponsmithing) - Upgrade",ItemType.BuildingUpgrade,["blacksmith","progressive"],4,usefulness=PROGRESSION),
    
    DDItem("Blacksmith (Armorsmithing) - Upgrade",ItemType.BuildingUpgrade,["blacksmith","progressive"],4,usefulness=PROGRESSION),
    
    DDItem("Blacksmith (Furnace) - Upgrade",ItemType.BuildingUpgrade,["blacksmith","progressive"],5,usefulness=PROGRESSION),

    #Guild
    DDItem("Guild (Instructor) - Upgrade",ItemType.BuildingUpgrade,["guild","progressive"],4,usefulness=PROGRESSION),
 
    DDItem("Guild (Training) - Upgrade",ItemType.BuildingUpgrade,["guild","progressive"],5,usefulness=PROGRESSION),

    #Sanitarium
    DDItem("Sanitarium (Treatment) - Upgrade",ItemType.BuildingUpgrade,["sanitarium","progressive"],5,usefulness=PROGRESSION),
    
    DDItem("Sanitarium (Medical) - Upgrade",ItemType.BuildingUpgrade,["sanitarium","progressive"],5,usefulness=PROGRESSION),
    
    DDItem("Sanitarium (Cells) - Upgrade",ItemType.BuildingUpgrade,["sanitarium","progressive"],4,usefulness=PROGRESSION),

    #Abbey
    DDItem("Abbey (Cloister) - Upgrade",ItemType.BuildingUpgrade,["abbey","progressive"],6,usefulness=PROGRESSION),

    DDItem("Abbey (Transept) - Upgrade",ItemType.BuildingUpgrade,["abbey","progressive"],6,usefulness=PROGRESSION),

    DDItem("Abbey (Penance) - Upgrade",ItemType.BuildingUpgrade,["abbey","progressive"],6,usefulness=PROGRESSION),

    #Bosses/Credit

    #Necromancer
    DDItem("Necromancer Credit - 1",ItemType.BossCredit,["ruins"],1,PROGRESSION),
    DDItem("Necromancer Credit - 2",ItemType.BossCredit,["ruins"],1,PROGRESSION),
    DDItem("Necromancer Credit - 3",ItemType.BossCredit,["ruins"],1,PROGRESSION),

    #Crew
    DDItem("Crew Credit - 1",ItemType.BossCredit,["cove"],1,PROGRESSION),
    DDItem("Crew Credit - 2",ItemType.BossCredit,["cove"],1,PROGRESSION),
    DDItem("Crew Credit - 3",ItemType.BossCredit,["cove"],1,USEFUL),

    #Flesh
    DDItem("Flesh Credit - 1",ItemType.BossCredit,["warrens"],1,PROGRESSION),
    DDItem("Flesh Credit - 2",ItemType.BossCredit,["warrens"],1,PROGRESSION),
    DDItem("Flesh Credit - 3",ItemType.BossCredit,["warrens"],1,USEFUL),


    #Pounder
    DDItem("Pounder Credit - 1",ItemType.BossCredit,["weald"],1,PROGRESSION),
    DDItem("Pounder Credit - 2",ItemType.BossCredit,["weald"],1,PROGRESSION),
    DDItem("Pounder Credit - 3",ItemType.BossCredit,["weald"],1,USEFUL),

    #Hag
    DDItem("Hag Credit - 1",ItemType.BossCredit,["weald"],1,PROGRESSION),
    DDItem("Hag Credit - 2",ItemType.BossCredit,["weald"],1,PROGRESSION),
    DDItem("Hag Credit - 3",ItemType.BossCredit,["weald"],1,PROGRESSION),


    #Prophet
    DDItem("Prophet Credit - 1",ItemType.BossCredit,["ruins"],1,PROGRESSION),
    DDItem("Prophet Credit - 2",ItemType.BossCredit,["ruins"],1,PROGRESSION),
    DDItem("Prophet Credit - 3",ItemType.BossCredit,["ruins"],1,USEFUL),

    #Siren
    DDItem("Siren Credit - 1",ItemType.BossCredit,["cove"],1,PROGRESSION),
    DDItem("Siren Credit - 2",ItemType.BossCredit,["cove"],1,PROGRESSION),
    DDItem("Siren Credit - 3",ItemType.BossCredit,["cove"],1,PROGRESSION),

    #Swine
    DDItem("Swine Credit - 1",ItemType.BossCredit,["warrens"],1,PROGRESSION),
    DDItem("Swine Credit - 2",ItemType.BossCredit,["warrens"],1,PROGRESSION),
    DDItem("Swine Credit - 3",ItemType.BossCredit,["warrens"],1,USEFUL),

    #Darkest dungeon credit
    DDItem("Darkest Dungeon Assault Credit - 1",ItemType.DDAssaultCredit,["dd"],1,PROGRESSION),
    DDItem("Darkest Dungeon Assault Credit - 2",ItemType.DDAssaultCredit,["dd"],1,PROGRESSION),
    DDItem("Darkest Dungeon Assault Credit - 3",ItemType.DDAssaultCredit,["dd"],1,PROGRESSION),

    #Trinkets

    #Boss Trinkets
    DDItem("Crew's Bell",ItemType.Trinket,["trinket","cove"],1),
    DDItem("Flesh's Heart",ItemType.Trinket,["trinket","warrens"],1),
    DDItem("Fuseman's Matchstick",ItemType.Trinket,["trinket","weald"],1),
    DDItem("Hag's Ladle",ItemType.Trinket,["trinket","weald"],1),
    DDItem("Necromancer's Collar",ItemType.Trinket,["trinket","ruins"],1),
    DDItem("Prophet's Eye",ItemType.Trinket,["trinket","ruins"],1),
    DDItem("Siren's Conch",ItemType.Trinket,["trinket","cove"],1),
    DDItem("Vvulf's Tassel",ItemType.Trinket,["trinket","brigands"],1),
    DDItem("Wilbur's Flag",ItemType.Trinket,["trinket","warrens"],1),

    #MiniBoss Trinket
    DDItem("Barristan's Head",ItemType.Trinket,["trinket","miniBoss"],1),
    DDItem("Dismas's Head",ItemType.Trinket,["trinket","miniBoss"],1),
    DDItem("Junia's Head",ItemType.Trinket,["trinket","miniBoss"],1),
    DDItem("Aria Box",ItemType.Trinket,["trinket","miniBoss"],1),
    DDItem("Crescendo Box",ItemType.Trinket,["trinket","miniBoss"],1),
    DDItem("Overture Box",ItemType.Trinket,["trinket","miniBoss"],1),
    DDItem("Tempting Goblet",ItemType.Trinket,["trinket","ruins","miniBoss"],1),

    #DD Relics
    DDItem("Talisman of the Flame",ItemType.Trinket,["trinket","dd"],3),

    #Shreik Relics
    DDItem("Callous Talon",ItemType.Trinket,["trinket","weald"],1),
    DDItem("Distended Crowseye",ItemType.Trinket,["trinket","weald"],1),
    DDItem("Molted Tailfeather",ItemType.Trinket,["trinket","weald"],1),
    DDItem("Molted Wingfeather",ItemType.Trinket,["trinket","weald"],1),

    #Ancestors
    DDItem("Ancestor's Coat",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Handkerchief",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Lantern",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Mustache Cream",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Musket Ball",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Pen",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Pistol",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Portrait",ItemType.Trinket,["trinket","ancestor"],1),
    DDItem("Ancestor's Signet Ring",ItemType.Trinket,["trinket","ancestor"],1),

    #WITH OR WITHOUT SHUFFLER
    DDItem("Ancestor's Bottle",ItemType.Trinket,["trinket","ancestor","shuffler"],1),
    DDItem("Ancestor's Candle",ItemType.Trinket,["trinket","ancestor","shuffler"],1),
    DDItem("Ancestor's Map",ItemType.Trinket,["trinket","ancestor","shuffler"],1),
    DDItem("Ancestor's Scroll",ItemType.Trinket,["trinket","ancestor","shuffler"],1),
    DDItem("Ancestor's Tentacle Idol",ItemType.Trinket,["trinket","ancestor","shuffler"],1),

    #Lore (Unique items: one numbered item per journal page, like the sheet's "1-4", "1-6")
    *[DDItem(f"A Trampled Journal {n}",ItemType.Lore,["lore"],1,FILLER) for n in range(1,5)],
    *[DDItem(f"Blood Soaked Pages Torn From A Journal {n}",ItemType.Lore,["lore"],1,FILLER) for n in range(1,7)],
    *[DDItem(f"Journal of Darius, Highwayman {n}",ItemType.Lore,["lore"],1,FILLER) for n in range(1,7)],
    *[DDItem(f"The Blackest of Fates {n}",ItemType.Lore,["lore"],1,FILLER) for n in range(1,6)],
]

item_groups = {}

for item in item_list:
    for tracker in item.tracker_strings:
        item_groups.setdefault(tracker, set()).add(item.name)

# Items that are not in the checklist. They exist only so generation can balance
# the item pool when an option switches off items but not their locations.
FILLER_ID_OFFSET = 500
filler_item_names: List[str] = [
    "Gold Pouch",
    "Heirloom Bundle",
    "Provisions Crate",
]


item_usefulness: Dict[str, str] = {item.name: item.usefulness for item in item_list}
