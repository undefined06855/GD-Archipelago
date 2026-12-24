from __future__ import annotations

from dataclasses import dataclass
from enum import Enum
from BaseClasses import ItemClassification
from Options import OptionError

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

class GDLocationType(Enum):
    UNKNOWN = 0
    COMPLETION = 1
    PRACTICE_COMPLETION = 2
    COIN = 5
    ALL_COINS = 6

class GDItemType(Enum):
    OTHER = 0
    COIN = 1
    UNLOCK = 2
    PROGRESSIVE_UNLOCK = 3
    FILLER = 4

@dataclass(frozen=True)
class RawGDLocation:
    name: str
    id: int
    location_type: GDLocationType
    level: GDLevel
    coin_index: int | None = None # see locations.py for usage

@dataclass(frozen=True)
class RawGDItem:
    name: str
    id: int
    item_type: GDItemType
    level: GDLevel | None
    classification: ItemClassification = ItemClassification.progression
    coin_index: int | None = None # see locations.py

@dataclass(frozen=True)
class RawGDRegion:
    name: str

@dataclass(frozen=True)
class OnlineGDLevel:
    name: str
    id: int

@dataclass(frozen=True)
class GDLevel:
    name: str
    id: int
    pools: frozenset[str]
    is_custom: bool = False
    coins: int = 3
    coin_requirement: int = 0
    online_level: OnlineGDLevel | None = None

    def to_locations(self) -> list[RawGDLocation]:
        locations: list[RawGDLocation] = []

        locations.append(RawGDLocation(f"{self.name} Completed", self.id*10+0, GDLocationType.COMPLETION, self))
        locations.append(RawGDLocation(f"{self.name} Practice Completed", self.id*10+1, GDLocationType.PRACTICE_COMPLETION, self))

        if self.coins >= 1: locations.append(RawGDLocation(f"{self.name} Coin 1", self.id*10+2, GDLocationType.COIN, self, coin_index=1))
        if self.coins >= 2: locations.append(RawGDLocation(f"{self.name} Coin 2", self.id*10+3, GDLocationType.COIN, self, coin_index=2))
        if self.coins >= 3: locations.append(RawGDLocation(f"{self.name} Coin 3", self.id*10+4, GDLocationType.COIN, self, coin_index=3))
        if self.coins > 0:  locations.append(RawGDLocation(f"{self.name} All Coins", self.id*10+5, GDLocationType.ALL_COINS, self))

        return locations

    def to_items(self) -> list[RawGDItem]:
        items: list[RawGDItem] = []

        items.append(RawGDItem(f"Unlock {self.name}", self.id*10+0, GDItemType.UNLOCK, self))

        if self.coins >= 1: items.append(RawGDItem(f"Coin ({self.name} #1)", self.id*10+1, GDItemType.COIN, self, coin_index=1))
        if self.coins >= 2: items.append(RawGDItem(f"Coin ({self.name} #2)", self.id*10+2, GDItemType.COIN, self, coin_index=2))
        if self.coins >= 3: items.append(RawGDItem(f"Coin ({self.name} #3)", self.id*10+3, GDItemType.COIN, self, coin_index=3))

        return items

    def to_region(self) -> RawGDRegion:
        return RawGDRegion(self.name)


vanilla_main_levels: list[GDLevel] = [
    GDLevel("Stereo Madness", 1, pools=frozenset([ "Main Levels" ])),
    GDLevel("Back On Track", 2, pools=frozenset([ "Main Levels" ])),
    GDLevel("Polargeist", 3, pools=frozenset([ "Main Levels" ])),
    GDLevel("Dry Out", 4, pools=frozenset([ "Main Levels" ])),
    GDLevel("Base After Base", 5, pools=frozenset([ "Main Levels" ])),
    GDLevel("Can't Let Go", 6, pools=frozenset([ "Main Levels" ])),
    GDLevel("Jumper", 7, pools=frozenset([ "Main Levels" ])),
    GDLevel("Time Machine", 8, pools=frozenset([ "Main Levels" ])),
    GDLevel("Cycles", 9, pools=frozenset([ "Main Levels" ])),
    GDLevel("xStep", 10, pools=frozenset([ "Main Levels" ])),
    GDLevel("Clutterfunk", 11, pools=frozenset([ "Main Levels" ])),
    GDLevel("Theory of Everything", 12, pools=frozenset([ "Main Levels" ])),
    GDLevel("Electroman Adventures", 13, pools=frozenset([ "Main Levels" ])),
    GDLevel("Electrodynamix", 15, pools=frozenset([ "Main Levels" ])),
    GDLevel("Hexagon Force", 16, pools=frozenset([ "Main Levels" ])),
    GDLevel("Blast Processing", 17, pools=frozenset([ "Main Levels" ])),
    GDLevel("Geometrical Dominator", 19, pools=frozenset([ "Main Levels" ])),
    GDLevel("Fingerdash", 21, pools=frozenset([ "Main Levels" ])),
    GDLevel("Dash", 22, pools=frozenset([ "Main Levels" ])),
]

vanilla_demons: list[GDLevel] = [
    GDLevel("Clubstep", 14, coin_requirement=10, pools=frozenset([ "Main Levels (Demons)" ])),
    GDLevel("Theory of Everything 2", 18, coin_requirement=20, pools=frozenset([ "Main Levels (Demons)" ])),
    GDLevel("Deadlocked", 20, coin_requirement=30, pools=frozenset([ "Main Levels (Demons)" ])),
]

vanilla_tower_levels: list[GDLevel] = [
    GDLevel("The Tower", 5001, pools=frozenset([ "Tower Levels" ])),
    GDLevel("The Sewers", 5002, pools=frozenset([ "Tower Levels" ])),
    GDLevel("The Cellar", 5003, pools=frozenset([ "Tower Levels" ])),
    GDLevel("The Secret Hollow", 5004, pools=frozenset([ "Tower Levels" ])),
]

vanilla_the_challenge: list[GDLevel] = [
    GDLevel("The Challenge", 3001, coins=0, pools=frozenset([ "The Challenge" ]))
]

# TODO: allow customising coin locks for custom levels as well as knowing how many coins the levels have?
custom_level_base = 100_000_000
custom_level_pools = frozenset([ "Custom", "Harder and Insane Levels", "Easy Demons", "Medium Demons", "Hard Demons", "Insane Demons", "Extreme Demons" ])
custom_levels = [ GDLevel(f"Custom Level {i}", custom_level_base+i, pools=custom_level_pools, coins=0, is_custom=True) for i in range(100) ]

all_levels = [
    *vanilla_main_levels,
    *vanilla_demons,
    *vanilla_tower_levels,
    *vanilla_the_challenge,
    *custom_levels
]

def get_levels_chosen(world: GDWorld):
    all_levels: list[GDLevel] = []

    if len(world.options.chosen_pools.value) == 0:
        raise OptionError("No pools were chosen! Please choose at least one pool of levels.")

    pools_for_vanilla_option_names = {
        "Main Levels": vanilla_main_levels,
        "Main Levels (Demons)": vanilla_demons,
        "Tower Levels": vanilla_tower_levels,
        "The Challenge": vanilla_the_challenge,
    }

    chosen_base_game_pools = [ pool for pool in world.options.chosen_pools.value if pool in pools_for_vanilla_option_names.keys() ]
    chosen_online_pools = [ pool for pool in world.options.chosen_pools.value if pool not in chosen_base_game_pools ]

    chosen_base_game_pools.sort()
    chosen_online_pools.sort()

    vanilla_levels: list[GDLevel] = []
    for pool in chosen_base_game_pools:
        vanilla_levels += pools_for_vanilla_option_names[pool]

    world.random.shuffle(vanilla_levels)
    all_levels += vanilla_levels[:world.options.main_level_count]

    if len(chosen_online_pools) > 0:
        # no shuffling needed here since we want the first n items from here anyways, the randomness comes from choosing
        # what actual levels these "Custom Level x" regions actually mean
        if world.options.online_level_count > 0:
            # make it divisible by the amount of pools
            real_count = len(chosen_online_pools) * (world.options.online_level_count // len(chosen_online_pools))
            all_levels += custom_levels[:real_count]


    # important!! sort all_levels so that levels with a lock come at the end if we have vanilla locks enabled
    # this is so that progressive unlocks unlock levels without locks FIRST to make seeds more possible
    # this isn't really a good fix i dont think? but it's definitely the simplest
    if world.options.keep_vanilla_locks:
        all_levels.sort(key=lambda level: level.coin_requirement)

    return all_levels
