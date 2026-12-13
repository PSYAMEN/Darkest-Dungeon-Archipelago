
from dataclasses import dataclass

from Options import (
    Choice,
    Toggle,
    PerGameCommonOptions,
)


# =========================
# VICTORY GOAL
# =========================

class Goal(Choice):
    """
    Determines the player's victory condition.
    """

    display_name = "Victory Goal"

    option_all_bosses = 0
    option_darkest_dungeon = 1
    alias_dd4 = 1  # old name, so existing YAMLs keep working


    default = 1


# =========================
# DUNGEON REGIONS
# =========================

class Ruins(Toggle):
    """Include the Ruins: its boss locations, boss trinkets and boss credits. Turn off to skip the Ruins entirely."""
    display_name = "Randomize Ruins Locations"
    default = 1


class Weald(Toggle):
    """Include the Weald: its boss locations, boss trinkets and boss credits. Turn off to skip the Weald entirely."""
    display_name = "Randomize Weald Locations"
    default = 1


class Warrens(Toggle):
    """Include the Warrens: its boss locations, boss trinkets and boss credits. Turn off to skip the Warrens entirely."""
    display_name = "Randomize Warrens Locations"
    default = 1


class Cove(Toggle):
    """Include the Cove: its boss locations, boss trinkets and boss credits. Turn off to skip the Cove entirely."""
    display_name = "Randomize Cove Locations"
    default = 1


class Brigands(Toggle):
    """Include the Brigands Hideout and the trinket found there."""
    display_name = "Randomize Brigands Hideout Locations"
    default = 1


# =========================
# ANCESTOR TRINKETS
# =========================

class AncestorTrinkets(Toggle):
    """Shuffle the nine Ancestor trinkets (coat, handkerchief, lantern and so on) into the multiworld."""
    display_name = "Shuffle Ancestor Trinkets"
    default = 1


class ShufflerTrinkets(Toggle):
    """Shuffle the five Ancestor trinkets dropped by the Shambler / Shuffling Horror into the multiworld."""
    display_name = "Shuffle Shuffler Ancestor Trinkets"
    default = 1


# =========================
# OTHER TRINKETS
# =========================

class BossTrinkets(Toggle):
    """Shuffle the trinkets awarded for beating each dungeon boss."""
    display_name = "Shuffle Boss Reward Trinkets"
    default = 1


class ShriekerTrinkets(Toggle):
    """Shuffle the four rewards of the Shrieker's Prize quest (talon, crowseye and the two feathers)."""
    display_name = "Shuffle Shrieker Trinkets"
    default = 1


class MiniBossTrinkets(Toggle):
    """Shuffle the trinkets that can drop from the Madman, Bone Royalty and the Collector."""
    display_name = "Shuffle Mini-Boss Trinkets"
    default = 1


# =========================
# LORE
# =========================

class Lore(Toggle):
    """Shuffle the journal and lore pages into the multiworld."""
    display_name = "Shuffle Lore"
    default = 1


# =========================
# BUILDINGS
# =========================

class StageCoach(Toggle):
    """Shuffle Stage Coach upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Stage Coach Upgrades"
    default = 1


class NomadWagon(Toggle):
    """Shuffle Nomad Wagon upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Nomad Wagon Upgrades"
    default = 1


class Sanitarium(Toggle):
    """Shuffle Sanitarium upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Sanitarium Upgrades"
    default = 1


class Blacksmith(Toggle):
    """Shuffle Blacksmith upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Blacksmith Upgrades"
    default = 1


class Tavern(Toggle):
    """Shuffle Tavern upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Tavern Upgrades"
    default = 1


class Abbey(Toggle):
    """Shuffle Abbey upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Abbey Upgrades"
    default = 1


class Guild(Toggle):
    """Shuffle Guild upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Guild Upgrades"
    default = 1


class Survivalist(Toggle):
    """Shuffle Survivalist upgrades: purchases become checks and the upgrades arrive as items."""
    display_name = "Shuffle Survivalist Upgrades"
    default = 1


# =========================
# CREDITS
# =========================

class BossCredits(Toggle):
    """Shuffle boss credits into the multiworld. Each boss has three credits. Apprentice is always open, Veteran needs the Apprentice credit and Champion needs the Veteran credit. Prophet, Crew and Brigand Pounder also need the matching credit of Necromancer, Siren and Hag. The third credit is a spare."""
    display_name = "Shuffle Boss Credits"
    default = 1


class DDCredits(Toggle):
    """Shuffle Darkest Dungeon Assault credits into the multiworld. Assault N needs credit N-1."""
    display_name = "Shuffle Darkest Dungeon Assault Credits"
    default = 1


# =========================
# GAME OPTIONS
# =========================

@dataclass
class DarkestDungeonOptions(PerGameCommonOptions):

    # Victory
    goal: Goal

    # Regions
    ruins: Ruins
    weald: Weald
    warrens: Warrens
    cove: Cove
    brigands: Brigands

    # Trinkets
    ancestor_trinkets: AncestorTrinkets
    shuffler_trinkets: ShufflerTrinkets
    boss_trinkets: BossTrinkets
    shrieker_trinkets: ShriekerTrinkets
    mini_boss_trinkets: MiniBossTrinkets

    # Credits
    boss_credits: BossCredits
    dd_credits: DDCredits

    # Lore
    lore: Lore

    # Buildings
    stage_coach: StageCoach
    nomad_wagon: NomadWagon
    sanitarium: Sanitarium
    blacksmith: Blacksmith
    tavern: Tavern
    abbey: Abbey
    guild: Guild
    survivalist: Survivalist
