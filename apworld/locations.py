from __future__ import annotations

from BaseClasses import Location

from .utils import flat
from .levels import GDLocationType, GDLevel
from . import levels

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

location_name_to_id = {
    location.name: location.id for location in flat([ level.to_locations() for level in levels.world.levels ])
}

def to_real_locations(level: GDLevel, world: GDWorld):
    locations: list[GDLocation] = []

    for raw_location in level.to_locations():
        if not world.options.include_normal_completions and raw_location.location_type == GDLocationType.COMPLETION:
            continue

        if not world.options.include_practice_completions and raw_location.location_type == GDLocationType.PRACTICE_COMPLETION:
            continue

        if not world.options.include_all_coin_completions and raw_location.location_type == GDLocationType.ALL_COINS:
            continue

        if not world.options.include_coin_completions and raw_location.location_type == GDLocationType.COIN:
            continue

        location = GDLocation(world.player, raw_location.name, raw_location.id, world.get_region(level.to_region().name))

        # place a coin at this location if coin placement is set to vanilla
        if world.options.coin_placement == world.options.coin_placement.option_vanilla:
            items = raw_location.level.to_items()
            this_coin_item = next((item for item in items if item.coin_index == raw_location.coin_index), None)
            assert this_coin_item
            coin_item = world.create_item(this_coin_item.name)
            location.place_locked_item(coin_item)

        locations.append(location)

    return locations

class GDLocation(Location):
    game = "Geometry Dash"

def create_all_locations(world: GDWorld):
    world.levels = world.levels

    for level in world.levels:
        world.get_region(level.to_region().name).locations += to_real_locations(level, world)
