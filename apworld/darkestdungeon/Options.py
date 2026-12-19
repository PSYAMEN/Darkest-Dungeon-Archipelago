import typing, random
from dataclasses import dataclass
from Options import T, Choice, Range, OptionSet, Toggle, DefaultOnToggle, ItemDict, DeathLink, PerGameCommonOptions, StartInventoryPool, Removed, OptionGroup, Visibility
from .Items import item_groups

class EndGoal(Choice):
    """
    If the end goal is killing all bosses (including Vvulf unless exluded)
    """
    display_name = "Goal"
    option_dd = 0
    option_boss = 1
    default = 0

class ReqTalismant(Choice):
    """
    How many Talismant of the Flame are needed to do DD2 (this will chage game logic and make it more likely to recieve them befor recieving DD2)
    """
    display_name="Talismant"
    option_easy=3
    option_normal=2
    option_hard=1
    option_good_luck=0
    default=3

class Trinkets(OptionSet):
    """
    All trinkets to be randomised
    Ancestor : All non Shuffler drop Anestors trinkets
    Shuffler : All Shuffler trinkets
    Boss : Venteran boss drop (Matchstick,Prophets's eye,...)
    Shreik : All Shreik trinkets (will need to lose 8 trinkets to trigger its quest every time)
    Enemy : Enemy specific trinkets (Collectors heads, Madman's boxes, Bone Royalty's goblet)
    Talisment : Shuffle in Talisment of the Flame
    Vvulf : put Vvulf's Tassel in he pool
    """
    display_name = "Trinkets"
    valid_keys = {
        "ancestor",
        "shuffler",
        "boss",
        "shreik",
        "enemy",
        "talisment",
        "vvulf"
    }
    default = valid_keys

class Building(OptionSet):
    """
    What building upgrades will be randomised
    """
    display_name = "Buildings"
    valid_keys = {
        "coach",
        "sanitarium",
        "tavern",
        "survivalist",
        "abbey",
        "guild",
        "blacksmith",
        "wagon"
    }
    default = valid_keys

class Bosses(OptionSet):
    """
    What building upgrades will be randomised
    """
    display_name = "Buildings"
    valid_keys = {
        "necromancer",
        "prophet",
        "swine",
        "flesh",
        "hag",
        "pounder",
        "siren",
        "crew",
        "vvulf"
    }
    default = valid_keys


class Lore(Toggle):
    """
    Weather or not to inlude the journal entries (filler items)
    """
    display_name="Lore"

class DDCredit(DefaultOnToggle):
    """
    Darkest dungeon quests availablity are checks 
    """
    display_name="DD quests" 

class DarkestDeathLink(DeathLink):
    """
    When you die, everyone dies. The reverse is also true.

    This option can be changed later.
    """

class DeathLinkAmnesty(Range):
    """
    Choose how many deaths must happen before a death link is sent to the multiworld.
    """
    display_name = "Death Link Amnesty"
    range_start = 1
    range_end = 10
    default = 1

@dataclass
class DarkestOptions(PerGameCommonOptions):
    goal:EndGoal
    talismant:ReqTalismant
    trinkets:Trinkets
    buildings:Building
    bosses:Bosses
    lore:Lore
    ddcredit:DDCredit
    death_link:DarkestDeathLink
    amnesty:DeathLinkAmnesty


option_groups:typing.List[OptionGroup]= [
    OptionGroup("Difficulty",[
        EndGoal,
        ReqTalismant
    ]),
    OptionGroup("Checks",[
        Trinkets,
        Building,
        Bosses,
        Lore,
        DDCredit,
    ]),
    OptionGroup("Death Link",[
        DarkestDeathLink,
        DeathLinkAmnesty
    ])
]
