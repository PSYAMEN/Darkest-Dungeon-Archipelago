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

item_list: List [DDItem] = [

    #Building upgrades

    #Tavern
    DDItem("Tavern (Bar) - Upgrade",ItemType.BuildingUpgrade,["tavern","progressive"],6),

    DDItem("Tavern (Gambling) - Upgrade",ItemType.BuildingUpgrade,["tavern","progressive"],6),

    DDItem("Tavern (Brothel) - Upgrade",ItemType.BuildingUpgrade,["tavern","progressive"],6),

    #Coach
    DDItem("Stage Coach (Network) - Upgrade",ItemType.BuildingUpgrade,["coach","progressive"],5),

    DDItem("Stage Coach (Barracks) - Upgrade",ItemType.BuildingUpgrade,["coach","progressive"],5),

    DDItem("Stage Coach (Recruits) - Upgrade",ItemType.BuildingUpgrade,["coach","progressive"],3),

    #Wagon
    DDItem("Nomad Wagon (Size) - Upgrade",ItemType.BuildingUpgrade,["wagon","progressive"],4),
 
    DDItem("Nomad Wagon (Network) - Upgrade",ItemType.BuildingUpgrade,["wagon","progressive"],5),

    #Survivalist
    DDItem("Survivalist (Bonfire) - Upgrade",ItemType.BuildingUpgrade,["survivalist","progressive"],5),

    #Blacksmith
    DDItem("Blacksmith (Weaponsmithing) - Upgrade",ItemType.BuildingUpgrade,["blacksmith","progressive"],4),
    
    DDItem("Blacksmith (Armorsmithing) - Upgrade",ItemType.BuildingUpgrade,["blacksmith","progressive"],4),
    
    DDItem("Blacksmith (Furnace) - Upgrade",ItemType.BuildingUpgrade,["blacksmith","progressive"],5),

    #Guild
    DDItem("Guild (Instructor) - Upgrade",ItemType.BuildingUpgrade,["guild","progressive"],4),
 
    DDItem("Guild (Training) - Upgrade",ItemType.BuildingUpgrade,["guild","progressive"],5),

    #Sanitarium
    DDItem("Sanitarium (Treatment) - Upgrade",ItemType.BuildingUpgrade,["sanitarium","progressive"],5),
    
    DDItem("Sanitarium (Medical) - Upgrade",ItemType.BuildingUpgrade,["sanitarium","progressive"],5),
    
    DDItem("Sanitarium (Cells) - Upgrade",ItemType.BuildingUpgrade,["sanitarium","progressive"],4),

    #Abbey
    DDItem("Abbey (Cloister) - Upgrade",ItemType.BuildingUpgrade,["abbey","progressive"],6),

    DDItem("Abbey (Transept) - Upgrade",ItemType.BuildingUpgrade,["abbey","progressive"],6),

    DDItem("Abbey (Penance) - Upgrade",ItemType.BuildingUpgrade,["abbey","progressive"],6),

    #Bosses/Credit

    #Necromancer
    DDItem("Necromancer Unlock - 1",ItemType.BossCredit,["boss","necromancer"],1),
    DDItem("Necromancer Unlock - 2",ItemType.BossCredit,["boss","necromancer"],1),
    DDItem("Necromancer Unlock - 3",ItemType.BossCredit,["boss","necromancer"],1),

    #Crew
    DDItem("Crew Unlock - 1",ItemType.BossCredit,["boss","crew"],1),
    DDItem("Crew Unlock - 2",ItemType.BossCredit,["boss","crew"],1),
    DDItem("Crew Unlock - 3",ItemType.BossCredit,["boss","crew"],1),

    #Flesh
    DDItem("Flesh Unlock - 1",ItemType.BossCredit,["boss","flesh"],1),
    DDItem("Flesh Unlock - 2",ItemType.BossCredit,["boss","flesh"],1),
    DDItem("Flesh Unlock - 3",ItemType.BossCredit,["boss","flesh"],1),


    #Pounder
    DDItem("Pounder Unlock - 1",ItemType.BossCredit,["boss","pounder"],1),
    DDItem("Pounder Unlock - 2",ItemType.BossCredit,["boss","pounder"],1),
    DDItem("Pounder Unlock - 3",ItemType.BossCredit,["boss","pounder"],1),

    #Hag
    DDItem("Hag Unlock - 1",ItemType.BossCredit,["boss","hag"],1),
    DDItem("Hag Unlock - 2",ItemType.BossCredit,["boss","hag"],1),
    DDItem("Hag Unlock - 3",ItemType.BossCredit,["boss","hag"],1),


    #Prophet
    DDItem("Prophet Unlock - 1",ItemType.BossCredit,["boss","prophet"],1),
    DDItem("Prophet Unlock - 2",ItemType.BossCredit,["boss","prophet"],1),
    DDItem("Prophet Unlock - 3",ItemType.BossCredit,["boss","prophet"],1),

    #Siren
    DDItem("Siren Unlock - 1",ItemType.BossCredit,["boss","siren"],1),
    DDItem("Siren Unlock - 2",ItemType.BossCredit,["boss","siren"],1),
    DDItem("Siren Unlock - 3",ItemType.BossCredit,["boss","siren"],1),

    #Swine
    DDItem("Swine Unlock - 1",ItemType.BossCredit,["boss","swine"],1),
    DDItem("Swine Unlock - 2",ItemType.BossCredit,["boss","swine"],1),
    DDItem("Swine Unlock - 3",ItemType.BossCredit,["boss","swine"],1),
    #Vvulf
    DDItem("Vvulf Unlock",ItemType.BossCredit,["boss","vvulf"],1),
    #Darkest dungeon credit
    DDItem("Darkest Dungeon Assault Unlock - 1",ItemType.DDAssaultCredit,["dd"],1),
    DDItem("Darkest Dungeon Assault Unlock - 2",ItemType.DDAssaultCredit,["dd"],1),
    DDItem("Darkest Dungeon Assault Unlock - 3",ItemType.DDAssaultCredit,["dd"],1),
    DDItem("Darkest Dungeon Assault Unlock - 4",ItemType.DDAssaultCredit,["dd"],1),

    #Trinkets

    #Boss Trinkets
    DDItem("Crew's Bell",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Flesh's Heart",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Fuseman's Matchstick",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Hag's Ladle",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Necromancer's Collar",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Prophet's Eye",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Siren's Conch",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Vvulf's Tassel",ItemType.Trinket,["trinket","boss"],1),
    DDItem("Wilbur's Flag",ItemType.Trinket,["trinket","boss"],1),

    #enemy Trinket
    DDItem("Barristan's Head",ItemType.Trinket,["trinket","enemy"],1),
    DDItem("Dismas's Head",ItemType.Trinket,["trinket","enemy"],1),
    DDItem("Junia's Head",ItemType.Trinket,["trinket","enemy"],1),
    DDItem("Aria Box",ItemType.Trinket,["trinket","enemy"],1),
    DDItem("Crescendo Box",ItemType.Trinket,["trinket","enemy"],1),
    DDItem("Overture Box",ItemType.Trinket,["trinket","enemy"],1),
    DDItem("Tempting Goblet",ItemType.Trinket,["trinket","enemy"],1),

    #DD Relics
    DDItem("Talismant of the Flame",ItemType.Trinket,["trinket","talisment"],3),

    #Shreik Relics
    DDItem("Callous Talon",ItemType.Trinket,["trinket","shreik"],1),
    DDItem("Distended Crowseye",ItemType.Trinket,["trinket","shreik"],1),
    DDItem("Molted Tailfeather",ItemType.Trinket,["trinket","shreik"],1),
    DDItem("Molted Wingfeather",ItemType.Trinket,["trinket","shreik"],1),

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
    *[DDItem(f"A Trampled Journal {n}",ItemType.Lore,["lore"],1) for n in range(1,5)],
    *[DDItem(f"Blood Soaked Pages Torn From A Journal {n}",ItemType.Lore,["lore"],1) for n in range(1,7)],
    *[DDItem(f"Journal of Darius, Highwayman {n}",ItemType.Lore,["lore"],1) for n in range(1,7)],
    *[DDItem(f"The Blackest of Fates {n}",ItemType.Lore,["lore"],1) for n in range(1,6)]
]

item_groups = {}

for item in item_list:
    item_groups.setdefault(item.tracker_strings[0], set()).add(item.name)