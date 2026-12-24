from enum import StrEnum
# for things that need to be tracked to test for victory

class GDEvent(StrEnum):
    COMPLETION = "Level Completion"
    ALL_COINS_COMPLETION = "Level Completion (All Coins)"
    COIN_COLLECTED = "Coin Collected"
