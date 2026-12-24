from __future__ import annotations

from BaseClasses import Region, CollectionState

from .locations import GDLocation
from .items import GDItem
from .levels import GDLevel, RawGDRegion
from .events import GDEvent
from . import levels

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

def to_real_region(level: GDLevel, world: GDWorld) -> Region:
    raw_region = level.to_region()
    return Region(raw_region.name, world.player, world.multiworld)

# this logic would probably be pretty unreadable if done as a rule builder
# especially since it can be (partially) customised
def can_enter(level: GDLevel, level_index: int, world: GDWorld, state: CollectionState) -> bool:
    if world.options.keep_vanilla_locks:
        if world.options.coin_placement == world.options.coin_placement.option_vanilla \
        or world.options.coin_placement == world.options.coin_placement.option_nowhere:
            # if coin items don't matter, just count coins collected
            coin_count = state.count(GDEvent.COIN_COLLECTED, world.player)
            if level.coin_requirement > coin_count:
                return False
        else:
            # if coin items do matter
            coin_count = state.count_group("coins", world.player)
            if level.coin_requirement > coin_count:
                return False

    # must match name in items.py
    if state.has(f"Unlock {level.name}", world.player):
        return True

    if state.count_group("progressive_unlocks", world.player) > level_index:
        return True

    # note that there are no checks for world.options.unlocked_levels_num, since we give the player the unlocks for the
    # levels in push_precollected

    return False

def create_all_regions(world: GDWorld):
    level_select_layer = Region("LevelSelectLayer", world.player, world.multiworld, "Main Menu")
    world.multiworld.regions.append(level_select_layer)

    all_levels = world.levels

    for i, level in enumerate(world.levels):
        region = to_real_region(level, world)
        world.multiworld.regions.append(region)

        level_select_layer.connect(
            region,
            f"Enter level {level.name}",
            lambda state, level=level, i=i: can_enter(level, i, world, state)
        )

        region.add_event(
            f"{level.name} Cleared",
            GDEvent.COMPLETION,
            location_type=GDLocation,
            item_type=GDItem
        )

        # allow clearing with zero coins to also count towards an all coins completion if the level has zero coins
        # (tldr just dont have a coins > 0 check here)
        region.add_event(
            f"{level.name} Cleared, All Coins",
            GDEvent.ALL_COINS_COMPLETION,
            location_type=GDLocation,
            item_type=GDItem
        )


        if level.coins >= 1:
            region.add_event(
                f"{level.name} Coin 1 Collected",
                GDEvent.COIN_COLLECTED,
                location_type=GDLocation,
                item_type=GDItem
            )

        if level.coins >= 2:
            region.add_event(
                f"{level.name} Coin 2 Collected",
                GDEvent.COIN_COLLECTED,
                location_type=GDLocation,
                item_type=GDItem
            )

        if level.coins >= 3:
            region.add_event(
                f"{level.name} Coin 3 Collected",
                GDEvent.COIN_COLLECTED,
                location_type=GDLocation,
                item_type=GDItem
            )
