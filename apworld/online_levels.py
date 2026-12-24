from __future__ import annotations

from .levels import OnlineGDLevel

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

def fetch_online_levels(world: GDWorld):
    # TODO: set online_level for custom levels in world.levels by fetching from gdhistory?
