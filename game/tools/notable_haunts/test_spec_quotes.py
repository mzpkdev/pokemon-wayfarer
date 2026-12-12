"""The open rates and draw shares the notable haunts spec's worked examples quote, against the host mirror.

Each region has its own registry (REGISTRIES: quotes, claims, set-aside percentages, and the badge mode its examples
read in). Every worked example of a region with haunts in the catalog must be registered; a region with none yet
has an empty registry, filled in with its content PR. Every percentage in a worked example is either a registered quote below or set aside with its reason. A
registered quote's text must appear in its worked example as it is (line breaks aside), and its numbers must be
the mirror's: per badge count, how often the haunt opens over days 2 to 3000, or who holds it on its open days
(badges in story order, in the region's badge mode: Kanto's own order alone; no league event, no partner; the
spec's "Days, badges, and placement"), rounded to whole percents. A catalog or rule change that moves a quoted number fails here, naming the quote to update.

How a quote's numbers read, over its badge counts:
  "A% to B%"     the lowest is A and the highest B
  "up to N%"     the highest is N
  "N% or less"   the highest is at most N
  "under N%"     every value is below N, unrounded
  "N%"           every value is N (with "about" too)
A quote about several trainers ("each") takes all their values together, leaving out the badge counts where one
of them is never drawn there.

The claims about who leads, who joins at which badge count, and who is never there are checked too, as registered
in CLAIMS: each one's text must appear in its worked example, and the mirror must bear it out. Other prose about the
draw is not checked."""

import re
import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL))
import placement as P  # noqa: E402

SPEC = TOOL.parents[2] / ".product/specs/notable-haunts.md"
OPEN = None          # the haunt's open rate, of days
EMPTY = "(empty)"    # open days no one holds
ALL = (0, 24)

# Steven's TR jumps past the reach band at 16, 17, and 24 badges; from 11 he is within reach at the others.
STEVEN_OUT_OF_REACH = [16, 17, 24]
STEVEN_IN_REACH = [b for b in range(11, 25) if b not in STEVEN_OUT_OF_REACH]

# Per worked example (its heading after "Worked example: "): the haunt, then (who, (first, last badge count),
# the quoted text). The badge counts may instead be a list of them.
QUOTES = {
    "Diglett's Cave": ("digletts_cave", [
        (OPEN, ALL, "open on about 18% of days"),
        ("Giovanni", (0, 0), "64% on a new save"),
        ("Giovanni", (1, 4), "38% to 44% from 1 to 4 badges"),
        ("Giovanni", (5, 24), "and 28% to 37% after"),
        ("Brock", (1, 4), "(18% to 26%) through 4 badges"),
        ("Brock", (5, 24), "and 14% to 23% later"),
        ("Drake", (5, 24), "holds it on 11% to 19% of its open days from then on"),
        (("Erika", "Janine", "Brawly", "Bugsy", "Bruno"), ALL, "at 2% to 13% each"),
    ]),
    "Celadon Game Corner": ("celadon_game_corner", [
        ("Lt. Surge", (0, 1), "is Surge's on 97% to 98% of its open days"),
        (OPEN, (0, 7), "It is open on about 17% of days"),
        (OPEN, (8, 24), "(18% from 8 badges)"),
    ]),
    "Cerulean Cape": ("cerulean_cape", [
        (OPEN, ALL, "The Cape is open on about 17% of days"),
        ("Misty", (2, 4), "73% to 80% of its open days from 2 badges through 4"),
        ("Misty", (5, 24), "53% to 74% from 5"),
        ("Lorelei", (5, 24), "and then holds it on 16% to 25% of its open days"),
        ("Will", (6, 24), "joins at 6 badges, with 13% to 22%"),
        ("Brock", (2, 4), "17% to 20% from 2 badges through 4"),
        ("Brock", (5, 24), "5% or less after"),
    ]),
    "Pewter Museum": ("pewter_museum", [
        (OPEN, ALL, "is open on about 19% of days"),
        ("Brock", (1, 24), "1 badge he holds it on 48% to 60% of its open days"),
        ("Giovanni", (0, 0), "holds it on 53% of its open days on a new save"),
        ("Giovanni", (1, 24), "and 20% to 34% after"),
        ("Misty", (0, 0), "holds it on 19% on a new save"),
        ("Misty", (1, 24), "and 4% to 13% after, on her Field"),
        ("Blue", (0, 0), "He holds it on 28% of its open days on a new save"),
        ("Blue", (1, 24), "and 5% to 9% after"),
        ("Will", (6, 24), "within reach from 6 badges, on 5% to 11%"),
    ]),
    "Viridian Forest": ("viridian_forest", [
        (OPEN, ALL, "The forest is open on about 18% of days"),
        ("Bugsy", ALL, "on 20% to 35% of its open days"),
        ("Erika", ALL, "She holds it on 18% to 26%"),
        ("Janine", ALL, "she holds it on 22% to 36%"),
        (("Misty", "Brock", "Blue"), ALL, "take the rest, 4% to 12% each"),
    ]),
    "Route 1": ("route_1", [
        (OPEN, (0, 7), "It is open on about 17% of days"),
        (OPEN, (8, 24), "(18% from 8 badges), one in six"),
        ("Giovanni", (0, 0), "40% on a new save"),
        ("Giovanni", (1, 4), "32% to 35% from 1 to 4 badges"),
        (("Janine", "Brock", "Bugsy", "Brawly", "Misty"), ALL, "share the rest, 2% to 20% each"),
        ("Drake", (5, 24), "once within reach, with 28% to 39%"),
        ("Will", (6, 24), "joins at 6 with 11% to 19%"),
        ("Giovanni", (5, 24), "Giovanni stays at 10% to 18%"),
    ]),
    "Viridian City": ("viridian_city", [
        (OPEN, (0, 7), "about 17% of days"),
        (OPEN, (8, 24), "(18% from 8 badges)"),
        ("Brock", (0, 0), "76% on a new save"),
        ("Brock", (1, 4), "67% to 72% from 1 to 4 badges"),
        ("Brock", (5, 24), "55% to 73% after"),
        ("Misty", (0, 4), "20% to 29% through 4 badges"),
        ("Misty", (5, 24), "5% to 14% after"),
        ("Drake", (5, 24), "once within reach, with 10% to 22%"),
        ("Will", (6, 24), "at 6, with 9% to 20%"),
        (EMPTY, (0, 4), "On 1% to 5% of its open days through 4 badges"),
    ]),
    "Mt. Moon outside": ("mt_moon_outside", [
        (OPEN, ALL, "The summit is open on about 17% of days"),
        ("Giovanni", (0, 0), "44% on a new save"),
        ("Giovanni", (1, 4), "38% to 54% from 1 to 4 badges"),
        ("Giovanni", (5, 24), "30% to 49% after"),
        ("Brock", (0, 0), "41% on a new save"),
        ("Brock", (1, 24), "20% to 39% after"),
        ("Misty", (0, 4), "15% to 23% through 4 badges"),
        ("Misty", (5, 24), "6% to 14% after"),
        ("Will", (6, 24), "sightsee: 27% to 37%"),
    ]),
    "Rock Tunnel": ("rock_tunnel", [
        (OPEN, (0, 7), "The tunnel is open on about 18% of days"),
        (OPEN, (8, 24), "(19% from 8 badges)"),
        ("Brawly", (0, 3), "through 3 badges: 39% to 40%"),
        ("Brawly", (4, 24), "After that he holds it on 21% to 29%"),
        ("Giovanni", (0, 4), "holds it on 32% to 35% through 4 badges"),
        ("Giovanni", (5, 24), "20% to 29% after"),
        ("Bruno", (4, 24), "with 18% to 30%"),
        ("Bugsy", ALL, "takes 9% to 21%"),
        ("Brock", ALL, "**Brock** 3% to 9%"),
        (("Drake", "Lorelei"), (5, 24), "up to 7%"),
    ]),
    "Power Plant": ("power_plant", [
        (OPEN, ALL, "The plant is open on about 18% of days"),
        ("Lt. Surge", (0, 4), "58% to 61% through 4 badges"),
        ("Lt. Surge", (5, 24), "48% to 57% after"),
        (("Blue", "Brock", "Misty"), ALL, "share most of the rest, 10% to 17% each"),
        ("Will", (6, 24), "joins at 6 badges with up to 14%"),
    ]),
    "Lavender Soul House": ("lavender_soul_house", [
        (OPEN, ALL, "It is open on about 17% of days"),
        ("Erika", ALL, "on 50% to 55% and Janine"),
        ("Janine", ALL, "Janine on 45% to 50%"),
        (EMPTY, ALL, "on under 1% both were drawn"),
    ]),
    "Vermilion harbour": ("vermilion_harbour", [
        (OPEN, ALL, "The harbour is open on 18% to 19% of days"),
        ("Misty", (0, 2), "holds it on 69% to 70% before 3 badges"),
        ("Misty", (3, 4), "39% to 41% at 3 and 4"),
        ("Misty", (5, 24), "and 20% to 30% after"),
        ("Brock", (0, 2), "takes 24% to 26% early"),
        ("Brock", (3, 24), "then 2% to 5%"),
        ("Lt. Surge", (3, 4), "holds it on 54% to 56% at 3 and 4 badges"),
        ("Lt. Surge", (5, 24), "and 40% to 48% after"),
        ("Lorelei", (5, 24), "joins at 5 badges (11% to 19%)"),
        ("Will", (6, 24), "at 6 (up to 15%)"),
        (EMPTY, (0, 2), "5% to 6% of open days find it empty"),
    ]),
    "Celadon rooftop": ("celadon_rooftop", [
        (OPEN, ALL, "The roof is open on 19% to 20% of days"),
        ("Erika", (4, 6), "holds it on 77% to 83% at 4 to 6 badges"),
        ("Erika", (7, 24), "and 66% to 80% after"),
        ("Misty", (0, 3), "**Misty** (44% to 57%)"),
        ("Brock", (0, 3), "**Brock** (38% to 52%)"),
        (("Misty", "Brock"), (4, 24), "stay on at 4% to 14% each after"),
        ("Will", (6, 24), "joins at 6 badges (6% to 17%)"),
        (EMPTY, (0, 3), "Before Erika's badge, 4% to 6% of open days find it empty"),
    ]),
    "Saffron Fighting Dojo": ("fighting_dojo", [
        (OPEN, ALL, "The Dojo is open on 18% of days"),
        ("Brawly", (0, 3), "holds it on 64% to 65% before 4 badges"),
        ("Brawly", (4, 24), "then 31% to 43%"),
        ("Bruno", (4, 24), "holds it on 28% to 43%"),
        ("Bugsy", (0, 3), "takes 29% to 31% early"),
        ("Bugsy", (4, 24), "and 12% to 27% after"),
        ("Giovanni", ALL, "comes on 2% to 7%"),
        (("Drake", "Lorelei"), (5, 24), "badges with up to 9% each"),
    ]),
    "Dojo back room": ("dojo_back_room", [
        (OPEN, (8, 24), "and then on 18% of days"),
        ("Sabrina", (8, 10), "holds it on 35% at 8 to 10 badges"),
        ("Sabrina", (11, 24), "and 24% to 35% after"),
        ("Misty", (8, 24), "takes 16% to 25%"),
        ("Will", (8, 24), "**Will** 18% to 25%"),
        ("Blue", (8, 24), "**Blue** 9% to 14%"),
        ("Steven", (11, 24), "joins at 11 badges with up to 24%"),
        (("Brock", "Brawly"), (8, 24), "come on 1% to 4% each"),
    ]),
    "Safari Zone": ("safari_zone", [
        (OPEN, ALL, "The Safari is open on 17% to 18% of days"),
        ("Janine", (5, 24), "then holds it on 54% to 66%"),
        ("Erika", (0, 4), "holds it on 44% to 52% before then"),
        ("Erika", (5, 24), "and 14% to 22% after"),
        ("Giovanni", (0, 4), "takes 12% to 28% early"),
        ("Giovanni", (5, 24), "and 4% to 11% later"),
        ("Misty", (0, 4), "**Misty** 13% to 25% early"),
        ("Brock", (0, 4), "**Brock** 8% to 19%"),
        ("Will", (6, 24), "joins at 6 badges (4% to 10%)"),
    ]),
    "Seafoam Islands": ("seafoam_islands", [
        (OPEN, ALL, "The cave is open on 17% to 19% of days"),
        ("Misty", (4, 4), "31% at 4"),
        ("Misty", (5, 24), "and 17% to 25% after"),
        ("Lorelei", (5, 24), "holds it on 37% to 45%"),
        (("Brawly", "Giovanni", "Bugsy"), (0, 3), "take 16% to 19% each through 3 badges"),
        ("Bruno", (4, 4), "**Bruno** takes 22%"),
        (("Brawly", "Giovanni", "Bugsy", "Bruno"), (5, 24), "all four fall to 3% to 12% once Lorelei comes"),
        (("Drake", "Will"), (5, 24), "with up to 9% each"),
    ]),
    "Cinnabar shore": ("cinnabar_shore", [
        (OPEN, ALL, "The shore is open on 18% to 19% of days"),
        ("Misty", (0, 6), "**Misty** (27% to 45%)"),
        ("Blue", (0, 6), "**Blue** (27% to 38%)"),
        ("Brock", (0, 6), "**Brock** (21% to 34%)"),
        ("Will", (6, 6), "takes 24% at 6 badges"),
        ("Blaine", (7, 24), "holds it on 67% to 83% once beaten"),
        (("Misty", "Blue", "Brock", "Will"), (7, 24), "fall to 3% to 13% each after"),
    ]),
    "Victory Road": ("victory_road", [
        (OPEN, (8, 24), "The cave is open on about 19% of days from 8 badges"),
        (("Brawly", "Bruno", "Giovanni", "Drake"), (8, 24), "at 15% to 25% each"),
        ("Bugsy", (8, 24), "takes 7% to 14% on his Heracross"),
        (("Brock", "Misty", "Lorelei"), (8, 24), "take 1% to 6% each"),
        ("Steven", (11, 24), "up to 6% from 11 badges"),
    ]),
    "Cerulean Cave": ("cerulean_cave", [
        (OPEN, (8, 24), "The cave is open on about 19% of days from 8 badges"),
        ("Sabrina", (8, 24), "**Sabrina** (16% to 23%)"),
        ("Misty", (8, 24), "**Misty** (11% to 17%)"),
        ("Brawly", (8, 24), "**Brawly** (12% to 21%)"),
        ("Will", (8, 24), "**Will** (8% to 19%)"),
        ("Steven", STEVEN_IN_REACH, "12% to 18% from 11 badges"),
        (("Blue", "Giovanni", "Bugsy", "Drake", "Lorelei", "Bruno"), (8, 24), "take 1% to 9% each"),
    ]),
    "Indigo Plateau Pokémon Center": ("indigo_plateau", [
        (OPEN, (8, 24), "open on about 18% of days from 8 badges"),
        ("Will", (8, 24), "on 24% to 40%"),
        ("Misty", (8, 24), "**Misty** on 19% to 34%"),
        ("Blue", (8, 24), "**Blue** on 19% to 29%"),
        ("Brock", (8, 24), "**Brock** on 13% to 24%"),
    ]),
    "League plaza": ("league_plaza", [
        (OPEN, (8, 24), "The plaza is open on about 17% of days from 8 badges"),
        ("Wallace", (18, 20), "Wallace on 51%"),
        ("Lance", (18, 20), "**Lance** on 49% from 18 to 20"),
    ]),
}

# Claims about the draw beyond its numbers, per worked example: (the quoted text, the haunt, the check). The
# checks, over badge counts:
#   ("leads", who, span)           who holds it more often than anyone else at each badge count
#   ("leads among", names, span)   one of them does
#   ("ranks", who, ranks, span)    who's place among its holders (1 + how many hold it more often, rounded)
#   ("joins", who, first)          who is never there before the first badge count and is there from it
#   ("joins", who, first, but)     the same, but for the badge counts listed in but, where they are never there
#   ("absent", who, span)          who is never there
CLAIMS = {
    "Diglett's Cave": [
        ("**Giovanni** holds it most often", "digletts_cave", ("leads", "Giovanni", ALL)),
        ("**Drake**, a Hoenn traveller, joins at 5 badges", "digletts_cave", ("joins", "Drake", 5)),
        ("from 4 badges Bruno", "digletts_cave", ("joins", "Bruno", 4)),
    ],
    "Cerulean Cape": [
        ("She is within reach from 5 badges", "cerulean_cape", ("joins", "Lorelei", 5)),
        ("**Will** scores 4 too and joins at 6 badges", "cerulean_cape", ("joins", "Will", 6)),
    ],
    "Pewter Museum": [
        ("so he isn't placed here", "pewter_museum", ("joins", "Brock", 1)),
        ("Will, within reach from 6 badges", "pewter_museum", ("joins", "Will", 6)),
    ],
    "Viridian Forest": [
        ("more often than anyone from 1 to 12 badges", "viridian_forest", ("leads", "Bugsy", (1, 12))),
        ("after that he and Janine trade the lead", "viridian_forest", ("leads among", ("Bugsy", "Janine"), (13, 24))),
        ("and Will joins at 6 badges", "viridian_forest", ("joins", "Will", 6)),
    ],
    "Route 1": [
        ("**Giovanni** holds it most often", "route_1", ("leads", "Giovanni", (0, 4))),
        ("and Bruno joins at 4 badges", "route_1", ("joins", "Bruno", 4)),
        ("**Drake** takes over at 5 badges", "route_1", ("leads", "Drake", (5, 24))),
        ("**Drake** takes over at 5 badges", "route_1", ("joins", "Drake", 5)),
        ("**Will** joins at 6", "route_1", ("joins", "Will", 6)),
    ],
    "Viridian City": [
        ("**Brock** holds it most often", "viridian_city", ("leads", "Brock", ALL)),
        ("**Drake** joins at 5 badges", "viridian_city", ("joins", "Drake", 5)),
        ("**Will** at 6", "viridian_city", ("joins", "Will", 6)),
    ],
    "Mt. Moon outside": [
        ("holds it most often at most badge counts", "mt_moon_outside",
         ("leads", "Giovanni", [b for b in range(25) if b not in (8, 9, 10, 16, 17, 18, 19, 24)])),
        ("Brock edges ahead at 8 to 10 badges", "mt_moon_outside", ("leads", "Brock", (8, 10))),
        ("draws level at 16 and 17", "mt_moon_outside", ("leads among", ("Giovanni", "Brock"), (16, 17))),
        ("Will leads at 18, 19", "mt_moon_outside", ("leads", "Will", [18, 19, 24])),
        ("**Will** joins at 6 badges", "mt_moon_outside", ("joins", "Will", 6)),
        ("the summit's second or", "mt_moon_outside",
         ("ranks", "Will", (2, 3), [b for b in range(6, 25) if b not in (18, 19, 24)])),
    ],
    "Rock Tunnel": [
        ("holds it most often through 3 badges", "rock_tunnel", ("leads", "Brawly", (0, 3))),
        ("about as often as Giovanni and Bruno", "rock_tunnel",
         ("leads among", ("Brawly", "Giovanni", "Bruno"), (4, 24))),
        ("**Bruno** joins at 4 badges", "rock_tunnel", ("joins", "Bruno", 4)),
        ("from 5 badges **Drake** and **Lorelei**", "rock_tunnel", ("joins", "Drake", 5)),
        ("from 5 badges **Drake** and **Lorelei**", "rock_tunnel", ("joins", "Lorelei", 5)),
    ],
    "Power Plant": [
        ("**Lt. Surge** holds it most often", "power_plant", ("leads", "Lt. Surge", ALL)),
        ("**Will** joins at 6 badges", "power_plant", ("joins", "Will", 6)),
    ],
    "Vermilion harbour": [
        ("is kept off his own harbour until his badge", "vermilion_harbour", ("joins", "Lt. Surge", 3)),
        ("**Lorelei** joins at 5 badges", "vermilion_harbour", ("joins", "Lorelei", 5)),
        ("**Will** at 6", "vermilion_harbour", ("joins", "Will", 6)),
    ],
    "Celadon rooftop": [
        ("is kept off her own town's roof until her badge", "celadon_rooftop", ("joins", "Erika", 4)),
        ("**Will** joins at 6 badges", "celadon_rooftop", ("joins", "Will", 6)),
    ],
    "Saffron Fighting Dojo": [
        ("**Bruno** joins at 4 badges", "fighting_dojo", ("joins", "Bruno", 4)),
        ("**Drake** and **Lorelei** join at 5", "fighting_dojo", ("joins", "Drake", 5)),
        ("**Drake** and **Lorelei** join at 5", "fighting_dojo", ("joins", "Lorelei", 5)),
    ],
    "Dojo back room": [
        ("joins at 11 badges with up to 24%", "dojo_back_room", ("joins", "Steven", 11, STEVEN_OUT_OF_REACH)),
        ("though not at 16, 17, or 24", "dojo_back_room", ("absent", "Steven", STEVEN_OUT_OF_REACH)),
    ],
    "Safari Zone": [
        ("is kept off her own town's Safari until her badge", "safari_zone", ("joins", "Janine", 5)),
        ("**Will** joins at 6 badges", "safari_zone", ("joins", "Will", 6)),
    ],
    "Seafoam Islands": [
        ("**Lorelei** joins at 5 badges", "seafoam_islands", ("joins", "Lorelei", 5)),
        ("join at 5 and 6 badges", "seafoam_islands", ("joins", "Drake", 5)),
        ("join at 5 and 6 badges", "seafoam_islands", ("joins", "Will", 6)),
    ],
    "Cinnabar shore": [
        ("so he is kept out until the player beats him", "cinnabar_shore", ("joins", "Blaine", 7)),
        ("takes 24% at 6 badges, once within reach", "cinnabar_shore", ("joins", "Will", 6)),
    ],
    "Victory Road": [
        ("up to 6% from 11 badges", "victory_road", ("joins", "Steven", 11, STEVEN_OUT_OF_REACH)),
        ("though not at 16, 17, or 24", "victory_road", ("absent", "Steven", STEVEN_OUT_OF_REACH)),
    ],
    "Cerulean Cave": [
        ("12% to 18% from 11 badges", "cerulean_cave", ("joins", "Steven", 11, STEVEN_OUT_OF_REACH)),
        ("though not at 16, 17, or 24", "cerulean_cave", ("absent", "Steven", STEVEN_OUT_OF_REACH)),
    ],
}

# Percentages in a Kanto worked example that aren't the mirror's numbers, with why.
NOT_QUOTES = {
    "Cerulean Cape": [
        # Before Misty's Route 25 date is over, which the quoted shares assume it is.
        "Brock holds 79% to 82% of the Cape's open days",
    ],
    "Viridian Forest": [
        "worth 5% and 4% of land encounters, so 9%",  # wild encounter slots
    ],
    "Power Plant": [
        "20%, and slot 4, 10%",  # wild encounter slots
    ],
    "Safari Zone": [
        "slot 9 (4%), the Brush's slots 7 and 12 (5% and 1%), and the Mountain's slot 10 (4%)",
        "slot 10 (4% each)",  # wild encounter slots
    ],
    "Cinnabar shore": [
        # The shore with relax alone, before sightsee was added: the design's history, not the catalog.
        "it on 96% to 99% of its open days until Blaine's badge, and Blaine on 87% to 93% after",
    ],
    "Cerulean Cave": [
        "slot 9 (4%), B1F slots 6 and 10 (14%), and B2F slot 1 (20%)",  # wild encounter slots
    ],
}


# The Johto worked examples' quotes, claims and set-aside percentages, as Kanto's above; their badges read in
# REGISTRIES["johto"]'s mode.
JOHTO_QUOTES = {
    "Cherrygrove City": ("cherrygrove_city", [
        (OPEN, (0, 15), "about 16% of days"),
        (OPEN, (16, 24), "(21% from 16 badges)"),
        ("Jasmine", (0, 0), "with 34%"),
        ("Whitney", (0, 0), "Whitney on 30%"),
        ("Falkner", (0, 0), "Falkner on 21%"),
        ("Jasmine", (1, 24), "11% to 22%"),
        ("Whitney", (1, 4), "32% to 49%"),
        ("Pryce", (6, 17), "26% to 33%"),
        ("Falkner", ALL, "12% to 26%"),
        ("Will", (6, 24), "6% to 15%"),
        (("Misty", "Brock"), ALL, "5% to 12% each"),
    ]),
    "Trainer School": ("trainer_school", [
        (OPEN, (0, 15), "about 17% of days"),
        (OPEN, (16, 24), "(22% from 16 badges)"),
        ("Falkner", (1, 24), "55% to 70% of its open days"),
        ("Blue", (0, 0), "Blue on 57%"),
        ("Brock", (0, 0), "Brock on 20%"),
        ("Misty", (0, 0), "Misty on 16%"),
        (EMPTY, (0, 2), "1% to 7% of its open days"),
        ("Blue", (1, 24), "12% to 22%"),
        ("Brock", (1, 24), "5% to 8%"),
        ("Misty", (1, 24), "4% to 11%"),
        ("Will", (6, 24), "7% to 11%"),
    ]),
    "Sprout Tower": ("sprout_tower", [
        (OPEN, (0, 15), "about 17% of days"),
        (OPEN, (16, 24), "(22% from 16 badges)"),
        ("Drake", (0, 1), "44% to 49%"),
        ("Will", (0, 1), "23% to 25%"),
        ("Koga", (0, 1), "22% to 24%"),
        ("Bruno", (0, 1), "5% to 7%"),
        (EMPTY, (2, 24), "100% of its open days"),
    ]),
    "Ruins of Alph": ("ruins_of_alph", [
        (OPEN, (0, 15), "about 17% of days"),
        (OPEN, (16, 24), "(22% from 16 badges)"),
        ("Blue", (0, 0), "35% on a new save"),
        ("Blue", (1, 4), "28% to 31%"),
        ("Blue", (5, 24), "15% to 25%"),
        ("Giovanni", (0, 0), "16% on a new save"),
        ("Giovanni", (1, 24), "13% to 24%"),
        ("Misty", (0, 4), "13% to 22%"),
        ("Misty", (5, 24), "16% to 26%"),
        ("Will", (6, 24), "19% to 28%"),
        (("Brock", "Falkner", "Brawly"), ALL, "3% to 17% each"),
    ]),
    "Union Cave": ("union_cave", [
        (OPEN, (0, 15), "about 17% of days"),
        (OPEN, (16, 24), "(22% from 16 badges)"),
        ("Jasmine", (0, 0), "with 41%"),
        ("Giovanni", (0, 0), "Giovanni on 28%"),
        ("Jasmine", (1, 4), "18% to 32%"),
        ("Chuck", (1, 4), "29% to 36%"),
        ("Giovanni", (1, 4), "14% to 18%"),
        ("Giovanni", (5, 24), "11% to 18%"),
        ("Bugsy", (2, 24), "2% to 6%"),
        ("Pryce", (3, 24), "10% to 22%"),
        ("Bruno", (4, 24), "1% to 5%"),
        ("Drake", (5, 24), "6% to 15%"),
        ("Will", (6, 24), "1% to 4%"),
        (("Brock", "Misty", "Brawly"), ALL, "2% to 13% each"),
    ]),
    "Ilex Forest": ("ilex_forest", [
        (OPEN, (0, 15), "about 17% of days"),
        (OPEN, (16, 24), "(22% from 16 badges)"),
        ("Morty", (0, 0), "50% on a new save"),
        ("Morty", (1, 1), "64% at 1"),
        ("Falkner", (0, 1), "19% to 32%"),
        (("Misty", "Brock"), (0, 1), "7% to 11% each"),
        ("Bugsy", (2, 24), "29% to 59%"),
        ("Morty", (2, 24), "10% to 19%"),
        ("Falkner", (2, 24), "11% to 21%"),
        ("Koga", (5, 24), "10% to 15%"),
        ("Will", (6, 24), "8% to 12%"),
        (("Misty", "Brock"), (2, 24), "4% to 11% each"),
    ]),
    "Route 34 Day-Care": ("route34_daycare", [
        (OPEN, ALL, "open on 17% to 21% of days"),
        ("Jasmine", (0, 2), "43% to 47%"),
        ("Jasmine", (3, 24), "on 11% to 23% after"),
        ("Falkner", (0, 2), "takes 34% through"),
        ("Falkner", (3, 24), "12% to 26% after"),
        ("Whitney", (3, 24), "10% to 34%"),
        ("Pryce", (3, 24), "with 11% to 35%"),
        (("Misty", "Brock"), ALL, "take 5% to 12% each"),
        ("Will", (6, 24), "with 7% to 15%"),
        (EMPTY, (0, 2), "On 1% of its open days"),
    ]),
    "Goldenrod Game Corner": ("goldenrod_game_corner", [
        (OPEN, ALL, "open on 17% to 21% of days"),
        ("Falkner", (0, 2), "55% to 57%"),
        ("Falkner", (3, 24), "17% to 31%"),
        ("Whitney", (3, 24), "35% to 58%"),
        ("Misty", ALL, "takes 8% to 16%"),
        ("Brock", ALL, "7% to 19%"),
        ("Will", (6, 24), "with 10% to 20%"),
        (EMPTY, (0, 2), "11% to 12%"),
        (EMPTY, (3, 24), "up to 1%"),
    ]),
    "National Park": ("national_park", [
        (OPEN, ALL, "open on 17% to 20% of days"),
        ("Whitney", ALL, "Whitney on 28% to 45%"),
        ("Falkner", ALL, "Falkner on 26% to 37%"),
        ("Bugsy", ALL, "9% to 19%"),
        ("Giovanni", ALL, "takes 1% to 6%"),
        ("Jasmine", ALL, "2% to 8%"),
        (("Misty", "Brock"), ALL, "1% to 3% each"),
        ("Pryce", (3, 24), "with 3% to 9%"),
        ("Will", (6, 24), "with 1% to 4%"),
    ]),
    "Burned Tower": ("burned_tower", [
        (OPEN, ALL, "open on 16% to 21% of days"),
        ("Blue", (0, 3), "40% to 44%"),
        ("Falkner", (0, 3), "31% to 36%"),
        ("Brock", (0, 3), "Brock** on 14%"),
        ("Misty", (0, 3), "9% to 12%"),
        (EMPTY, ALL, "up to 1%"),
        ("Morty", (4, 24), "60% to 75%"),
        ("Falkner", (4, 24), "7% to 13%"),
        ("Blue", (4, 24), "5% to 8%"),
        ("Misty", (4, 24), "2% to 6%"),
        ("Brock", (4, 24), "2% to 4%"),
        ("Koga", (5, 24), "with 5% to 11%"),
        ("Will", (6, 24), "with 2% to 7%"),
    ]),
    "Moomoo Farm": ("moomoo_farm", [
        (OPEN, ALL, "open on 16% to 21% of days"),
        ("Whitney", (0, 5), "62% to 68%"),
        ("Whitney", (6, 24), "42% to 57%"),
        ("Falkner", ALL, "takes 20% to 31%"),
        ("Giovanni", ALL, "4% to 11%"),
        ("Pryce", (3, 24), "with 6% to 17%"),
        ("Jasmine", (6, 24), "with 4% to 8%"),
        (EMPTY, ALL, "up to 2%"),
    ]),
    "Olivine harbour": ("olivine_harbour", [
        (OPEN, ALL, "open on 16% to 21% of days"),
        ("Falkner", (0, 0), "on 50%"),
        ("Falkner", (1, 24), "6% to 16%"),
        ("Misty", (0, 0), "takes 21%"),
        ("Misty", (1, 24), "16% to 32%"),
        ("Brock", (0, 0), "17% on"),
        ("Brock", (1, 24), "3% to 10%"),
        ("Chuck", (1, 3), "61% to 63%"),
        ("Chuck", (4, 24), "25% to 50%"),
        ("Jasmine", (6, 24), "with 13% to 18%"),
        ("Will", (6, 24), "with 13% to 17%"),
        (EMPTY, (0, 0), "12% of open days"),
        (EMPTY, (1, 24), "up to 1%"),
    ]),
    "Olivine Café": ("olivine_cafe", [
        (OPEN, ALL, "The Café is open on 17% to 21% of days"),
        ("Whitney", (0, 0), "holds it on 35%"),
        ("Falkner", (0, 0), "**Falkner** 34%"),
        ("Chuck", (1, 5), "holds it on 34% to 47% at 1 to 5 badges"),
        ("Chuck", (6, 24), "and 17% to 23% after"),
        ("Misty", (6, 24), "takes 15% to 20% from 6 badges"),
        ("Whitney", (6, 24), "fall to 3% to 10%"),
        ("Falkner", (6, 24), "and 4% to 11%"),
        ("Jasmine", (6, 24), "25% to 30%"),
        ("Will", (6, 24), "joins at 6 badges (10% to 13%)"),
        ("Pryce", (3, 24), "(3% to 12%)"),
    ]),
    "Cianwood shore": ("cianwood_shore", [
        (OPEN, ALL, "The shore is open on 16% to 20% of days"),
        ("Brawly", (0, 3), "54% to 58% at 0 to 3 badges"),
        ("Bugsy", (0, 3), "on 33% to 35%"),
        ("Giovanni", (0, 3), "on 8%"),
        (EMPTY, (0, 3), "1% to 3%"),
        ("Bruno", (4, 24), "with 14% to 41%"),
        ("Chuck", (5, 24), "36% to 50%"),
        ("Drake", (5, 24), "(1% to 6%)"),
        ("Brawly", (5, 24), "keeps 15% to 23%"),
        ("Bugsy", (5, 24), "8% to 13%"),
    ]),
    "Johto Safari Zone": ("johto_safari_zone", [
        (OPEN, ALL, "The zone is open on 16% to 20% of days"),
        ("Falkner", (0, 2), "28% to 32% at 0 to 2 badges"),
        ("Falkner", (3, 24), "24% to 33%"),
        ("Whitney", (0, 5), "12% to 29% through 5 badges"),
        ("Whitney", (6, 24), "11% to 16% after"),
        ("Jasmine", (0, 5), "15% to 23%"),
        ("Jasmine", (6, 24), "10% to 13%"),
        ("Pryce", (3, 24), "(11% to 20%)"),
        (("Brock", "Giovanni"), ALL, "7% to 16% each"),
        ("Misty", ALL, "on 1% to 4%"),
    ]),
    "Mt. Mortar": ("mt_mortar", [
        (OPEN, ALL, "It is open on 17% to 22% of days"),
        ("Brawly", (0, 0), "(40%)"),
        ("Bugsy", (0, 0), "(27%)"),
        ("Giovanni", (0, 0), "(26%)"),
        ("Chuck", (1, 3), "on 33%"),
        ("Brawly", (1, 3), "keeps 28%"),
        ("Giovanni", (1, 3), "21% to 23%"),
        ("Bugsy", (1, 3), "12% to 14%"),
        ("Bruno", (4, 24), "with 17% to 24%"),
        ("Chuck", (4, 24), "(20% to 28%)"),
        ("Brawly", (4, 24), "16% to 25%"),
        ("Giovanni", (4, 24), "13% to 19%"),
        ("Bugsy", (4, 24), "8% to 14%"),
        ("Drake", (5, 24), "(2% to 5%)"),
        ("Brock", ALL, "3% to 6%"),
    ]),
    "Lake of Rage": ("lake_of_rage", [
        (OPEN, ALL, "The lake is open on 17% to 21% of days"),
        ("Whitney", (0, 0), "holds it on 29%"),
        ("Jasmine", (0, 0), "**Jasmine** 25%"),
        ("Falkner", (0, 0), "**Falkner** 20%"),
        ("Chuck", (1, 4), "on 31% to 49%"),
        ("Misty", (0, 4), "takes 9% to 21%"),
        ("Misty", (5, 24), "13% to 24% after"),
        ("Drake", (5, 24), "with 16% to 27%"),
        ("Chuck", (5, 24), "keeps 16% to 30%"),
        ("Will", (6, 24), "(9% to 13%)"),
        ("Pryce", (3, 24), "(5% to 13%)"),
    ]),
    "Tohjo Falls": ("tohjo_falls", [
        (OPEN, ALL, "The cavern is open on 16% to 21% of days"),
        ("Bugsy", (0, 0), "holds it on 23%"),
        (("Brock", "Brawly"), (0, 0), "on 20% each"),
        (("Falkner", "Misty"), (0, 0), "on 18% each"),
        ("Chuck", (1, 4), "44% to 49% through 4 badges"),
        ("Chuck", (5, 24), "30% to 36% after"),
        ("Misty", (5, 24), "12% to 18%"),
        ("Brock", (4, 24), "9% to 14%"),
        ("Bruno", (4, 24), "with 5% to 9%"),
        ("Drake", (5, 24), "with up to 9%"),
        ("Will", (6, 24), "with 8% to 14%"),
    ]),
    "Mt. Silver": ("mt_silver", [
        (OPEN, (16, 24), "open on 20% of days"),
        ("Clair", (16, 24), "24% to 27%"),
        ("Drake", (16, 24), "13% to 17%"),
        ("Karen", (16, 24), "12% to 16%"),
        ("Pryce", (16, 24), "7% to 13%"),
        ("Blue", (16, 24), "10% to 12%"),
        ("Glacia", (16, 24), "6% to 11%"),
        (("Giovanni", "Chuck", "Bruno"), (16, 24), "1% to 6% each"),
        (("Brawly", "Bugsy"), (16, 24), "1% to 4%"),
        ("Misty", (16, 24), "0% to 2%"),
    ]),
}

JOHTO_CLAIMS = {
    "Cherrygrove City": [
        ("**Whitney** holds it most often", "cherrygrove_city", ("leads", "Whitney", (1, 4))),
        ("**Jasmine** leads on a new save", "cherrygrove_city", ("leads", "Jasmine", (0, 0))),
        ("**Pryce** joins at 3 badges", "cherrygrove_city", ("joins", "Pryce", 3)),
        ("leads from 5 to 17 badges", "cherrygrove_city", ("leads", "Pryce", (5, 17))),
        ("Falkner and Whitney trade the lead", "cherrygrove_city", ("leads among", ("Falkner", "Whitney"), (18, 24))),
        ("**Will** joins at 6 badges", "cherrygrove_city", ("joins", "Will", 6)),
    ],
    "Trainer School": [
        ("**Falkner** holds it most often from 1 badge", "trainer_school", ("leads", "Falkner", (1, 24))),
        ("**Will** joins at 6 badges", "trainer_school", ("joins", "Will", 6)),
    ],
    "Sprout Tower": [
        ("**Drake** holds it most often", "sprout_tower", ("leads", "Drake", (0, 1))),
    ],
    "Ruins of Alph": [
        ("**Blue** holds it most often from 0 to 4 badges", "ruins_of_alph", ("leads", "Blue", (0, 4))),
        ("**Will** joins at 6 badges", "ruins_of_alph", ("joins", "Will", 6)),
    ],
    "Union Cave": [
        ("**Jasmine** holds it most often on a new save", "union_cave", ("leads", "Jasmine", (0, 0))),
        ("holds it most often from then on", "union_cave",
         ("leads", "Chuck", [b for b in range(1, 25) if b not in (20, 22, 23)])),
        ("**Pryce** edges ahead at 20, 22, and 23", "union_cave", ("leads", "Pryce", [20, 22, 23])),
        ("**Bugsy** joins at 2 badges", "union_cave", ("joins", "Bugsy", 2)),
        ("**Pryce** joins at 3", "union_cave", ("joins", "Pryce", 3)),
    ],
    "Ilex Forest": [
        ("**Morty** holds it most often through 1 badge", "ilex_forest", ("leads", "Morty", (0, 1))),
        ("holds it most often from then on", "ilex_forest", ("leads", "Bugsy", (2, 24))),
        ("**Bugsy** joins at 2 badges", "ilex_forest", ("joins", "Bugsy", 2)),
        ("**Koga** joins at 5 badges", "ilex_forest", ("joins", "Koga", 5)),
        ("Bugsy is never placed in Ilex Forest until his badge", "ilex_forest", ("absent", "Bugsy", (0, 1))),
    ],
    "Route 34 Day-Care": [
        ("**Whitney** joins at 3 badges", "route34_daycare", ("joins", "Whitney", 3)),
        ("**Pryce** joins at 3 badges", "route34_daycare", ("joins", "Pryce", 3)),
        ("**Will** joins at 6 badges", "route34_daycare", ("joins", "Will", 6)),
    ],
    "Goldenrod Game Corner": [
        ("**Whitney** joins at 3 badges", "goldenrod_game_corner", ("joins", "Whitney", 3)),
        ("**Will** joins at 6 badges", "goldenrod_game_corner", ("joins", "Will", 6)),
    ],
    "National Park": [
        ("**Pryce** joins at 3 badges", "national_park", ("joins", "Pryce", 3)),
    ],
    "Burned Tower": [
        ("**Morty** joins at 4 badges", "burned_tower", ("joins", "Morty", 4)),
        ("**Koga** joins at 5 badges", "burned_tower", ("joins", "Koga", 5)),
    ],
    "Moomoo Farm": [
        ("**Pryce** joins at 3 badges", "moomoo_farm", ("joins", "Pryce", 3)),
        ("**Jasmine** joins at 6 badges", "moomoo_farm", ("joins", "Jasmine", 6)),
    ],
    "Olivine harbour": [
        ("**Chuck** joins at 1 badge", "olivine_harbour", ("joins", "Chuck", 1)),
        ("**Jasmine** joins at 6 badges", "olivine_harbour", ("joins", "Jasmine", 6)),
    ],
    "Olivine Café": [
        ("**Chuck** joins at 1 badge", "olivine_cafe", ("joins", "Chuck", 1)),
        ("holds it most often once her badge is won", "olivine_cafe", ("leads", "Jasmine", (6, 24))),
        ("**Will** joins at 6 badges", "olivine_cafe", ("joins", "Will", 6)),
        ("**Pryce** at 3 badges", "olivine_cafe", ("joins", "Pryce", 3)),
    ],
    "Cianwood shore": [
        ("**Bruno** joins at 4 badges", "cianwood_shore", ("joins", "Bruno", 4)),
        ("**Chuck** joins at 5 badges", "cianwood_shore", ("joins", "Chuck", 5)),
        ("holds it most often from then on", "cianwood_shore", ("leads", "Chuck", (5, 24))),
        ("**Drake** joins at 5 badges", "cianwood_shore", ("joins", "Drake", 5)),
    ],
    "Johto Safari Zone": [
        ("most often from 3 badges on", "johto_safari_zone", ("leads", "Falkner", (3, 24))),
        ("**Pryce** joins at 3 badges", "johto_safari_zone", ("joins", "Pryce", 3)),
        ("**Drake** joins at 5 badges", "johto_safari_zone", ("joins", "Drake", 5)),
    ],
    "Mt. Mortar": [
        ("**Chuck** joins at 1 badge", "mt_mortar", ("joins", "Chuck", 1)),
        ("holds it most often through 3 badges", "mt_mortar", ("leads", "Chuck", (1, 3))),
        ("**Bruno** joins at 4 badges", "mt_mortar", ("joins", "Bruno", 4)),
        ("**Drake** joins at 5 badges", "mt_mortar", ("joins", "Drake", 5)),
    ],
    "Lake of Rage": [
        ("**Chuck** joins at 1 badge", "lake_of_rage", ("joins", "Chuck", 1)),
        ("holds it most often through 4 badges", "lake_of_rage", ("leads", "Chuck", (1, 4))),
        ("**Drake** joins at 5 badges", "lake_of_rage", ("joins", "Drake", 5)),
        ("**Will** joins at 6 badges", "lake_of_rage", ("joins", "Will", 6)),
        ("**Pryce** at 3 badges", "lake_of_rage", ("joins", "Pryce", 3)),
    ],
    "Tohjo Falls": [
        ("**Chuck** joins at 1 badge", "tohjo_falls", ("joins", "Chuck", 1)),
        ("holds it most often from then on", "tohjo_falls", ("leads", "Chuck", (1, 24))),
        ("**Bruno** joins at 4 badges", "tohjo_falls", ("joins", "Bruno", 4)),
        ("**Drake** at 5 badges", "tohjo_falls", ("joins", "Drake", 5)),
        ("**Will** at 6 badges", "tohjo_falls", ("joins", "Will", 6)),
        ("Giovanni's story room is in this cavern, so he is never placed here", "tohjo_falls",
         ("absent", "Giovanni", ALL)),
    ],
    "Mt. Silver": [
        ("**Clair** holds it most often", "mt_silver", ("leads", "Clair", (16, 24))),
    ],
}

# Percentages in a Johto worked example that aren't the mirror's numbers, with why: wild encounter slots.
JOHTO_NOT_QUOTES = {
    "Ruins of Alph": [
        "slot 2 at 20% and slot 9 at 4% of land encounters",
        "slot 8 at 5%",
    ],
    "Ilex Forest": [
        "slot 9 at 4% and slot 12 at 1%, so 5% of land encounters",
        "slot 9 again at 4%",
    ],
    "Johto Safari Zone": [
        "slot 5 (10%)",
        "slot 7 (5%)",
        "slot 3 (5%)",
    ],
    "Mt. Mortar": [
        "day and night (4%)",
    ],
}


# The Hoenn worked examples' quotes, claims and set-aside percentages, as Kanto's above; their badges read in
# REGISTRIES["hoenn"]'s mode.
HOENN_QUOTES = {
    "Oldale Town": ("oldale_town", [
        (OPEN, (0, 7), "about 19% of days"),
        (OPEN, (8, 24), "(17% from 8 badges)"),
        ("Norman", (0, 0), "41% on a new save"),
        ("Norman", (1, 4), "26% to 34% from 1 to 4 badges"),
        ("Bugsy", (0, 4), "15% to 23% through 4 badges"),
        ("Bugsy", (5, 24), "9% to 14% after"),
        ("Brawly", (0, 3), "18% to 20% through 3 badges"),
        ("Brawly", (4, 24), "9% to 17%"),
        ("Giovanni", (0, 3), "13% to 15% through 3 badges"),
        ("Giovanni", (4, 24), "6% to 14%"),
        ("Bruno", (4, 24), "8% to 19%"),
        ("Sidney", (5, 24), "13% to 19%"),
        ("Drake", (5, 24), "9% to 13%"),
        ("Will", (6, 24), "3% to 8%"),
        (("Misty", "Brock"), (0, 3), "2% to 9% each through 3 badges"),
        (EMPTY, (0, 3), "1% to 2% of its open days through 3 badges"),
    ]),
    "Petalburg Woods": ("petalburg_woods", [
        (OPEN, (0, 7), "about 18% of days"),
        (OPEN, (8, 24), "(16% from 8 badges)"),
        ("Bugsy", ALL, "39% to 50% of its open days"),
        ("Roxanne", (1, 3), "41% to 42% through 3 badges"),
        ("Roxanne", (4, 24), "25% to 35% after"),
        (("Misty", "Brock"), ALL, "3% to 11% each over the whole journey"),
        ("Will", (6, 24), "4% to 11%"),
        (EMPTY, (0, 0), "40% of its open days"),
        (EMPTY, (1, 3), "7% to 8% at 1 to 3 badges"),
        (EMPTY, (4, 24), "4% or less after"),
    ]),
    "Pokémon School": ("rustboro_school", [
        (OPEN, (0, 7), "about 18% of days"),
        (OPEN, (8, 24), "(16% from 8 badges)"),
        ("Roxanne", (1, 1), "58% of its open days there"),
        ("Roxanne", (2, 7), "43% to 48% from 2 to 7 badges"),
        ("Blue", (0, 0), "Blue on 53%"),
        ("Brock", (0, 0), "Brock on 9%"),
        ("Misty", (0, 0), "Misty on 4%"),
        (EMPTY, (0, 0), "34% of its open days"),
        ("Wattson", (1, 9), "17% to 28% through 9 badges"),
        ("Wattson", (10, 24), "34% to 37% from 10 badges"),
        ("Blue", (1, 24), "12% to 22%"),
        (("Brock", "Misty"), (1, 24), "2% to 7% each"),
        ("Will", (6, 24), "5% to 10%"),
    ]),
    "Granite Cave": ("granite_cave", [
        (OPEN, (0, 7), "about 19% of days"),
        (OPEN, (8, 24), "(17% from 8 badges)"),
        ("Roxanne", (0, 0), "leads with 33%"),
        ("Bugsy", (0, 0), "has 31%"),
        ("Giovanni", (0, 0), "Giovanni 13%"),
        ("Winona", (0, 0), "Winona 11%"),
        ("Norman", (0, 0), "Norman 10%"),
        ("Brock", (0, 0), "Brock 3%"),
        ("Wattson", (1, 24), "1% to 17%"),
        ("Bugsy", (1, 1), "25% at 1 badge"),
        ("Bugsy", (2, 4), "15% to 17% through 4 badges"),
        ("Bugsy", (5, 24), "13% to 19% after"),
        ("Roxanne", (1, 3), "18% to 21% at 1 to 3 badges"),
        ("Roxanne", (4, 24), "8% to 16%"),
        ("Brawly", (2, 24), "15% to 20% of its open days"),
        ("Bruno", (4, 24), "15% to 19%"),
        ("Sidney", (5, 24), "2% to 6%"),
        ("Drake", (5, 24), "1% to 4%"),
        ("Giovanni", (1, 24), "10% to 14% from 1 badge on"),
        ("Winona", (2, 24), "3% to 10% from 2"),
        ("Norman", ALL, "4% to 10% over the journey"),
        ("Brock", ALL, "3% to 7%"),
    ]),
    "Seashore House": ("seashore_house", [
        (OPEN, (0, 7), "about 20% of days"),
        (OPEN, (8, 24), "(18% from 8 badges)"),
        (("Roxanne", "Norman"), (0, 0), "each on 30% on a new save"),
        ("Norman", (1, 4), "24% to 30% from 1 to 4 badges"),
        ("Brawly", (0, 3), "16% to 17% through 3 badges"),
        ("Bugsy", (0, 3), "14% to 17%"),
        ("Giovanni", (0, 3), "9% to 12%"),
        ("Bruno", (4, 24), "9% to 18%"),
        ("Sidney", (5, 24), "14% to 19%"),
        ("Drake", (5, 24), "8% to 12%"),
    ]),
    "Slateport market": ("slateport_market", [
        (OPEN, (0, 7), "about 20% of days"),
        (OPEN, (8, 24), "(18% from 8 badges)"),
        (("Flannery", "Winona"), (0, 0), "each hold it on 46%"),
        ("Flannery", (1, 4), "60% to 67% through 4 badges"),
        ("Winona", (1, 4), "27% to 29%"),
        ("Flannery", (6, 24), "31% to 56%"),
        ("Winona", (6, 24), "22% to 35%"),
        ("Will", (6, 24), "10% to 13%"),
        (("Misty", "Brock"), ALL, "3% to 12% each"),
    ]),
    "Mauville Game Corner": ("mauville_game_corner", [
        (OPEN, (0, 7), "about 17% of days"),
        (OPEN, (8, 24), "(15% from 8 badges)"),
        ("Flannery", (0, 2), "on 52% to 53%"),
        ("Winona", (0, 2), "on 46% to 48%"),
        ("Wattson", (3, 24), "on 48% to 55%"),
        ("Flannery", (3, 24), "24% to 29%"),
        ("Winona", (3, 24), "21% to 24%"),
    ]),
    "Route 117 Day-Care": ("route117_daycare", [
        (OPEN, (0, 7), "about 19% of days"),
        (OPEN, (8, 24), "(17% from 8 badges)"),
        ("Roxanne", (0, 2), "53% to 60%"),
        ("Roxanne", (3, 9), "26% to 34%"),
        ("Blue", (0, 2), "27% to 35%"),
        ("Blue", (3, 9), "22% to 27%"),
        ("Blue", (10, 24), "14% to 19%"),
        ("Wattson", (3, 9), "24% to 33%"),
        ("Wattson", (10, 24), "43% to 51%"),
        ("Roxanne", (10, 24), "16% to 20%"),
        ("Will", (6, 24), "6% to 10%"),
        (("Brock", "Misty"), (3, 24), "4% to 9% each"),
        (EMPTY, (0, 2), "4% to 5% of its open days"),
    ]),
    "Trainer Hill": ("trainer_hill", [
        (OPEN, (0, 7), "about 18% of days"),
        (OPEN, (8, 24), "(16% from 8 badges)"),
        ("Bruno", (0, 0), "holds it on 36%"),
        ("Sidney", (0, 0), "on 35%"),
        ("Drake", (0, 0), "on 29%"),
        ("Bruno", (1, 1), "holds it on 57%"),
        ("Drake", (1, 1), "on 43%"),
        (EMPTY, (2, 24), "100% of its open days"),
    ]),
    "Fiery Path": ("fiery_path", [
        (OPEN, (0, 7), "about 19% of days"),
        (OPEN, (8, 24), "(17% from 8 badges)"),
        ("Norman", (0, 3), "on 26% to 34%"),
        ("Giovanni", (0, 3), "on 20% to 23%"),
        ("Blue", (0, 3), "on 15% to 23%"),
        ("Bugsy", (0, 3), "8% to 16%"),
        ("Brawly", (0, 3), "6% to 13%"),
        ("Brock", (0, 3), "6% to 10%"),
        ("Flannery", (4, 24), "with 19% to 27%"),
        ("Bruno", (4, 24), "with 2% to 9%"),
        ("Giovanni", (4, 24), "13% to 25%"),
        ("Norman", (4, 24), "6% to 15%"),
        ("Blue", (4, 24), "5% to 11%"),
        ("Drake", (5, 24), "with 10% to 16%"),
        ("Sidney", (5, 24), "with 4% to 10%"),
    ]),
    "Lavaridge hot springs": ("lavaridge_hot_springs", [
        (OPEN, (0, 7), "about 19% of days"),
        (OPEN, (8, 24), "(17% from 8 badges)"),
        ("Roxanne", (0, 3), "on 28% to 45%"),
        ("Giovanni", (0, 3), "on 19% to 27%"),
        ("Blue", (0, 3), "on 15% to 23%"),
        ("Brock", (0, 3), "on 8% to 16%"),
        ("Flannery", (4, 4), "55% at 4 badges"),
        ("Flannery", (5, 24), "29% to 44%"),
        ("Giovanni", (4, 24), "13% to 22%"),
        ("Brock", (4, 24), "11% to 19%"),
        ("Roxanne", (4, 24), "6% to 11%"),
        ("Drake", (5, 24), "with 7% to 14%"),
        ("Will", (6, 24), "2% to 4%"),
        ("Misty", ALL, "1% to 4%"),
        (EMPTY, (0, 3), "1% to 2%"),
    ]),
    "Fortree City": ("fortree_city", [
        (OPEN, (0, 7), "about 19% of days"),
        (OPEN, (8, 24), "(17% from 8 badges)"),
        ("Bugsy", (1, 4), "39% to 47%"),
        ("Roxanne", (0, 4), "30% to 42%"),
        ("Brock", (0, 4), "8% to 15%"),
        ("Misty", (0, 4), "4% to 8%"),
        (EMPTY, (0, 4), "2% to 7%"),
        ("Drake", (5, 5), "on 31%"),
        ("Bugsy", (5, 5), "on 29%"),
        ("Roxanne", (5, 5), "on 17%"),
        ("Winona", (6, 24), "45% to 52%"),
        ("Drake", (6, 24), "12% to 20%"),
        ("Bugsy", (6, 24), "10% to 16%"),
        ("Will", (6, 24), "5% to 12%"),
        ("Brock", (6, 24), "5% to 8%"),
        ("Misty", (6, 24), "3% to 6%"),
        ("Roxanne", (6, 24), "2% to 6%"),
    ]),
    "Mt. Pyre": ("mt_pyre", [
        (OPEN, ALL, "open on 17% to 19% of days"),
        ("Juan", (0, 3), "on 33% to 49%"),
        ("Brawly", (0, 3), "on 24% to 31%"),
        ("Blue", (0, 3), "on 18% to 24%"),
        ("Misty", (0, 3), "on 5% to 8%"),
        ("Brock", (0, 3), "on 3% to 6%"),
        (EMPTY, ALL, "up to 1%"),
        ("Phoebe", (4, 24), "on 50% to 75%"),
        ("Misty", (4, 24), "takes 7% to 13%"),
        ("Juan", (4, 24), "**Juan** 4% to 7%"),
        ("Brawly", (4, 24), "**Brawly** 2% to 9%"),
        ("Blue", (4, 24), "**Blue** 2% to 5%"),
        ("Brock", (4, 24), "**Brock** 1% to 4%"),
        ("Will", (6, 24), "with 9% to 16%"),
    ]),
    "Hoenn Safari Zone": ("hoenn_safari_zone", [
        (OPEN, ALL, "open on 17% to 19% of days"),
        ("Norman", (0, 4), "Norman on 37% to 47%"),
        ("Winona", (0, 4), "Winona on 41% to 43%"),
        ("Norman", (5, 24), "**Norman** takes 21% to 30%"),
        ("Winona", (5, 24), "**Winona** 19% to 30%"),
        ("Drake", (5, 24), "with 13% to 28%"),
        ("Will", (6, 24), "with 11% to 20%"),
        ("Brock", ALL, "**Brock** takes 2% to 11%"),
        ("Misty", ALL, "**Misty** 3% to 8%"),
        ("Giovanni", ALL, "**Giovanni** 2% to 10%"),
    ]),
    "Lilycove harbour": ("lilycove_harbour", [
        (OPEN, ALL, "open on 16% to 19% of days"),
        ("Juan", (0, 4), "Juan holds it on 36% to 41%"),
        ("Winona", (0, 4), "Winona on 37% to 41%"),
        ("Juan", (5, 24), "Juan on 18% to 30%"),
        ("Winona", (5, 24), "Winona on 16% to 28%"),
        ("Roxanne", (0, 4), "**Roxanne** takes 10% to 17%"),
        ("Roxanne", (5, 24), "3% to 7% after"),
        ("Misty", (0, 4), "**Misty** 4% to 7%"),
        ("Misty", (5, 24), "8% to 15%"),
        ("Brock", (0, 4), "**Brock** 3% to 6%"),
        ("Brock", (5, 24), "5% to 8%"),
        ("Drake", (5, 24), "with 15% to 22%"),
        ("Sidney", (5, 24), "with 4% to 12%"),
        ("Will", (6, 24), "with 9% to 17%"),
    ]),
    "Shoal Cave": ("shoal_cave", [
        (OPEN, ALL, "open on 17% to 19% of days"),
        ("Juan", (0, 3), "on 59% to 62% through 3 badges"),
        ("Juan", (4, 4), "and on 46% at 4"),
        ("Norman", (0, 3), "**Norman** takes 17% to 24%"),
        ("Bugsy", (0, 3), "**Bugsy** 7% to 9%"),
        ("Brawly", (0, 3), "**Brawly** 6% to 7%"),
        ("Misty", (0, 3), "**Misty** 1% to 5%"),
        ("Giovanni", (0, 3), "**Giovanni** 1% to 4%"),
        ("Juan", (5, 24), "Juan on 24% to 38%"),
        ("Sidney", (5, 24), "Sidney on 21% to 30%"),
        ("Bruno", (4, 24), "with 3% to 11%"),
        ("Drake", (5, 24), "with 1% to 8%"),
        ("Will", (6, 24), "with 1% to 6%"),
        ("Norman", (4, 24), "**Norman** holds 9% to 15%"),
        ("Brawly", (4, 24), "**Brawly** 2% to 12%"),
        ("Misty", (4, 24), "**Misty** 3% to 9%"),
        ("Bugsy", (4, 24), "**Bugsy** 2% to 8%"),
        ("Giovanni", (4, 24), "**Giovanni** 1% to 7%"),
    ]),
    "Hoenn Victory Road": ("hoenn_victory_road", [
        (OPEN, (8, 24), "open on 18% of days"),
        (("Bugsy", "Drake", "Juan", "Bruno", "Winona", "Brawly", "Roxanne", "Norman", "Brock", "Sidney", "Wattson",
            "Giovanni", "Misty", "Steven"), (8, 24), "17% or less"),
        (("Bugsy", "Drake", "Juan", "Bruno", "Winona"), (8, 24), "each take 8% to 15%"),
        (("Brawly", "Roxanne"), (8, 24), "9% to 17%"),
        (("Norman", "Brock"), (8, 24), "3% to 5%"),
        (("Sidney", "Wattson"), (8, 24), "1% to 5%"),
        (("Giovanni", "Misty"), (8, 24), "0% to 3%"),
        ("Steven", [11, 12, 13, 14, 15, 18, 19, 20, 21, 22, 23], "5% to 9%"),
    ]),
    "Battle Frontier": ("battle_frontier", [
        (OPEN, (8, 24), "open on 15% of days"),
        ("Norman", (8, 24), "Norman holds it on 14% to 20%"),
        ("Sidney", (8, 24), "Sidney on 7% to 18%"),
        ("Blue", (8, 24), "**Blue** holds it on 10% to 15%"),
        (("Bugsy", "Drake", "Wattson", "Bruno", "Brawly"), (8, 24), "take 4% to 14%"),
        (("Giovanni", "Brock", "Misty", "Will"), (8, 24), "1% to 9%"),
    ]),
}

HOENN_CLAIMS = {
    "Oldale Town": [
        ("**Norman** holds it most often through 4 badges", "oldale_town", ("leads", "Norman", (0, 4))),
        ("From 5 badges Norman and Sidney trade the lead", "oldale_town", ("leads among", ("Norman", "Sidney"), (5,
            24))),
        ("**Bruno** joins at 4 badges", "oldale_town", ("joins", "Bruno", 4)),
        ("**Sidney** and **Drake** join at 5 badges", "oldale_town", ("joins", "Sidney", 5)),
        ("**Sidney** and **Drake** join at 5 badges", "oldale_town", ("joins", "Drake", 5)),
        ("**Will** at 6", "oldale_town", ("joins", "Will", 6)),
    ],
    "Petalburg Woods": [
        ("**Bugsy** holds it most often", "petalburg_woods", ("leads", "Bugsy", ALL)),
        ("**Roxanne** joins at 1 badge", "petalburg_woods", ("joins", "Roxanne", 1)),
        ("**Will** joins at 6 badges", "petalburg_woods", ("joins", "Will", 6)),
        ("Roxanne is kept out until her badge", "petalburg_woods", ("absent", "Roxanne", (0, 0))),
        ("**Norman** is never placed here", "petalburg_woods", ("absent", "Norman", ALL)),
    ],
    "Pokémon School": [
        ("**Roxanne** joins at 1 badge", "rustboro_school", ("joins", "Roxanne", 1)),
        ("**Wattson** joins at 1 badge", "rustboro_school", ("joins", "Wattson", 1)),
        ("**Roxanne and Wattson** trade the lead", "rustboro_school", ("leads among", ("Roxanne", "Wattson"), (10,
            24))),
        ("**Will** joins at 6 badges", "rustboro_school", ("joins", "Will", 6)),
        ("she is kept out until her badge", "rustboro_school", ("absent", "Roxanne", (0, 0))),
    ],
    "Granite Cave": [
        ("On a new save **Roxanne** leads", "granite_cave", ("leads", "Roxanne", (0, 0))),
        ("**Wattson** joins at 1 badge", "granite_cave", ("joins", "Wattson", 1)),
        ("**Brawly** joins at 2 badges", "granite_cave", ("joins", "Brawly", 2)),
        ("**Bruno** joins at 4 badges", "granite_cave", ("joins", "Bruno", 4)),
        ("leads at 5 to 7 badges", "granite_cave", ("leads", "Bruno", (5, 7))),
        ("**Sidney** and **Drake** join at 5", "granite_cave", ("joins", "Sidney", 5)),
        ("**Sidney** and **Drake** join at 5", "granite_cave", ("joins", "Drake", 5)),
        ("he is never placed here until the player has beaten him", "granite_cave", ("absent", "Brawly", (0, 1))),
    ],
    "Seashore House": [
        ("**Roxanne and Norman** trade the lead through 3 badges", "seashore_house", ("leads among", ("Roxanne",
            "Norman"), (0, 3))),
        ("**Norman, Roxanne, and Sidney** trade the lead", "seashore_house", ("leads among", ("Norman", "Roxanne",
            "Sidney"), (4, 24))),
        ("**Bruno** joins at 4 badges", "seashore_house", ("joins", "Bruno", 4)),
        ("**Sidney** and **Drake** join at 5", "seashore_house", ("joins", "Sidney", 5)),
        ("**Sidney** and **Drake** join at 5", "seashore_house", ("joins", "Drake", 5)),
    ],
    "Slateport market": [
        ("**Flannery** holds it most often from 1 to 5 badges", "slateport_market", ("leads", "Flannery", (1, 5))),
        ("**Flannery and Winona** trade the lead", "slateport_market", ("leads among", ("Flannery", "Winona"), (6,
            24))),
        ("**Will** joins at 6 badges", "slateport_market", ("joins", "Will", 6)),
    ],
    "Mauville Game Corner": [
        ("**Flannery** holds it most often through 2 badges", "mauville_game_corner", ("leads", "Flannery", (0, 2))),
        ("**Wattson** joins at 3 badges", "mauville_game_corner", ("joins", "Wattson", 3)),
        ("holds it most often from then on", "mauville_game_corner", ("leads", "Wattson", (3, 24))),
        ("qualifier 5 keeps him off until his badge", "mauville_game_corner", ("absent", "Wattson", (0, 2))),
    ],
    "Route 117 Day-Care": [
        ("**Roxanne** holds it most often through 9 badges", "route117_daycare", ("leads", "Roxanne", (0, 9))),
        ("**Wattson** joins at 3 badges", "route117_daycare", ("joins", "Wattson", 3)),
        ("from 10 badges on he holds it most often", "route117_daycare", ("leads", "Wattson", (10, 24))),
        ("**Will** joins at 6 badges", "route117_daycare", ("joins", "Will", 6)),
        ("qualifier 5 keeps him off until his badge", "route117_daycare", ("absent", "Wattson", (0, 2))),
    ],
    "Trainer Hill": [
        ("Sidney is no longer drawn", "trainer_hill", ("absent", "Sidney", (1, 24))),
    ],
    "Fiery Path": [
        ("**Norman** holds it most often through 3 badges", "fiery_path", ("leads", "Norman", (0, 3))),
        ("**Flannery** joins at 4 badges", "fiery_path", ("joins", "Flannery", 4)),
        ("**Bruno** joins at 4", "fiery_path", ("joins", "Bruno", 4)),
        ("**Drake** joins at 5 badges", "fiery_path", ("joins", "Drake", 5)),
        ("**Sidney** joins at 5", "fiery_path", ("joins", "Sidney", 5)),
        ("qualifier 5 keeps her off until her badge", "fiery_path", ("absent", "Flannery", (0, 3))),
    ],
    "Lavaridge hot springs": [
        ("**Roxanne** holds it most often through 3 badges", "lavaridge_hot_springs", ("leads", "Roxanne", (0, 3))),
        ("**Flannery** joins at 4 badges", "lavaridge_hot_springs", ("joins", "Flannery", 4)),
        ("holds it most often from then on", "lavaridge_hot_springs", ("leads", "Flannery", (4, 24))),
        ("**Drake** joins at 5 badges", "lavaridge_hot_springs", ("joins", "Drake", 5)),
        ("**Will** at 6", "lavaridge_hot_springs", ("joins", "Will", 6)),
        ("qualifier 5 keeps her off until her badge", "lavaridge_hot_springs", ("absent", "Flannery", (0, 3))),
    ],
    "Fortree City": [
        ("**Bugsy** holds it most often from 1 badge through 4", "fortree_city", ("leads", "Bugsy", (1, 4))),
        ("**Drake** joins at 5 badges", "fortree_city", ("joins", "Drake", 5)),
        ("holds it most often there", "fortree_city", ("leads", "Drake", (5, 5))),
        ("**Winona** joins at 6 badges", "fortree_city", ("joins", "Winona", 6)),
        ("holds it most often from then on", "fortree_city", ("leads", "Winona", (6, 24))),
        ("he joins at 6 badges", "fortree_city", ("joins", "Will", 6)),
        ("qualifier 5 keeps her off until her badge", "fortree_city", ("absent", "Winona", (0, 5))),
    ],
    "Mt. Pyre": [
        ("**Juan** holds it most often through 3 badges", "mt_pyre", ("leads", "Juan", (0, 3))),
        ("**Phoebe** joins at 4 badges", "mt_pyre", ("joins", "Phoebe", 4)),
        ("from then on holds it most often", "mt_pyre", ("leads", "Phoebe", (4, 24))),
        ("**Will** joins at 6 badges", "mt_pyre", ("joins", "Will", 6)),
        ("Tate & Liza are never placed", "mt_pyre", ("absent", "Tate & Liza", ALL)),
        ("Steven, whose Metagross is Psychic too, is aloof", "mt_pyre", ("absent", "Steven", ALL)),
    ],
    "Hoenn Safari Zone": [
        ("They trade the lead through 10 badges", "hoenn_safari_zone", ("leads among", ("Norman", "Winona"), (0, 10))),
        ("**Drake** joins at 5 badges", "hoenn_safari_zone", ("joins", "Drake", 5)),
        ("**Will** at 6", "hoenn_safari_zone", ("joins", "Will", 6)),
        ("Lance, Wallace, and Steven are aloof", "hoenn_safari_zone", ("absent", "Lance", ALL)),
        ("Lance, Wallace, and Steven are aloof", "hoenn_safari_zone", ("absent", "Wallace", ALL)),
        ("Lance, Wallace, and Steven are aloof", "hoenn_safari_zone", ("absent", "Steven", ALL)),
        ("Tate & Liza are never placed", "hoenn_safari_zone", ("absent", "Tate & Liza", ALL)),
    ],
    "Lilycove harbour": [
        ("**Juan** and **Winona** trade the lead from a new save through 17 badges", "lilycove_harbour", ("leads "
            "among", ("Juan", "Winona"), (0, 17))),
        ("**Drake** joins at 5 badges", "lilycove_harbour", ("joins", "Drake", 5)),
        ("**Sidney** at 5", "lilycove_harbour", ("joins", "Sidney", 5)),
        ("**Will** at 6", "lilycove_harbour", ("joins", "Will", 6)),
        ("Glacia and Wallace, whose Water aces fit", "lilycove_harbour", ("absent", "Glacia", ALL)),
        ("Glacia and Wallace, whose Water aces fit", "lilycove_harbour", ("absent", "Wallace", ALL)),
        ("and Lance, whose Dragonite flies", "lilycove_harbour", ("absent", "Lance", ALL)),
        ("Steven is aloof too", "lilycove_harbour", ("absent", "Steven", ALL)),
        ("Tate & Liza are never placed", "lilycove_harbour", ("absent", "Tate & Liza", ALL)),
    ],
    "Shoal Cave": [
        ("**Juan** holds it most often through 4 badges", "shoal_cave", ("leads", "Juan", (0, 4))),
        ("he and Juan trade the lead", "shoal_cave", ("leads among", ("Juan", "Sidney"), (5, 24))),
        ("**Sidney** joins at 5 badges", "shoal_cave", ("joins", "Sidney", 5)),
        ("**Bruno** joins at 4 badges", "shoal_cave", ("joins", "Bruno", 4)),
        ("**Drake** at 5", "shoal_cave", ("joins", "Drake", 5)),
        ("**Will** at 6", "shoal_cave", ("joins", "Will", 6)),
        ("Glacia and Wallace, whose Walrein and Milotic fit the cave best, are aloof", "shoal_cave", ("absent",
            "Glacia", ALL)),
        ("Glacia and Wallace, whose Walrein and Milotic fit the cave best, are aloof", "shoal_cave", ("absent",
            "Wallace", ALL)),
        ("Tate & Liza are never placed", "shoal_cave", ("absent", "Tate & Liza", ALL)),
    ],
    "Hoenn Victory Road": [
        ("**Steven** is within reach at 11 to 15 badges", "hoenn_victory_road", ("joins", "Steven", 11, [16, 17, 24])),
        ("Wallace and Glacia never come", "hoenn_victory_road", ("absent", "Wallace", ALL)),
        ("Wallace and Glacia never come", "hoenn_victory_road", ("absent", "Glacia", ALL)),
        ("Lance, whose Dragonite fits", "hoenn_victory_road", ("absent", "Lance", ALL)),
        ("Tate & Liza are never placed", "hoenn_victory_road", ("absent", "Tate & Liza", ALL)),
    ],
    "Battle Frontier": [
        ("**Norman** and **Sidney** trade the lead from 8 badges on", "battle_frontier", ("leads among", ("Norman",
            "Sidney"), (8, 24))),
        ("Steven and Lance are aloof", "battle_frontier", ("absent", "Steven", ALL)),
        ("Steven and Lance are aloof", "battle_frontier", ("absent", "Lance", ALL)),
        ("Tate & Liza are never placed", "battle_frontier", ("absent", "Tate & Liza", ALL)),
    ],
}

# Percentages in a Hoenn worked example that aren't the mirror's numbers, with why: wild encounter slots.
HOENN_NOT_QUOTES = {
    "Petalburg Woods": [
        "day slot 1, a WURMPLE-only slot, at 20% of land encounters",
    ],
    "Granite Cave": [
        "slot 9 at 4% of land encounters and night slot 10 at 4%",
    ],
}


# Per region: its quotes, claims and set-aside percentages (keyed by worked example), and the badge mode and start
# region its examples read in (placement.World.with_badges), with any story flags they assume set. Johto's and
# Hoenn's tables read "that many badges in each region's order at once", from their own start region.


# The Sevii worked examples' quotes, claims and set-aside percentages, as Kanto's above; their badges read in
# REGISTRIES["sevii"]'s mode.
SEVII_QUOTES = {
    "Ember Spa": ("ember_spa", [
        (OPEN, ALL, "The spa is open on about 24% of days"),
        ("Blue", (0, 1), "**Blue** holds it on 29% to 38% of its open days through 1 badge"),
        ("Giovanni", (0, 1), "**Giovanni** on 13% to 16%"),
        ("Brock", (0, 1), "**Brock** on 2% to 5%"),
        ("Misty", (0, 1), "**Misty** on 1%"),
        (EMPTY, (0, 0), "on 54% of its open days on a new save"),
        (EMPTY, (1, 1), "and on 39% at 1 badge"),
        ("Blaine", (2, 5), "on 59% to 69% through 5 badges"),
        ("Blaine", (6, 24), "46% to 57% after"),
        ("Giovanni", (2, 24), "**Giovanni** takes 11% to 23% of its open days from 2 badges"),
        ("Blue", (2, 24), "**Blue** 10% to 15%"),
        ("Brock", (2, 24), "**Brock** 3% to 9%"),
        ("Misty", (2, 24), "**Misty** 1% to 4%"),
        ("Will", (6, 24), "with 3% to 6%"),
        (EMPTY, (2, 24), "On 1% to 4% of its open days the spa stands empty"),
    ]),
    "Treasure Beach": ("treasure_beach", [
        (OPEN, ALL, "The beach is open on about 26% of days"),
        (EMPTY, (0, 0), "on 84% of its open days on a new save"),
        (EMPTY, (1, 3), "75% to 78% from 1 to 3 badges"),
        (EMPTY, (4, 4), "and 60% at 4"),
        ("Giovanni", (0, 0), "**Giovanni** holds it on 12% on a new save"),
        ("Giovanni", (1, 4), "15% to 24% from 1 to 4 badges"),
        ("Brock", (0, 4), "**Brock** on 2% to 12%"),
        ("Misty", (0, 4), "**Misty** on 1% to 4%"),
        ("Lorelei", (5, 24), "on 34% to 49%"),
        ("Giovanni", (5, 24), "**Giovanni** takes 11% to 21%"),
        ("Brock", (5, 24), "**Brock** 9% to 14%"),
        ("Drake", (5, 24), "badges too, 9% to 14%"),
        ("Misty", (5, 24), "**Misty** on 5% to 10%"),
        ("Will", (6, 24), "with 4% to 10%"),
        (EMPTY, (5, 24), "stands empty on 2% to 5% of its open days"),
    ]),
    "Cape Brink": ("cape_brink", [
        (OPEN, ALL, "The cape is open on about 23% of days"),
        ("Erika", (0, 3), "on 50% to 53% of its open days"),
        ("Lt. Surge", (0, 3), "on 37% to 41%"),
        ("Erika", (4, 24), "Erika takes 33% to 43%"),
        ("Lt. Surge", (4, 5), "Lt. Surge 43% at 4 and 5 badges"),
        ("Lt. Surge", (6, 24), "36% to 48% from 6"),
        ("Giovanni", (0, 5), "takes 3% to 7% through 5 badges"),
        ("Giovanni", (6, 24), "4% to 14% from 6"),
        ("Brock", ALL, "**Brock** on 1% to 5% throughout"),
        ("Misty", ALL, "**Misty** on 0% to 4%"),
        ("Will", (6, 24), "with 2% to 5%"),
        (EMPTY, ALL, "On 1% to 4% of its open days the cape stands empty"),
    ]),
    "Resort Gorgeous": ("resort_gorgeous", [
        (OPEN, ALL, "The resort is open on about 26% of days"),
        ("Lt. Surge", (0, 0), "holds it on 69% of its open days on a new save"),
        ("Lt. Surge", (1, 1), "and 70% at 1 badge"),
        (EMPTY, (0, 0), "stands empty on 26%"),
        (EMPTY, (1, 1), "and 24%"),
        (EMPTY, (2, 4), "1% to 2% through 4 badges"),
        (EMPTY, (5, 24), "then 0% to 1%"),
        ("Lt. Surge", (2, 4), "takes 38% to 45% through 4 badges"),
        ("Lt. Surge", (5, 24), "13% to 22% from 5"),
        ("Blaine", (2, 4), "with 51% to 52% through 4 badges"),
        ("Blaine", (5, 24), "9% to 26% from 5"),
        ("Lorelei", (5, 24), "on 39% to 53%"),
        ("Misty", (0, 4), "holds it on 1% to 4% through 4 badges"),
        ("Misty", (5, 24), "5% to 13% from 5"),
        ("Brock", ALL, "**Brock** on 2% to 4%"),
        ("Will", (6, 24), "on 5% to 10%"),
    ]),
    "Trainer Tower": ("trainer_tower", [
        (OPEN, ALL, "about 25% of days"),
        ("Brawly", (0, 3), "on 26% to 28%"),
        ("Bugsy", (0, 3), "on 20% to 26%"),
        ("Giovanni", (0, 3), "on 8% to 12%"),
        (EMPTY, (0, 3), "35% to 43%"),
        ("Bruno", (4, 4), "on 32%"),
        ("Brawly", (4, 4), "on 27%"),
        (EMPTY, (4, 4), "empty on 13%"),
        ("Lorelei", (5, 10), "on 24% to 34%"),
        ("Drake", (5, 24), "9% to 19%"),
        ("Bruno", (5, 24), "12% to 25%"),
        (EMPTY, (5, 24), "1% or less"),
    ]),
    "Tanoby Ruins": ("tanoby_ruins", [
        (OPEN, ALL, "about 25% of days"),
        ("Blue", (1, 24), "on 35% to 50%"),
        ("Blue", (0, 0), "holds it on 27%"),
        (EMPTY, (0, 0), "with the ruins empty on 40%"),
        (EMPTY, (0, 0), "they stand empty on 40%"),
        ("Giovanni", ALL, "takes 9% to 19%"),
        ("Brawly", (0, 4), "17% to 22%"),
        ("Brawly", (5, 24), "10% to 19%"),
        ("Brock", ALL, "1% to 11%"),
        ("Misty", (0, 4), "2% to 3%"),
        ("Misty", (5, 24), "5% to 11%"),
        ("Will", (6, 24), "with 7% to 16%"),
        (EMPTY, (0, 3), "22% to 40%"),
    ]),
}

SEVII_CLAIMS = {
    "Ember Spa": [
        ("**Blaine** joins at 2 badges", "ember_spa", ("joins", "Blaine", 2)),
        ("from then on holds it most often", "ember_spa", ("leads", "Blaine", (2, 24))),
        ("**Will** joins at 6 badges", "ember_spa", ("joins", "Will", 6)),
        ("Steven would score 5, but he, Lance, Glacia, and Wallace are aloof", "ember_spa", ("absent", "Steven", ALL)),
        ("Steven would score 5, but he, Lance, Glacia, and Wallace are aloof", "ember_spa", ("absent", "Lance", ALL)),
        ("Steven would score 5, but he, Lance, Glacia, and Wallace are aloof", "ember_spa", ("absent", "Glacia", ALL)),
        ("Steven would score 5, but he, Lance, Glacia, and Wallace are aloof", "ember_spa", ("absent", "Wallace", ALL)),
        ("Tate & Liza are never placed", "ember_spa", ("absent", "Tate & Liza", ALL)),
        ("so he is out of reach until 2 badges", "ember_spa", ("absent", "Blaine", (0, 1))),
    ],
    "Treasure Beach": [
        ("**Lorelei** joins at 5 badges", "treasure_beach", ("joins", "Lorelei", 5)),
        ("from then on holds it most often", "treasure_beach", ("leads", "Lorelei", (5, 24))),
        ("**Drake**, who joins at 5 badges too", "treasure_beach", ("joins", "Drake", 5)),
        ("**Will** joins at 6 badges", "treasure_beach", ("joins", "Will", 6)),
        ("Glacia and Wallace would\nscore 6, but they are aloof", "treasure_beach", ("absent", "Glacia", ALL)),
        ("Tate & Liza\nare never placed", "treasure_beach", ("absent", "Tate & Liza", ALL)),
    ],
    "Cape Brink": [
        ("**Erika** holds it most often through 3 badges", "cape_brink", ("leads", "Erika", (0, 3))),
        ("**Will** joins\nat 6 badges", "cape_brink", ("joins", "Will", 6)),
        ("Steven, Glacia, and Wallace are aloof", "cape_brink", ("absent", "Steven", ALL)),
        ("Steven, Glacia, and Wallace are aloof", "cape_brink", ("absent", "Glacia", ALL)),
        ("Steven, Glacia, and Wallace are aloof", "cape_brink", ("absent", "Wallace", ALL)),
    ],
    "Resort Gorgeous": [
        ("**Blaine** joins at 2 badges", "resort_gorgeous", ("joins", "Blaine", 2)),
        ("**Lorelei** joins at 5 badges and from then\non holds it most often", "resort_gorgeous",
         ("joins", "Lorelei", 5)),
        ("**Lorelei** joins at 5 badges and from then\non holds it most often", "resort_gorgeous",
         ("leads", "Lorelei", (5, 24))),
        ("**Will**, who joins at 6 badges", "resort_gorgeous", ("joins", "Will", 6)),
        ("Glacia, Wallace, and Steven are aloof", "resort_gorgeous", ("absent", "Glacia", ALL)),
        ("Glacia, Wallace, and Steven are aloof", "resort_gorgeous", ("absent", "Wallace", ALL)),
        ("Glacia, Wallace, and Steven are aloof", "resort_gorgeous", ("absent", "Steven", ALL)),
        ("Tate & Liza\nare never placed", "resort_gorgeous", ("absent", "Tate & Liza", ALL)),
    ],
    "Trainer Tower": [
        ("**Brawly** holds it most often through 3 badges", "trainer_tower", ("leads", "Brawly", (0, 3))),
        ("**Bruno** joins at 4 badges", "trainer_tower", ("joins", "Bruno", 4)),
        ("**Lorelei** and **Drake** join at 5 badges", "trainer_tower", ("joins", "Lorelei", 5)),
        ("**Lorelei** and **Drake** join at 5 badges", "trainer_tower", ("joins", "Drake", 5)),
        ("Lorelei holds it most often from 5 to 10 badges", "trainer_tower", ("leads", "Lorelei", (5, 10))),
    ],
    "Tanoby Ruins": [
        ("**Blue** holds it most often from 1 badge on", "tanoby_ruins", ("leads", "Blue", (1, 24))),
        ("**Will** joins at 6 badges", "tanoby_ruins", ("joins", "Will", 6)),
    ],
}

# Percentages in a Sevii worked example that aren't the mirror's numbers, with why: wild encounter slots.
SEVII_NOT_QUOTES = {
    "Ember Spa": [
    ],
    "Treasure Beach": [
    ],
    "Cape Brink": [
        "4% each",
        "TOXEL is a 1% slot",
    ],
    "Resort Gorgeous": [
    ],
}

# The Alola worked examples' quotes, claims and set-aside percentages, as Kanto's above; their badges read in
# REGISTRIES["alola"]'s mode.
ALOLA_QUOTES = {
    "Melemele beach": ("melemele_beach", [
        (OPEN, ALL, "about 25% of days"),
        ("Brawly", (0, 3), "on 24% to 26%"),
        ("Bugsy", (0, 3), "on 19% to 24%"),
        ("Giovanni", (0, 3), "on 10% to 15%"),
        (EMPTY, (0, 3), "36% to 44%"),
        (EMPTY, (4, 4), "on 12% at 4"),
        ("Bruno", (4, 4), "on 28%"),
        ("Drake", (5, 24), "with 14% to 18%"),
        ("Will", (6, 24), "with 3% to 8%"),
        ("Giovanni", (5, 24), "holds it on 16% to 21%"),
        ("Bruno", (5, 24), "**Bruno** on 16% to 21%"),
        ("Brawly", (5, 24), "on 15% to 20%"),
        ("Bugsy", (5, 24), "on 11% to 18%"),
        ("Misty", (5, 24), "on 6% to 10%"),
    ]),
    "Akala Forest": ("akala_forest", [
        (OPEN, ALL, "about 26% of days"),
        ("Bugsy", (4, 24), "on 27% to 36%"),
        ("Bugsy", (0, 3), "on 22% to 26%"),
        ("Brawly", (0, 3), "21% to 23%"),
        (EMPTY, (0, 3), "36% to 45%"),
        ("Bruno", (4, 24), "with 13% to 21%"),
        ("Drake", (5, 24), "with 12% to 16%"),
        ("Giovanni", ALL, "takes 7% to 12%"),
        ("Brock", ALL, "2% to 7%"),
        ("Misty", ALL, "1% to 5%"),
        ("Will", (6, 24), "with 3% to 7%"),
        (EMPTY, (5, 24), "3% or less"),
        (EMPTY, (0, 0), "empty on 45%"),
    ]),
}

ALOLA_CLAIMS = {
    "Melemele beach": [
        ("**Brawly** holds it most often through 3 badges", "melemele_beach", ("leads", "Brawly", (0, 3))),
        ("**Bruno** joins at 4 badges", "melemele_beach", ("joins", "Bruno", 4)),
        ("**Drake** joins at 5 badges", "melemele_beach", ("joins", "Drake", 5)),
        ("**Will** at 6", "melemele_beach", ("joins", "Will", 6)),
    ],
    "Akala Forest": [
        ("**Bugsy** holds it most often from 4 badges", "akala_forest", ("leads", "Bugsy", (4, 24))),
        ("**Bruno** joins at 4 badges", "akala_forest", ("joins", "Bruno", 4)),
        ("**Drake** at 5", "akala_forest", ("joins", "Drake", 5)),
        ("**Will** joins at 6 badges", "akala_forest", ("joins", "Will", 6)),
    ],
}

# Percentages in an Alola worked example that aren't the mirror's numbers, with why: wild encounter slots.
ALOLA_NOT_QUOTES = {
    "Akala Forest": [
        "at 4% of land encounters",
    ],
}


REGISTRIES = {
    "kanto": {"quotes": QUOTES, "claims": CLAIMS, "not_quotes": NOT_QUOTES, "mode": ("start", "kanto")},
    # Johto's examples read with the Radio Tower quiz solved (as Kanto's read with Misty's Route 25 date over).
    "johto": {"quotes": JOHTO_QUOTES, "claims": JOHTO_CLAIMS, "not_quotes": JOHTO_NOT_QUOTES,
              "mode": ("each", "johto", frozenset({"FLAG_ENABLE_RADIO"}))},
    # Hoenn's read as Johto's, by a player who didn't grow up in Norman's household.
    "hoenn": {"quotes": HOENN_QUOTES, "claims": HOENN_CLAIMS, "not_quotes": HOENN_NOT_QUOTES,
              "mode": ("each", "hoenn", frozenset({"FLAG_ENABLE_RADIO"}))},
    # The islands' read as Johto's and Hoenn's, by a player who started in Kanto.
    "sevii": {"quotes": SEVII_QUOTES, "claims": SEVII_CLAIMS, "not_quotes": SEVII_NOT_QUOTES,
              "mode": ("each", "kanto", frozenset({"FLAG_ENABLE_RADIO"}))},
    "alola": {"quotes": ALOLA_QUOTES, "claims": ALOLA_CLAIMS, "not_quotes": ALOLA_NOT_QUOTES,
              "mode": ("each", "kanto", frozenset({"FLAG_ENABLE_RADIO"}))},
}


def registered(key):
    """Every registered (title, entry, mode) of one registry kind, over all regions."""
    return [(title, entry, reg["mode"]) for reg in REGISTRIES.values() for title, entry in reg[key].items()]


def flat(text):
    return re.sub(r"\s+", " ", text)


def worked_examples():
    text = SPEC.read_text()
    out = {}
    for m in re.finditer(r"^## Worked example: (.+)$", text, re.M):
        end = text.find("\n## ", m.end())
        out[m.group(1)] = flat(text[m.end():end if end >= 0 else len(text)])
    return out


def badge_counts(span):
    return span if isinstance(span, list) else range(span[0], span[1] + 1)


class Mirror:
    """Per badge count, each haunt's open rate and each holder's share of its open days, in percent."""

    def __init__(self):
        self.placement = P.shared()

    def at(self, badges, mode=("start", "kanto")):
        return {slug: (100 * rate, {n: 100 * v for n, v in held.items()})
                for slug, (rate, held) in self.placement.badge_stats(badges, 3000, *mode).items()}

    def held(self, slug, badges, mode=("start", "kanto")):
        """Who holds the haunt at this badge count, by share of its open days, no one left out."""
        return {n: v for n, v in self.at(badges, mode).get(slug, (0, {}))[1].items() if n != EMPTY}

    def values(self, slug, who, span, mode=("start", "kanto")):
        """The unrounded values a quote speaks for."""
        out = []
        for badges in badge_counts(span):
            rate, held = self.at(badges, mode).get(slug, (0, {}))
            if who is OPEN:
                out.append(rate)
            elif isinstance(who, tuple):
                out += [held[name] for name in who if name in held]
            else:
                out.append(held.get(who, 0))
        return out


def whole(value):
    return int(value + 0.5)


def check(text, values):
    """None if the quote's numbers read true of the values, else what the mirror says instead."""
    quoted = [int(n) for n in re.findall(r"(\d+)%", text)]
    lo, hi = min(map(whole, values)), max(map(whole, values))
    said = f"{lo}% to {hi}%" if lo != hi else f"{lo}%"
    if "up to" in text:
        return None if hi == quoted[0] else f"up to {hi}%"
    if "or less" in text:
        return None if hi <= quoted[0] else f"{hi}% or less"
    if "under" in text:
        return None if max(values) < quoted[0] else f"under {whole(max(values) + 0.5)}%"
    if len(quoted) == 2:
        return None if (lo, hi) == tuple(quoted) else said
    return None if lo == hi == quoted[0] else said


MIRROR = Mirror()


def claim_failures(slug, kind, who, *rest, mode=("start", "kanto")):
    """The badge counts where a claim doesn't hold, with what the mirror has there."""
    out = []
    if kind == "joins":
        first, but = rest[0], (rest[1] if len(rest) > 1 else [])
        for badges in range(0, 25):
            share = MIRROR.held(slug, badges, mode).get(who, 0)
            if (share > 0) != (badges >= first and badges not in but):
                out.append((badges, round(share)))
        return out
    *ranks, span = rest
    for badges in badge_counts(span):
        held = MIRROR.held(slug, badges, mode)
        if kind == "absent":
            ok = who not in held
        elif kind == "ranks":
            mine = whole(held.get(who, 0))
            ok = 1 + sum(whole(v) > mine for n, v in held.items() if n != who) in ranks[0]
        else:
            top = max(held, key=held.get)
            ok = top == who if kind == "leads" else top in who
        if not ok:
            out.append((badges, {n: whole(v) for n, v in sorted(held.items(), key=lambda kv: -kv[1])[:4]}))
    return out


class SpecQuoteTest(unittest.TestCase):
    def test_quotes_are_in_their_worked_examples(self):
        examples = worked_examples()
        for title, (_, quotes), _ in registered("quotes"):
            for _, _, text in quotes:
                with self.subTest(example=title, quote=text):
                    self.assertEqual(examples[title].count(flat(text)), 1)

    def test_every_percentage_is_a_quote_or_set_aside(self):
        examples = worked_examples()
        for region, reg in REGISTRIES.items():
            for title in examples:
                if title not in reg["quotes"]:
                    continue
                body = examples[title]
                covered = []
                for text in [q[2] for q in reg["quotes"][title][1]] + reg["not_quotes"].get(title, []):
                    start = body.find(flat(text))
                    if start >= 0:
                        covered.append((start, start + len(flat(text))))
                for m in re.finditer(r"\d+%", body):
                    with self.subTest(example=title, at=body[max(0, m.start() - 40):m.end() + 10]):
                        self.assertTrue(any(a <= m.start() < b for a, b in covered))

    def test_every_worked_example_of_a_region_in_the_catalog_is_registered(self):
        # A region's worked examples must all be registered once it has haunts in the catalog (today Kanto and Johto).
        for region, reg in REGISTRIES.items():
            slugs = {h["slug"] for h in MIRROR.placement.haunts if h["region"] == region}
            with self.subTest(region=region):
                self.assertEqual({slug for slug, _ in reg["quotes"].values()}, slugs)

    def test_claims_are_in_their_worked_examples(self):
        examples = worked_examples()
        for title, claims, _ in registered("claims"):
            for text, _, _ in claims:
                with self.subTest(example=title, claim=text):
                    self.assertEqual(examples[title].count(flat(text)), 1)

    def test_claims_hold_in_the_mirror(self):
        for title, claims, mode in registered("claims"):
            for text, slug, (kind, who, *rest) in claims:
                with self.subTest(example=title, claim=text, check=kind):
                    self.assertEqual(claim_failures(slug, kind, who, *rest, mode=mode), [])

    def test_quotes_match_the_mirror(self):
        for title, (slug, quotes), mode in registered("quotes"):
            for who, span, text in quotes:
                with self.subTest(example=title, quote=text):
                    self.assertIsNone(check(text, MIRROR.values(slug, who, span, mode)))


if __name__ == "__main__":
    unittest.main()
