from __future__ import annotations

from rule_builder.rules import Has

from .locations import GDLocation
from .events import GDEvent
from .items import GDItem

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

def set_completion_condition(world: GDWorld):
    world.get_region("LevelSelectLayer").add_event(
        "Victory", "Victory",
        lambda state:
               (world.options.win_condition == world.options.win_condition.option_levels_completed and state.count(GDEvent.COMPLETION, world.player) >= world.options.win_condition_amount)
            or (world.options.win_condition == world.options.win_condition.option_levels_completed_w_all_coins and state.count(GDEvent.ALL_COINS_COMPLETION, world.player) >= world.options.win_condition_amount)
            or (world.options.win_condition == world.options.win_condition.option_coins_collected and state.count(GDEvent.COIN_COLLECTED, world.player) >= world.options.win_condition_amount),
        GDLocation, GDItem
    )

    world.set_completion_rule(Has("Victory"))
