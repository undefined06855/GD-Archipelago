from BaseClasses import Tutorial
from worlds.AutoWorld import WebWorld
# from .options import option_presets

class GDWebWorld(WebWorld):
    game = "Geometry Dash"

    bug_report_page = "https://github.com/undefined06855/GD-Archipelago/issues"

    setup_en = Tutorial(
        "Geode Setup Guide",
        "How to set up Archipelago for Geometry Dash",
        "English",
        "setup_en.md",
        "setup/en",
        [ "undefined0" ]
    )

    tutorials = [ setup_en ]

    # options_presets = options_presets
