from __future__ import annotations

from dataclasses import dataclass
from Options import OptionError
from BaseClasses import Item, ItemClassification

from .utils import flat
from .levels import GDLevel, RawGDItem, GDItemType
from . import levels

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

class GDItem(Item):
    game = "Geometry Dash"

def to_real_item(item: RawGDItem, world: GDWorld):
    # make coins useful progression if vanilla locks are enabled (since they're going to be pretty important)
    # else they just end up being filler
    # maybe this can be expanded in the future for custom locks etc.
    classification = item.classification
    if item.item_type == GDItemType.COIN:
        if world.options.keep_vanilla_locks:
            classification = ItemClassification.useful | ItemClassification.progression
        else:
            classification = ItemClassification.filler

    return GDItem(item.name, classification, item.id, world.player)

progressive_unlock_item_base = 200_000_000
progressive_unlock_item = RawGDItem("Progressive Level Unlock", progressive_unlock_item_base, GDItemType.PROGRESSIVE_UNLOCK, None)

# filler items will be icon unlocks
# TODO: trap items?
filler_item_base = 300_000_000
all_filler_items = [
    # start from index 2 for most of these since the first icon is already unlocked
    *[ RawGDItem(f"Unlock Cube {i}", filler_item_base+i+0000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(5, 486) ],
    *[ RawGDItem(f"Unlock Ship {i}", filler_item_base+i+1000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 170) ],
    *[ RawGDItem(f"Unlock Ball {i}", filler_item_base+i+2000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 119) ],
    *[ RawGDItem(f"Unlock UFO {i}", filler_item_base+i+3000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 150) ],
    *[ RawGDItem(f"Unlock Wave {i}", filler_item_base+i+4000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 97) ],
    *[ RawGDItem(f"Unlock Robot {i}", filler_item_base+i+5000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 69) ], # nice
    *[ RawGDItem(f"Unlock Spider {i}", filler_item_base+i+6000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 70) ],
    *[ RawGDItem(f"Unlock Swing {i}", filler_item_base+i+7000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 44) ],
    *[ RawGDItem(f"Unlock Jetpack {i}", filler_item_base+i+8000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 9) ],
    *[ RawGDItem(f"Unlock Color 1 {i}", filler_item_base+i+9000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(5, 107) ],
    *[ RawGDItem(f"Unlock Color 2 {i}", filler_item_base+i+10000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(5, 107) ],
    *[ RawGDItem(f"Unlock Death Effect {i}", filler_item_base+i+11000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 21) ],
    *[ RawGDItem(f"Unlock Trail {i}", filler_item_base+i+12000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 8) ],
    *[ RawGDItem(f"Unlock Ship Fire {i}", filler_item_base+i+13000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(2, 7) ],
    *[ RawGDItem(f"Unlock Glow", filler_item_base+i+14000, GDItemType.FILLER, None, ItemClassification.filler) for i in range(1) ], # good luck
]

all_items: list[RawGDItem] = [
    *flat([ level.to_items() for level in levels.all_levels ]),
    progressive_unlock_item,
    *all_filler_items
]

item_name_to_id = { item.name: item.id for item in all_items }
all_coins = [ item.name for item in all_items if item.item_type == GDItemType.COIN ]
all_unlocks = [ item.name for item in all_items if item.item_type == GDItemType.UNLOCK ]

# i mean in theory technically two unlock icon items could show up with the same number but oh well the chances of that
# are so low it really doesn't matter nobody will actually care
def get_random_filler_item_name(world: GDWorld):
    return world.random.choice(all_filler_items).name

def get_item_by_name(world: GDWorld, name: str):
    raw_item = next((item for item in all_items if item.name == name), None)
    assert raw_item # i hope
    return to_real_item(raw_item, world)

# thanks apquest
def create_all_items(world: GDWorld):
    itempool: list[RawGDItem] = flat([ level.to_items() for level in world.levels ])

    to_remove: list[RawGDItem] = []
    to_precollect: list[RawGDItem] = []

    # remove coin items from the pool if needed
    # (nowhere so that they appear.... nowhere (wow), and for vanilla so they dont get sorted in to the washing machine
    # of items that ap blends up (see regions.py))
    if world.options.coin_placement == world.options.coin_placement.option_vanilla \
    or world.options.coin_placement == world.options.coin_placement.option_nowhere:
        itempool = [ item for item in itempool if item.item_type != GDItemType.COIN ]

    # remove needed level unlocks from itempool and call push_precollected on them
    if world.options.unlocked_levels_num == -1 or world.options.unlocked_levels_num >= len(world.levels):
        for item in itempool:
            if item.item_type == GDItemType.UNLOCK:
                to_precollect.append(item)
                to_remove.append(item)
    else:
        levels_to_remove = world.options.unlocked_levels_num
        if levels_to_remove > 0:
            # itempool must stay unshuffled, because of comment below (levels are sorted by coin requirement)
            for item in itempool:
                if item.item_type != GDItemType.UNLOCK:
                    continue

                # see levels.py, because we sort now this should never happen realistically unless you have weird
                # settings..?
                # # we dont want to initially unlock any levels that have a vanilla lock if we have the setting
                # # enabled, just in case for example we only unlock one level and that level is Deadlocked and we
                # # need 30 coins and uh oh now we can't do anything and we're softlocked
                # assert item.level is not None
                # if item.level.coin_requirement > 0 and world.options.keep_vanilla_locks:
                #     continue

                to_precollect.append(item)
                to_remove.append(item)
                levels_to_remove -= 1

                if levels_to_remove <= 0:
                    break

    for item in to_remove:
        itempool.remove(item)

    # remove all unlocks and just put in progressive unlocks instead if progressive unlock is enabled
    if world.options.progressive_unlock:
        unlocks_to_remove = []
        progressive_unlocks_needed = 0
        for item in itempool:
            if item.item_type == GDItemType.UNLOCK:
                unlocks_to_remove.append(item)
                progressive_unlocks_needed += 1

        for item in unlocks_to_remove:
            itempool.remove(item)

        itempool += [ progressive_unlock_item ] * progressive_unlocks_needed
        to_precollect = [ progressive_unlock_item ] * len(to_precollect)

    for item in to_precollect:
        world.push_precollected(to_real_item(item, world))

    world.multiworld.itempool += [ to_real_item(item, world) for item in itempool ]

    number_of_items = len(itempool)
    number_of_unfilled_locations = len(world.multiworld.get_unfilled_locations(world.player))
    number_of_fillers = number_of_unfilled_locations - number_of_items

    # add fillers...
    if number_of_fillers < 0:
        # ...damn
        raise OptionError(f"{-number_of_fillers} extra items than locations available! Enable more completion types or add more pools!")

    world.multiworld.itempool += [ world.create_filler() for _ in range(number_of_fillers) ]

    # if we have coins set to be in gd, plonk them in local items list
    if world.options.coin_placement == world.options.coin_placement.option_in_gd:
        world.options.local_items.value |= { item.name for item in itempool if item.item_type == GDItemType.COIN }
