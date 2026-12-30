from worlds.generic.Rules import add_rule
from BaseClasses import CollectionState
from typing import Callable, Dict, TYPE_CHECKING


if TYPE_CHECKING:
    from . import DarkestWorld
else:
    DarkestWorld = object


class DarkestRules:
    def __init__(self, world: "DarkestWorld") -> None:
        self.world = world

    def set_rules(self) -> None:
        player = self.world.player
        options = self.world.options

        def BossState(state: CollectionState, item_name: str) -> bool:
            if item_name in self.world.created_item_names:
                return state.has(item_name, player)
            return True
        
        def DDState(state: CollectionState,Unlock:str)-> bool:
            if bool(options.ddcredit.value):
                return state.has(Unlock,player)
            return True

        def UpgradeState(state: CollectionState,building:str,upgrade:str,count:int)-> bool:
            if building in options.buildings.value: 
                return state.has(upgrade,player,count)
            return True

        rules: Dict[str, Callable[[CollectionState], bool]] = {
            #TAVERN upgarde 1 is there from the start so no issue there
            "Tavern (Bar) - Upgrade 1":lambda state:(UpgradeState(state,"tavern","Tavern (Bar) - Upgrade",1)),
            "Tavern (Bar) - Upgrade 2":lambda state:(UpgradeState(state,"tavern","Tavern (Bar) - Upgrade",2)),
            "Tavern (Bar) - Upgrade 3":lambda state:(UpgradeState(state,"tavern","Tavern (Bar) - Upgrade",3)),
            "Tavern (Bar) - Upgrade 4":lambda state:(UpgradeState(state,"tavern","Tavern (Bar) - Upgrade",4)),
            "Tavern (Bar) - Upgrade 5":lambda state:(UpgradeState(state,"tavern","Tavern (Bar) - Upgrade",5)),
            "Tavern (Bar) - Upgrade 6":lambda state:(UpgradeState(state,"tavern","Tavern (Bar) - Upgrade",6)),

            "Tavern (Gambling) - Upgrade 1":lambda state:(UpgradeState(state,"tavern","Tavern (Gambling) - Upgrade",1)),
            "Tavern (Gambling) - Upgrade 2":lambda state:(UpgradeState(state,"tavern","Tavern (Gambling) - Upgrade",2)),
            "Tavern (Gambling) - Upgrade 3":lambda state:(UpgradeState(state,"tavern","Tavern (Gambling) - Upgrade",3)),
            "Tavern (Gambling) - Upgrade 4":lambda state:(UpgradeState(state,"tavern","Tavern (Gambling) - Upgrade",4)),
            "Tavern (Gambling) - Upgrade 5":lambda state:(UpgradeState(state,"tavern","Tavern (Gambling) - Upgrade",5)),
            "Tavern (Gambling) - Upgrade 6":lambda state:(UpgradeState(state,"tavern","Tavern (Gambling) - Upgrade",6)),

            "Tavern (Brothel) - Upgrade 1":lambda state:(UpgradeState(state,"tavern","Tavern (Brothel) - Upgrade",1)),
            "Tavern (Brothel) - Upgrade 2":lambda state:(UpgradeState(state,"tavern","Tavern (Brothel) - Upgrade",2)),
            "Tavern (Brothel) - Upgrade 3":lambda state:(UpgradeState(state,"tavern","Tavern (Brothel) - Upgrade",3)),
            "Tavern (Brothel) - Upgrade 4":lambda state:(UpgradeState(state,"tavern","Tavern (Brothel) - Upgrade",4)),
            "Tavern (Brothel) - Upgrade 5":lambda state:(UpgradeState(state,"tavern","Tavern (Brothel) - Upgrade",5)),
            "Tavern (Brothel) - Upgrade 6":lambda state:(UpgradeState(state,"tavern","Tavern (Brothel) - Upgrade",6)),

            #STAGE COACH
            "Stage Coach (Network) - Upgrade 1":lambda state:(UpgradeState(state,"coach","Stage Coach (Network) - Upgrade",1)),
            "Stage Coach (Network) - Upgrade 2":lambda state:(UpgradeState(state,"coach","Stage Coach (Network) - Upgrade",2)),
            "Stage Coach (Network) - Upgrade 3":lambda state:(UpgradeState(state,"coach","Stage Coach (Network) - Upgrade",3)),
            "Stage Coach (Network) - Upgrade 4":lambda state:(UpgradeState(state,"coach","Stage Coach (Network) - Upgrade",4)),
            "Stage Coach (Network) - Upgrade 5":lambda state:(UpgradeState(state,"coach","Stage Coach (Network) - Upgrade",5)),

            "Stage Coach (Barracks) - Upgrade 1":lambda state:(UpgradeState(state,"coach","Stage Coach (Barracks) - Upgrade",1)),
            "Stage Coach (Barracks) - Upgrade 2":lambda state:(UpgradeState(state,"coach","Stage Coach (Barracks) - Upgrade",2)),
            "Stage Coach (Barracks) - Upgrade 3":lambda state:(UpgradeState(state,"coach","Stage Coach (Barracks) - Upgrade",3)),
            "Stage Coach (Barracks) - Upgrade 4":lambda state:(UpgradeState(state,"coach","Stage Coach (Barracks) - Upgrade",4)),
            "Stage Coach (Barracks) - Upgrade 5":lambda state:(UpgradeState(state,"coach","Stage Coach (Barracks) - Upgrade",5)),

            "Stage Coach (Recruits) - Upgrade 1":lambda state:(UpgradeState(state,"coach","Stage Coach (Recruits) - Upgrade",1)),
            "Stage Coach (Recruits) - Upgrade 2":lambda state:(UpgradeState(state,"coach","Stage Coach (Recruits) - Upgrade",2)),
            "Stage Coach (Recruits) - Upgrade 3":lambda state:(UpgradeState(state,"coach","Stage Coach (Recruits) - Upgrade",3)),

            #WAGON
            "Nomad Wagon (Size) - Upgrade 1":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Size) - Upgrade",1)),
            "Nomad Wagon (Size) - Upgrade 2":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Size) - Upgrade",2)),
            "Nomad Wagon (Size) - Upgrade 3":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Size) - Upgrade",3)),
            "Nomad Wagon (Size) - Upgrade 4":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Size) - Upgrade",4)),

            "Nomad Wagon (Network) - Upgrade 1":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Network) - Upgrade",1)),
            "Nomad Wagon (Network) - Upgrade 2":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Network) - Upgrade",2)),
            "Nomad Wagon (Network) - Upgrade 3":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Network) - Upgrade",3)),
            "Nomad Wagon (Network) - Upgrade 4":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Network) - Upgrade",4)),
            "Nomad Wagon (Network) - Upgrade 5":lambda state:(UpgradeState(state,"wagon","Nomad Wagon (Network) - Upgrade",5)),

            #SURVIVALIST
            "Survivalist (Bonfire) - Upgrade 1":lambda state:(UpgradeState(state,"survivalist","Survivalist (Bonfire) - Upgrade",1)),
            "Survivalist (Bonfire) - Upgrade 2":lambda state:(UpgradeState(state,"survivalist","Survivalist (Bonfire) - Upgrade",2)),
            "Survivalist (Bonfire) - Upgrade 3":lambda state:(UpgradeState(state,"survivalist","Survivalist (Bonfire) - Upgrade",3)),
            "Survivalist (Bonfire) - Upgrade 4":lambda state:(UpgradeState(state,"survivalist","Survivalist (Bonfire) - Upgrade",4)),
            "Survivalist (Bonfire) - Upgrade 5":lambda state:(UpgradeState(state,"survivalist","Survivalist (Bonfire) - Upgrade",5)),

            #BLACKSMITH
            "Blacksmith (Weaponsmithing) - Upgrade 1":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1)),
            "Blacksmith (Weaponsmithing) - Upgrade 2":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2)),
            "Blacksmith (Weaponsmithing) - Upgrade 3":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3)),
            "Blacksmith (Weaponsmithing) - Upgrade 4":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",4)),

            "Blacksmith (Armorsmithing) - Upgrade 1":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1)),
            "Blacksmith (Armorsmithing) - Upgrade 2":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2)),
            "Blacksmith (Armorsmithing) - Upgrade 3":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3)),
            "Blacksmith (Armorsmithing) - Upgrade 4":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",4)),

            "Blacksmith (Furnace) - Upgrade 1":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Furnace) - Upgrade",1)),
            "Blacksmith (Furnace) - Upgrade 2":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Furnace) - Upgrade",2)),
            "Blacksmith (Furnace) - Upgrade 3":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Furnace) - Upgrade",3)),
            "Blacksmith (Furnace) - Upgrade 4":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Furnace) - Upgrade",4)),
            "Blacksmith (Furnace) - Upgrade 5":lambda state:(UpgradeState(state,"blacksmith","Blacksmith (Furnace) - Upgrade",5)),

            #GUILD
            "Guild (Instructor) - Upgrade 1":lambda state:(UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Guild (Instructor) - Upgrade 2":lambda state:(UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Guild (Instructor) - Upgrade 3":lambda state:(UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),
            "Guild (Instructor) - Upgrade 4":lambda state:(UpgradeState(state,"guild","Guild (Instructor) - Upgrade",4)),

            "Guild (Training) - Upgrade 1":lambda state:(UpgradeState(state,"guild","Guild (Training) - Upgrade",1)),
            "Guild (Training) - Upgrade 2":lambda state:(UpgradeState(state,"guild","Guild (Training) - Upgrade",2)),
            "Guild (Training) - Upgrade 3":lambda state:(UpgradeState(state,"guild","Guild (Training) - Upgrade",3)),
            "Guild (Training) - Upgrade 4":lambda state:(UpgradeState(state,"guild","Guild (Training) - Upgrade",4)),
            "Guild (Training) - Upgrade 5":lambda state:(UpgradeState(state,"guild","Guild (Training) - Upgrade",5)),

            #SANITARIUM
            "Sanitarium (Treatment) - Upgrade 1":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Treatment) - Upgrade",1)),
            "Sanitarium (Treatment) - Upgrade 2":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Treatment) - Upgrade",2)),
            "Sanitarium (Treatment) - Upgrade 3":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Treatment) - Upgrade",3)),
            "Sanitarium (Treatment) - Upgrade 4":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Treatment) - Upgrade",4)),
            "Sanitarium (Treatment) - Upgrade 5":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Treatment) - Upgrade",5)),

            "Sanitarium (Medical) - Upgrade 1":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Medical) - Upgrade",1)),
            "Sanitarium (Medical) - Upgrade 2":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Medical) - Upgrade",2)),
            "Sanitarium (Medical) - Upgrade 3":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Medical) - Upgrade",3)),
            "Sanitarium (Medical) - Upgrade 4":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Medical) - Upgrade",4)),
            "Sanitarium (Medical) - Upgrade 5":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Medical) - Upgrade",5)),

            "Sanitarium (Cells) - Upgrade 1":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Cells) - Upgrade",1)),
            "Sanitarium (Cells) - Upgrade 2":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Cells) - Upgrade",2)),
            "Sanitarium (Cells) - Upgrade 3":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Cells) - Upgrade",3)),
            "Sanitarium (Cells) - Upgrade 4":lambda state:(UpgradeState(state,"sanitarium","Sanitarium (Cells) - Upgrade",4)),

            #ABBEY
            "Abbey (Cloister) - Upgrade 1":lambda state:(UpgradeState(state,"abbey","Abbey (Cloister) - Upgrade",1)),
            "Abbey (Cloister) - Upgrade 2":lambda state:(UpgradeState(state,"abbey","Abbey (Cloister) - Upgrade",2)),
            "Abbey (Cloister) - Upgrade 3":lambda state:(UpgradeState(state,"abbey","Abbey (Cloister) - Upgrade",3)),
            "Abbey (Cloister) - Upgrade 4":lambda state:(UpgradeState(state,"abbey","Abbey (Cloister) - Upgrade",4)),
            "Abbey (Cloister) - Upgrade 5":lambda state:(UpgradeState(state,"abbey","Abbey (Cloister) - Upgrade",5)),
            "Abbey (Cloister) - Upgrade 6":lambda state:(UpgradeState(state,"abbey","Abbey (Cloister) - Upgrade",6)),

            "Abbey (Transept) - Upgrade 1":lambda state:(UpgradeState(state,"abbey","Abbey (Transept) - Upgrade",1)),
            "Abbey (Transept) - Upgrade 2":lambda state:(UpgradeState(state,"abbey","Abbey (Transept) - Upgrade",2)),
            "Abbey (Transept) - Upgrade 3":lambda state:(UpgradeState(state,"abbey","Abbey (Transept) - Upgrade",3)),
            "Abbey (Transept) - Upgrade 4":lambda state:(UpgradeState(state,"abbey","Abbey (Transept) - Upgrade",4)),
            "Abbey (Transept) - Upgrade 5":lambda state:(UpgradeState(state,"abbey","Abbey (Transept) - Upgrade",5)),
            "Abbey (Transept) - Upgrade 6":lambda state:(UpgradeState(state,"abbey","Abbey (Transept) - Upgrade",6)),

            "Abbey (Penance) - Upgrade 1":lambda state:(UpgradeState(state,"abbey","Abbey (Penance) - Upgrade",1)),
            "Abbey (Penance) - Upgrade 2":lambda state:(UpgradeState(state,"abbey","Abbey (Penance) - Upgrade",2)),
            "Abbey (Penance) - Upgrade 3":lambda state:(UpgradeState(state,"abbey","Abbey (Penance) - Upgrade",3)),
            "Abbey (Penance) - Upgrade 4":lambda state:(UpgradeState(state,"abbey","Abbey (Penance) - Upgrade",4)),
            "Abbey (Penance) - Upgrade 5":lambda state:(UpgradeState(state,"abbey","Abbey (Penance) - Upgrade",5)),
            "Abbey (Penance) - Upgrade 6":lambda state:(UpgradeState(state,"abbey","Abbey (Penance) - Upgrade",6)),

            #BOSSES
            #Ruins
            "Defeat Prophet - 1":lambda state:(BossState(state,"Prophet Unlock - 1")),
            "Defeat Prophet - 2":lambda state:(BossState(state,"Prophet Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Prophet - 3":lambda state:(BossState(state,"Prophet Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Prophet's Eye":lambda state:(BossState(state,"Prophet Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            "Defeat Necromancer - 1":lambda state:(BossState(state,"Necromancer Unlock - 1")),
            "Defeat Necromancer - 2":lambda state:(BossState(state,"Necromancer Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Necromancer - 3":lambda state:(BossState(state,"Necromancer Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Necromancer's Collar":lambda state:(BossState(state,"Necromancer Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            #Warrens
            "Defeat Flesh - 1":lambda state:(BossState(state,"Flesh Unlock - 1")),
            "Defeat Flesh - 2":lambda state:(BossState(state,"Flesh Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Flesh - 3":lambda state:(BossState(state,"Flesh Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Flesh's Heart":lambda state:(BossState(state,"Flesh Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            "Defeat Swine - 1":lambda state:(BossState(state,"Swine Unlock - 1")),
            "Defeat Swine - 2":lambda state:(BossState(state,"Swine Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Swine - 3":lambda state:(BossState(state,"Swine Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Wilbur's Flag":lambda state:(BossState(state,"Swine Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            #Weald
            "Defeat Pounder - 1":lambda state:(BossState(state,"Pounder Unlock - 1")),
            "Defeat Pounder - 2":lambda state:(BossState(state,"Pounder Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Pounder - 3":lambda state:(BossState(state,"Pounder Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Fuseman's Matchstick":lambda state:(BossState(state,"Pounder Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            "Defeat Hag - 1":lambda state:(BossState(state,"Hag Unlock - 1")),
            "Defeat Hag - 2":lambda state:(BossState(state,"Hag Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Hag - 3":lambda state:(BossState(state,"Hag Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Hag's Ladle":lambda state:(BossState(state,"Hag Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            #Cove
            "Defeat Crew - 1":lambda state:(BossState(state,"Crew Unlock - 1")),
            "Defeat Crew - 2":lambda state:(BossState(state,"Crew Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Crew - 3":lambda state:(BossState(state,"Crew Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Crew's Bell":lambda state:(BossState(state,"Crew Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            "Defeat Siren - 1":lambda state:(BossState(state,"Siren Unlock - 1")),
            "Defeat Siren - 2":lambda state:(BossState(state,"Siren Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",1) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",1) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",1)),
            "Defeat Siren - 3":lambda state:(BossState(state,"Siren Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),
            "Find Siren's Conch":lambda state:(BossState(state,"Siren Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",2) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",2) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",2)),

            #Vvulf
            "Defeat Vvulf":lambda state:(BossState(state,"Vvulf Unlock") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),
            "Find Vvulf's Tassel":lambda state:(BossState(state,"Vvulf Unlock") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),

            #DARKEST DUNGEON
            "Complete Darkest Dungeon Assault 1":lambda state:(DDState(state,"Darkest Dungeon Assault Unlock - 1") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),
            "Complete Darkest Dungeon Assault 2":lambda state:(DDState(state,"Darkest Dungeon Assault Unlock - 2") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),
            "Complete Darkest Dungeon Assault 3":lambda state:(DDState(state,"Darkest Dungeon Assault Unlock - 3") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),
            "Complete Darkest Dungeon Assault 4":lambda state:(DDState(state,"Darkest Dungeon Assault Unlock - 4") and UpgradeState(state,"blacksmith","Blacksmith (Armorsmithing) - Upgrade",3) and UpgradeState(state,"blacksmith","Blacksmith (Weaponsmithing) - Upgrade",3) and UpgradeState(state,"guild","Guild (Instructor) - Upgrade",3)),
        }

        for name, rule in rules.items():
            try:
                location = self.world.multiworld.get_location(name,self.world.player)
            except KeyError:
                continue  # location not created for this player's options
            add_rule(location, rule)