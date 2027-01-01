from __future__ import annotations

from typing import TYPE_CHECKING, Any
if TYPE_CHECKING:
    from world import GDWorld

def fill_slot_data(world: GDWorld) -> dict[str, Any]:
    level_json: list[dict[str, Any]] = []

    for level in world.levels:
        level_data = {}

        level_data["ap_name"] = level.name
        level_data["ap_id"] = level.id
        level_data["pools"] = level.pools
        level_data["is_online"] = False
        level_data["coins"] = level.coins
        level_data["coin_requirement"] = level.coin_requirement

        if level.online_level is not None:
            level_data["is_online"] = True
            level_data["online_name"] = level.online_level.name
            level_data["online_id"] = level.online_level.id
            level_data["online_creator"] = level.online_level.creator
            level_data["online_pool"] = level.online_level.pool

        level_json.append(level_data)

    return {
        "levels": level_json,
        "settings": {
            # maybe find a better way to do this
            # TODO: remove unnecessary settings from here once mod is done
            "chosen_pools": world.options.chosen_pools.value,
            "custom_levels": world.options.custom_levels.value,
            "main_level_count": world.options.main_level_count.value,
            "online_level_count": world.options.online_level_count.value,
            "win_condition": world.options.win_condition.value,
            "win_condition_amount": world.options.win_condition_amount.value,
            "death_link": world.options.death_link.value > 0,
            "death_link_deaths_required": world.options.death_link_deaths_required.value,
            "include_normal_completions": world.options.include_normal_completions.value > 0,
            "include_practice_completions": world.options.include_practice_completions.value > 0,
            "include_coin_completions": world.options.include_coin_completions.value > 0,
            "include_all_coin_completions": world.options.include_all_coin_completions.value > 0,
            "keep_vanilla_locks": world.options.keep_vanilla_locks.value > 0,
            "coin_placement": world.options.coin_placement.value,
            "unlocked_levels_num": world.options.unlocked_levels_num.value,
            "progressive_unlock": world.options.progressive_unlock.value > 0
        }
    }
