from __future__ import annotations

import requests
from Options import OptionError

from io import StringIO

from .levels import OnlineGDLevel
from .options import OnlinePools, BuiltinPools
from . import options

from typing import TYPE_CHECKING
if TYPE_CHECKING:
    from .world import GDWorld

# https://boomlings.dev/endpoints/levels/getGJLevels21
# TODO: more than 10 levels per pool?

class ServerError(Exception):
    pass

def parse_rob_kv(rob: str, delimiter: str = ":") -> dict[int, str]:
    split = rob.split(delimiter)
    last_key: int | None = None
    ret = {}
    for chunk in split:
        if last_key is None:
            last_key = int(chunk)
        else:
            ret[last_key] = chunk
            last_key = None
    return ret

# returns an int which is the amount of pages if pages is None, else returns a list of the levels chosen
def fetch_for_pool(pool: str, page: int, world: GDWorld) -> list[OnlineGDLevel]:
    endpoint = "https://www.boomlings.com/database/getGJLevels21.php"

    search_type = "19" if pool == OnlinePools.CUSTOM else "0" # 19 = list of level ids, 0 = normal search
    search_query = ",".join(world.options.custom_levels.value) if pool == OnlinePools.CUSTOM else ""
    diff = "" if pool == OnlinePools.CUSTOM else \
           "4,5" if pool == OnlinePools.HARDER_INSANE_LEVELS else \
           "-2" # demons
    demon_filter = "" if pool == OnlinePools.CUSTOM or pool == OnlinePools.HARDER_INSANE_LEVELS else \
        "1" if pool == OnlinePools.EASY_DEMONS else \
        "2" if pool == OnlinePools.MEDIUM_DEMONS else \
        "3" if pool == OnlinePools.HARD_DEMONS else \
        "4" if pool == OnlinePools.INSANE_DEMONS else \
        "5" if pool == OnlinePools.EXTREME_DEMONS else ""

    response = requests.post(
        endpoint,
        data={
            "secret": "Wmfd2893gb7",
            "str": search_query,
            "type": search_type,
            "diff": diff,
            "demonFilter": demon_filter,
            "page": str(page)
        },
        headers={
            "User-Agent": ""
        }
    ).text

    if response.startswith("-") and len(response) < 5: # idk man atp
        raise ServerError(f"The GD servers returned an error ({response}) fetching levels for {pool}! "
                            "Either the GD servers are down, you are being rate limited, or this is a bug!!")

    levels: list[OnlineGDLevel] = []

    split = response.split("#", 2)
    levels_str = split[0].split("|")
    creators_str = split[1].split("|")

    creators = {
        int(part.split(":")[0]): part.split(":")[1] for part in creators_str
    }

    for i in range(len(levels_str)):
        level_str = parse_rob_kv(levels_str[i])
        levels.append(OnlineGDLevel(
            name=level_str[2],
            id=int(level_str[1]),
            creator=creators[int(level_str[6])],
            pool=pool,
            coins=int(level_str[37])
        ))

    return levels

def fetch_online_levels(world: GDWorld):
    chosen_online_pools = [ pool for pool in world.options.chosen_pools.value if pool in options.online_pools ]
    online_level_count = len([ level for level in world.levels if not level.is_custom ])
    levels_per_pool = online_level_count // len(chosen_online_pools)

    # hand picked, do not update (updating would mean breaking old seeds)
    # i don't think there's a good way of doing this
    # and regardless, this means that terrible levels won't ever get picked (sorting is by most liked by default)
    max_pages_for_pools: dict[str, int] = {
        OnlinePools.CUSTOM: 0,
        OnlinePools.HARDER_INSANE_LEVELS: 500, # server won't return any past page 500
        OnlinePools.EASY_DEMONS: 310,
        OnlinePools.MEDIUM_DEMONS: 274,
        OnlinePools.HARD_DEMONS: 195,
        OnlinePools.INSANE_DEMONS: 156,
        OnlinePools.EXTREME_DEMONS: 189
    }

    pool_levels: dict[str, list[OnlineGDLevel]] = {}
    for pool in chosen_online_pools:
        pool_levels[pool] = fetch_for_pool(pool, world.random.randint(0, max_pages_for_pools[pool]), world)
        if len(pool_levels[pool]) < levels_per_pool:
            if pool == "Custom":
                raise OptionError(
                    f"You have not provided enough custom levels to fill the level pool! {levels_per_pool} levels are "
                    f"needed, but you only provided {len(pool_levels[pool])}!!"
                )
            else:
                raise OptionError(
                    f"There are not enough online levels for {pool} to fill the amount of levels needed "
                    f"({levels_per_pool}, you have {len(pool_levels[pool])})!! Note that at the moment, only 10 levels "
                    "per pool are currently supported, if you want more, use Custom. This will likely change in the "
                    "future!!"
                )

        pool_levels[pool] = pool_levels[pool][:levels_per_pool]

    for level in world.levels:
        if not level.is_custom:
            continue

        if len(pool_levels.keys()) == 0:
            # is this even possible at this point? if this happens please let me know
            raise OptionError("There are not enough pools for the amount of online levels chosen!")

        current_pool = list(pool_levels.keys())[0]
        current_pool_contents = pool_levels[current_pool]

        level.online_level = current_pool_contents.pop(0)
        level.coins = level.online_level.coins

        if len(pool_levels[current_pool]) == 0:
            pool_levels.pop(current_pool)
