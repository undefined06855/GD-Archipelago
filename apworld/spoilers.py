from __future__ import annotations

from typing import TYPE_CHECKING, TextIO
if TYPE_CHECKING:
    from .world import GDWorld

def write_spoilers(world: GDWorld, handle: TextIO):
    handle.write("\nGeometry Dash Levels:\n")
    for level in world.levels:
        handle.write(f"{level.id}: {level.name} ({level.coins} coins{", online" if level.is_custom else ""})\n")

    handle.write("\nGeometry Dash Online Levels:\n")
    for level in world.levels:
        if level.online_level is None:
            continue

        handle.write(f"{level.name} = {level.online_level.name} by {level.online_level.creator} ({level.online_level.id}), from pool {level.online_level.pool}\n")
