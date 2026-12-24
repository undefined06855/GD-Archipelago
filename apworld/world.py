from __future__ import annotations

from worlds.AutoWorld import World
from .items import GDItemType
from . import web_world, options, items, regions, locations, rules, levels, validation

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .levels import GDLevel

class GDWorld(World):
    """Geometry Dash, the simple mobile game about jumping over spikes an- what do you mean people are making *other*
    games in the editor? What the hell is a two point two?

    TODO: BetterDescription
    """

    game = "Geometry Dash"

    web = web_world.GDWebWorld()
    options_dataclass = options.GDOptions
    options: options.GDOptions # pyright: ignore[reportIncompatibleVariableOverride]?

    location_name_to_id = locations.location_name_to_id
    item_name_to_id = items.item_name_to_id

    origin_region_name = "LevelSelectLayer"

    item_name_groups = {
        "coins": set(items.all_coins),
        "unlocks": set(items.all_unlocks),
        "progressive_unlocks": { items.progressive_unlock_item.name },
    }

    # extra data below
    levels: list[GDLevel]

    def generate_early(self) -> None:
        self.levels = levels.get_levels_chosen(self)
        validation.check_options(self)

        # if we have coins in gd, plonk them in local items list
        if self.options.coin_placement == self.options.coin_placement.option_in_gd:
            self.options.local_items.value |= {
                item.name for level in self.levels for item in level.to_items()
                if item.item_type == GDItemType.COIN
            }

    def create_regions(self) -> None:
        regions.create_all_regions(self)
        locations.create_all_locations(self)

    def set_rules(self) -> None:
        rules.set_completion_condition(self)

    def create_items(self) -> None:
        items.create_all_items(self)

    def create_item(self, name: str) -> items.GDItem:
        return items.get_item_by_name(self, name)

    def get_filler_item_name(self) -> str:
        return items.get_random_filler_item_name(self)
