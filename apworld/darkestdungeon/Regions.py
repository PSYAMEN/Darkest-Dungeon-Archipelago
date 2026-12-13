from typing import List
from dataclasses import dataclass
from enum import Enum


class Locations(Enum):
    Ruins=0
    Warrens=1
    Weald=2
    Cove=3
    BrigandsHideout=4
    DarkestDungeon=5

class Buildings(Enum):
    Stage_Coach=0
    Nomad_Wagon=1
    Sanitarium=2
    Blacksmith=3
    Tavern=4
    Abbey=5
    Guild=6
    Survivalist=7


@dataclass
class DDRegion:
    short_name: str
    full_name: str

@dataclass
class LocationRegion(DDRegion):
    location: Locations

@dataclass
class BuildingRegion(DDRegion):
    building: Buildings

class Regions:
    ancestor = DDRegion("ancestor","Ancestor Trinket")
    lore = DDRegion("lore","Ancestors Journal Pages")
    trinkets = DDRegion("trinkets","various unique trinkets")

    coach = BuildingRegion("coach","Stage Coach",Buildings.Stage_Coach)
    wagon = BuildingRegion("wagon","Nomad Wagon",Buildings.Nomad_Wagon)
    sanitarium = BuildingRegion("sanitarium","Sanitarium",Buildings.Sanitarium)
    blacksmith = BuildingRegion("blacksmith","Blacksmith",Buildings.Blacksmith)
    tavern = BuildingRegion("tavern","Tavern",Buildings.Tavern)
    abbey = BuildingRegion("abbey","Abbey",Buildings.Abbey)
    guild = BuildingRegion("guild","Guild",Buildings.Guild)
    survivalist = BuildingRegion("survivalist","Survivalist",Buildings.Survivalist)

    ruins = LocationRegion("ruins","Ruins",Locations.Ruins)
    warrens = LocationRegion("warrens","Warrens",Locations.Warrens)
    weald = LocationRegion("weald","Weald",Locations.Weald)
    cove = LocationRegion("cove","Cove",Locations.Cove)
    brigands = LocationRegion("brigands","Brigands Hideout",Locations.BrigandsHideout)
    dd = LocationRegion("dd","Darkest Dungeon",Locations.DarkestDungeon)

    all_regions: List[DDRegion] = [
        ancestor,lore,trinkets,
        coach,wagon,sanitarium,blacksmith,tavern,abbey,guild,survivalist,
        ruins,warrens,weald,cove,brigands,dd
    ]

    @classmethod
    def get_from_short_name(cls, name: str) -> DDRegion:
        for region in cls.all_regions:
            if region.short_name == name:
                return region
        return None

    
    @classmethod
    def get_from_full_name(cls, name: str) -> DDRegion:
        for region in cls.all_regions:
            if region.full_name == name:
                return region
        return None

    @classmethod
    def get_from_hamlet(cls,building : Buildings) -> DDRegion:
        for region in [region for region in cls.all_regions if isinstance(region, BuildingRegion)]:
            if region.building == building:
                return region
        return None
    
    @classmethod
    def get_from_dungeons(cls,dungeon : Locations) -> DDRegion:
        for region in [region for region in cls.all_regions if isinstance(region, LocationRegion)]:
            if region.location == dungeon:
                return region
        return None