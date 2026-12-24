from typing import Any

def flat(list_of_lists: list[list[Any]]):
    # https://stackoverflow.com/a/952952/
    return [ x for xs in list_of_lists for x in xs ]
