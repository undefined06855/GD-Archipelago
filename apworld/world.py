from __future__ import annotations

from worlds.AutoWorld import World
from .items import GDItemType
from . import web_world, options, items, regions, locations, rules, levels, validation, online_levels

from typing import TYPE_CHECKING, Any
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
        online_levels.fetch_online_levels(self)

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

    def fill_slot_data(self) -> dict[str, Any]:
        level_json: list[dict[str, Any]] = []

        for level in self.levels:
            level_data = {}

            level_data["ap_id"] = level.id
            level_data["ap_name"] = level.name
            level_data["coin_requirement"] = level.coin_requirement

            if level.online_level is not None:
                level_data["online_id"] = level.online_level.id
                level_data["online_name"] = level.online_level.name

            level_json.append(level_data)

        return {
            "levels": level_json,
            # TODO: add settings here?
        }
