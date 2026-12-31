from dataclasses import dataclass
from enum import StrEnum
from Options import Choice, PerGameCommonOptions, Range, NamedRange, Toggle, OptionSet, DefaultOnToggle

# not a setting
class OnlinePools(StrEnum):
    CUSTOM = "Custom"
    HARDER_INSANE_LEVELS = "Harder and Insane levels"
    EASY_DEMONS = "Easy Demons"
    MEDIUM_DEMONS = "Medium Demons"
    HARD_DEMONS = "Hard Demons"
    INSANE_DEMONS = "Insane Demons"
    EXTREME_DEMONS = "Extreme Demons"

online_pools = [ pool.value for pool in OnlinePools ]

# also not a setting
class BuiltinPools(StrEnum):
    MAIN_LEVELS = "Main Levels"
    MAIN_DEMONS = "Main Levels (Demons)"
    TOWER_LEVELS = "Tower Levels"
    THE_CHALLENGE = "The Challenge"

builtin_pools = [ pool.value for pool in BuiltinPools ]

class ChosenPools(OptionSet):
    """The list of available level pools that levels are taken from.
    Valid options are:
    - Main Levels               - All 19 non-demon main levels in the game
    - Main Levels (Demons)      - The 3 demon main levels in the game
    - Tower Levels              - The 4 tower levels
    - The Challenge             - The (not very much of a) Challenge
    - Custom                    - A chosen list of level IDs
    - Harder and Insane levels  - Random selection of rated harder and insane levels
    - Easy Demons               - Random selection of rated easy demons
    - Medium Demons             - Random selection of rated medium demons
    - Hard Demons               - Random selection of rated hard demons
    - Insane Demons             - Random selection of rated insane demons
    - Extreme Demons            - Random selection of rated extreme demons
    """

    display_name = "Level Pools"
    rich_text_doc = True

    valid_keys = [
        *builtin_pools,
        *online_pools
    ]

    default = [ "Main Levels", "Main Levels (Demons)", "Tower Levels" ]

class CustomLevels(OptionSet):
    """A list of the custom level IDs to add to the level list. Only applicable if "Custom" was chosen above.

    A random n selection of levels will be picked from this list, where n is the amount of levels that would be picked
    from every other online list (this is treated the same as say "Easy Demons" where a certain amount is picked). To
    pick all levels from this list, don't choose any other "online" pools from the above setting except for Custom
    (and then obviously, set online level count to the amount of options in this list)
    """

    display_name = "Custom Levels"

class MainLevelCount(Range):
    """The amount of base-game levels to generate (e.g. "Main Levels", "Main Levels (Demons)", "Tower Levels" and "The
    Challenge" from the chosen pools).
    """

    display_name = "Main Level Count"

    range_start = 0
    range_end = 26
    default = 12

class OnlineLevelCount(Range):
    """The amount of online levels to generate. The amount of levels from each online pool will be divided up evenly to
    reach this number.

    Note that this number should be divisible by the amount of online pools picked from the pool setting. If it is not,
    you will likely end up with a skew in the amount of levels picked from each pool!
    """

    display_name = "Online Level Count"

    range_start = 0
    range_end = 100
    default = 8

class DeathLink(Toggle):
    """Whether Death Link is enabled! Whenever you die, everyone else dies too.
    """

    display_name = "Death Link"

class DeathLinkDeathsRequired(Range):
    """How many deaths are needed to trigger a death for Death Link.
    """

    display_name = "Death Link Deaths Required"

    range_start = 1
    range_end = 20
    default = 3

class WinCondition(Choice):
    """The win condition for the Archipelago.

    Note that coins collected means how many coins you physically pick up, which is tracked separately to the coins that
    other players can give you and that can be randomised (which are used for locking levels like Clubstep if enabled).

    At the moment, all custom levels have zero coins, meaning you must have main level pools selected to be able to use
    coins collected.
    """

    display_name = "Win Condition"

    option_levels_completed = 0
    option_levels_completed_w_all_coins = 1
    option_coins_collected = 2
    default = 0

class WinConditionAmount(Range):
    """How much of the win condition is needed to win the Archipelago.
    """

    display_name = "Win Condition Amount Needed"

    range_start = 1
    range_end = 100
    default = 15

class IncludeNormalModeCompletions(DefaultOnToggle):
    """Whether to include completing a level normally as a valid location. This does not affect the win condition!
    """

    display_name = "Include Normal Completions"

class IncludePracticeCompletions(DefaultOnToggle):
    """Whether to include completing a level in practice mode as a valid location. This does not affect the win
    condition!
    """

    display_name = "Include Practice Completions"

class IncludeCoinCompletions(DefaultOnToggle):
    """Whether to include completing a level with the 1st, 2nd, and 3rd coins as valid locations. This does not affect
    the win condition!
    """

    display_name = "Include Coin Completions"

class IncludeAllCoinCompletions(DefaultOnToggle):
    """Whether to include completing a level with all coins as a valid location. This does not affect the win condition!
    """

    display_name = "Include All Coin Completions"

class KeepVanillaLocks(Toggle):
    """Whether to keep the vanilla 10, 20, and 30 coin locks on main level Demons on top of needing to unlock the
    levels (if applicable).
    This may be customisable in the future to allow different coin locks on different levels!
    """

    display_name = "Keep Vanilla Locks"

class CoinPlacement(Choice):
    """Where coin items should be placed when using multiworld generation.

    - Vanilla           - Keep it so as to when you collect a coin you also collect a coin item. Coin completions must be enabled!
    - In GD             - Shuffle coins into the item pool, but keep them somewhere in the game
    - Anywhere          - Allow other multiworlds to have the coins
    - Nowhere           - Disable coins "as an Archipelago item", so collecting a coin means collecting a coin (in-game, number go up) as well as sending a check

    This doesn't really mean anything unless you also have vanilla locks enabled.
    """

    display_name = "Coin Placement"
    rich_text_doc = True

    option_vanilla = 0
    option_in_gd = 1
    option_anywhere = 2
    option_nowhere = 3
    default = 3

class UnlockedLevelsNum(NamedRange):
    """The amount of levels unlocked by default. Capped by the amount of levels in the level pool. Set to -1 to have all
    levels unlocked by default.

    If you want specific levels unlocked by default, give them to yourself with the starting inventory and set this to
    zero.
    """

    display_name = "Unlocked Levels Number"

    range_start = -1
    range_end = 100
    default = 5

    special_range_names = {
        "all": -1
    }

class ProgressiveUnlock(Toggle):
    """Unlock levels with a progressive level unlock, as opposed to having unlocks be specific to levels.

    When a progressive unlock is picked up, the next level in the random list of levels will be unlocked.
    """

    display_name = "Progressive Level Unlock"

@dataclass
class GDOptions(PerGameCommonOptions):
    chosen_pools: ChosenPools
    custom_levels: CustomLevels

    main_level_count: MainLevelCount
    online_level_count: OnlineLevelCount

    win_condition: WinCondition
    win_condition_amount: WinConditionAmount

    death_link: DeathLink
    death_link_deaths_required: DeathLinkDeathsRequired

    include_normal_completions: IncludeNormalModeCompletions
    include_practice_completions: IncludePracticeCompletions
    include_coin_completions: IncludeCoinCompletions
    include_all_coin_completions: IncludeAllCoinCompletions

    keep_vanilla_locks: KeepVanillaLocks
    coin_placement: CoinPlacement

    unlocked_levels_num: UnlockedLevelsNum
    progressive_unlock: ProgressiveUnlock

# these would be nice but optionset is not supported, so maybe think of different presets later
# also they're kinda messed up and outdated now lol

# option_presets = {
#     "Base Game All Levels": {
#         # nobody likes the challenge
#         "chosen_pools": [ "Main Levels", "Main Levels (Demons)", "Tower Levels" ],
#         "custom_levels": [],
#         "level_count": 22+4,
#         "win_condition": WinCondition.option_levels_completed,
#         "win_condition_amount": 22+4,
#         "include_practice_checks": True,
#         "keep_vanilla_locks": True,
#         "unlocked_levels_num": UnlockedLevelsNum.special_range_names["all"]
#     },
#     "Base Game 100%": {
#         "chosen_pools": [ "Main Levels", "Main Levels (Demons)", "Tower Levels", "The Challenge" ],
#         "custom_levels": [],
#         "level_count": 22+4+1,
#         "win_condition": WinCondition.option_levels_completed_w_all_coins,
#         "win_condition_amount": 22+4+1,
#         "include_practice_checks": True,
#         "keep_vanilla_locks": True,
#         "unlocked_levels_num": UnlockedLevelsNum.special_range_names["all"]
#     },
# }
