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


# Per region: its quotes, claims and set-aside percentages (keyed by worked example), and the badge mode and start
# region its examples read in (placement.World.with_badges), with any story flags they assume set. Johto's and
# Hoenn's tables read "that many badges in each region's order at once", from their own start region.
REGISTRIES = {
    "kanto": {"quotes": QUOTES, "claims": CLAIMS, "not_quotes": NOT_QUOTES, "mode": ("start", "kanto")},
    # Johto's examples read with the Radio Tower quiz solved (as Kanto's read with Misty's Route 25 date over).
    "johto": {"quotes": {}, "claims": {}, "not_quotes": {}, "mode": ("each", "johto", frozenset({"FLAG_ENABLE_RADIO"}))},
    "hoenn": {"quotes": {}, "claims": {}, "not_quotes": {}, "mode": ("each", "hoenn")},
    "sevii": {"quotes": {}, "claims": {}, "not_quotes": {}, "mode": ("each", "kanto")},
    "alola": {"quotes": {}, "claims": {}, "not_quotes": {}, "mode": ("each", "kanto")},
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
        # A region's worked examples must all be registered once it has haunts in the catalog (today Kanto only).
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
