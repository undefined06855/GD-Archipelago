from __future__ import annotations

from Options import OptionError

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

def check_options(world: GDWorld):
    if world.options.win_condition == world.options.win_condition.option_coins_collected:
        coin_sum = sum(level.coins for level in world.levels)
        if coin_sum < world.options.win_condition_amount:
            raise OptionError(
                f"You must select levels that contain enough coins for your pool! "
                f"Coins required: {world.options.win_condition_amount}, coins in all {len(world.levels)} levels: {coin_sum}!"
            )
    else:
        if world.options.win_condition_amount > len(world.levels):
            raise OptionError(
                f"You must select enough levels for the win condition amount! "
                f"Levels required to win: {world.options.win_condition_amount}, level count: {len(world.levels)}! "
                f"(Try adding more pools!)"
            )

    if world.options.coin_placement == world.options.coin_placement.option_vanilla and not world.options.include_coin_completions:
        raise OptionError("If your coin placement is set to \"Vanilla\", you must also enable coin completions as valid checks!")

    if world.options.keep_vanilla_locks:
        # TODO: make this better? works probably though...
        coin_sum = sum(level.coins for level in world.levels if level.coin_requirement == 0)
        max_coins = max(level.coin_requirement for level in world.levels)

        if coin_sum < max_coins:
            level_with_max_coins = next((level for level in world.levels if level.coin_requirement == max_coins), None)
            assert level_with_max_coins
            raise OptionError(f"There are not enough coins ({coin_sum} from levels without coin requirement) to unlock "
                              f"the level with the highest coin requirement ({level_with_max_coins.name}, needing "
                              f"{max_coins} coins)! Enable more pools, or disable vanilla locks! (or just reroll, "
                              "maybe you got a bad seed)") # lol
