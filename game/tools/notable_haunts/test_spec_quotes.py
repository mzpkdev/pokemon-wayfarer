"""The open rates and draw shares the notable haunts spec's Kanto worked examples quote, against the host mirror.

Every percentage in a Kanto worked example is either a registered quote below or set aside with its reason. A
registered quote's text must appear in its worked example as it is (line breaks aside), and its numbers must be
the mirror's: per badge count, how often the haunt opens over days 2 to 3000, or who holds it on its open days
(Kanto badges in story order, no league event, no partner; the spec's "Days, badges, and placement"), rounded to
whole percents. A catalog or rule change that moves a quoted number fails here, naming the quote to update.

How a quote's numbers read, over its badge counts:
  "A% to B%"     the lowest is A and the highest B
  "up to N%"     the highest is N
  "N% or less"   the highest is at most N
  "under N%"     every value is below N, unrounded
  "N%"           every value is N (with "about" too)
A quote about several trainers ("each") takes all their values together, leaving out the badge counts where one
of them is never drawn there."""

import re
import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL))
import placement as P  # noqa: E402

SPEC = TOOL.parents[2] / ".product/roadmap/specs/notable-haunts.md"
OPEN = None          # the haunt's open rate, of days
EMPTY = "(empty)"    # open days no one holds
ALL = (0, 24)

# The badge counts from 11 where Steven is within reach: his TR jumps past the reach band at 16, 17, and 24.
STEVEN_IN_REACH = [*range(11, 16), *range(18, 24)]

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
        ("Drake", (5, 24), "holds it on 12% to 19% of its open days from then on"),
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
        ("Lorelei", (5, 24), "and then holds it on 16% to 24% of its open days"),
        ("Will", (6, 24), "joins at 6 badges, with 14% to 22%"),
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
        ("Erika", ALL, "She holds it on 17% to 26%"),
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
        ("Will", (6, 24), "joins at 6 with 11% to 20%"),
        ("Giovanni", (5, 24), "Giovanni stays at 10% to 18%"),
    ]),
    "Viridian City": ("viridian_city", [
        (OPEN, (0, 7), "about 17% of days"),
        (OPEN, (8, 24), "(18% from 8 badges)"),
        ("Brock", (0, 0), "76% on a new save"),
        ("Brock", (1, 4), "67% to 72% from 1 to 4 badges"),
        ("Brock", (5, 24), "54% to 73% after"),
        ("Misty", (0, 4), "20% to 29% through 4 badges"),
        ("Misty", (5, 24), "5% to 14% after"),
        ("Drake", (5, 24), "once within reach, with 10% to 22%"),
        ("Will", (6, 24), "at 6, with 10% to 20%"),
        (EMPTY, (0, 4), "On 1% to 5% of its open days through 4 badges"),
    ]),
    "Mt. Moon outside": ("mt_moon_outside", [
        (OPEN, ALL, "The summit is open on about 17% of days"),
        ("Giovanni", (0, 0), "44% on a new save"),
        ("Giovanni", (1, 4), "38% to 54% from 1 to 4 badges"),
        ("Giovanni", (5, 24), "35% to 51% after"),
        ("Brock", (0, 0), "41% on a new save"),
        ("Brock", (1, 24), "27% to 41% after"),
        ("Misty", (0, 4), "15% to 23% through 4 badges"),
        ("Misty", (5, 24), "7% to 18% after"),
        ("Will", (6, 24), "sightsee: 9% to 20%"),
    ]),
    "Rock Tunnel": ("rock_tunnel", [
        (OPEN, (0, 7), "The tunnel is open on about 18% of days"),
        (OPEN, (8, 24), "(19% from 8 badges)"),
        ("Brawly", (0, 3), "through 3 badges: 39% to 40%"),
        ("Brawly", (4, 24), "After that he holds it on 21% to 29%"),
        ("Giovanni", (0, 4), "holds it on 32% to 35% through 4 badges"),
        ("Giovanni", (5, 24), "20% to 28% after"),
        ("Bruno", (4, 24), "with 19% to 29%"),
        ("Bugsy", ALL, "takes 8% to 21%"),
        ("Brock", ALL, "**Brock** 3% to 8%"),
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
        ("Misty", (5, 24), "and 21% to 29% after"),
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
        ("Will", (6, 24), "joins at 6 badges (6% to 16%)"),
        (EMPTY, (0, 3), "Before Erika's badge, 4% to 6% of open days find it empty"),
    ]),
    "Saffron Fighting Dojo": ("fighting_dojo", [
        (OPEN, ALL, "The Dojo is open on 18% of days"),
        ("Brawly", (0, 3), "holds it on 64% to 65% before 4 badges"),
        ("Brawly", (4, 24), "then 31% to 43%"),
        ("Bruno", (4, 24), "holds it on 28% to 44%"),
        ("Bugsy", (0, 3), "takes 29% to 31% early"),
        ("Bugsy", (4, 24), "and 12% to 27% after"),
        ("Giovanni", ALL, "comes on 2% to 7%"),
        (("Drake", "Lorelei"), (5, 24), "badges with up to 9% each"),
    ]),
    "Dojo back room": ("dojo_back_room", [
        (OPEN, (8, 24), "and then on 18% of days"),
        ("Sabrina", (8, 10), "holds it on 35% at 8 to 10 badges"),
        ("Sabrina", (11, 24), "and 23% to 35% after"),
        ("Misty", (8, 24), "takes 16% to 24%"),
        ("Will", (8, 24), "**Will** 18% to 24%"),
        ("Blue", (8, 24), "**Blue** 9% to 14%"),
        ("Steven", (11, 24), "joins at 11 badges with up to 24%"),
        (("Brock", "Brawly"), (8, 24), "come on 2% to 4% each"),
    ]),
    "Safari Zone": ("safari_zone", [
        (OPEN, ALL, "The Safari is open on 17% to 18% of days"),
        ("Janine", (5, 24), "then holds it on 55% to 65%"),
        ("Erika", (0, 4), "holds it on 44% to 52% before then"),
        ("Erika", (5, 24), "and 14% to 22% after"),
        ("Giovanni", (0, 4), "takes 12% to 28% early"),
        ("Giovanni", (5, 24), "and 4% to 11% later"),
        ("Misty", (0, 4), "**Misty** 13% to 25% early"),
        ("Brock", (0, 4), "**Brock** 8% to 19%"),
        ("Will", (6, 24), "joins at 6 badges (4% to 11%)"),
    ]),
    "Seafoam Islands": ("seafoam_islands", [
        (OPEN, ALL, "The cave is open on 17% to 19% of days"),
        ("Misty", (4, 4), "31% at 4"),
        ("Misty", (5, 24), "and 16% to 26% after"),
        ("Lorelei", (5, 24), "holds it on 36% to 44%"),
        (("Brawly", "Giovanni", "Bugsy"), (0, 3), "take 16% to 19% each through 3 badges"),
        ("Bruno", (4, 4), "**Bruno** takes 22%"),
        (("Brawly", "Giovanni", "Bugsy", "Bruno"), (5, 24), "all four fall to 3% to 12% once Lorelei comes"),
        (("Drake", "Will"), (5, 24), "with up to 9% each"),
    ]),
    "Cinnabar shore": ("cinnabar_shore", [
        (OPEN, ALL, "The shore is open on 18% to 19% of days"),
        ("Misty", (0, 6), "**Misty** (26% to 45%)"),
        ("Blue", (0, 6), "**Blue** (28% to 38%)"),
        ("Brock", (0, 6), "**Brock** (21% to 34%)"),
        ("Will", (6, 6), "takes 25% at 6 badges"),
        ("Blaine", (7, 24), "holds it on 67% to 83% once beaten"),
        (("Misty", "Blue", "Brock", "Will"), (7, 24), "fall to 4% to 12% each after"),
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
        ("Sabrina", (8, 24), "**Sabrina** (15% to 22%)"),
        ("Misty", (8, 24), "**Misty** (11% to 18%)"),
        ("Brawly", (8, 24), "**Brawly** (13% to 20%)"),
        ("Will", (8, 24), "**Will** (9% to 19%)"),
        ("Steven", STEVEN_IN_REACH, "12% to 19% from 11 badges"),
        (("Blue", "Giovanni", "Bugsy", "Drake", "Lorelei", "Bruno"), (8, 24), "take 1% to 10% each"),
    ]),
    "Indigo Plateau Pokémon Center": ("indigo_plateau", [
        (OPEN, (8, 24), "open on about 18% of days from 8 badges"),
        ("Will", (8, 24), "on 25% to 40%"),
        ("Misty", (8, 24), "**Misty** on 19% to 34%"),
        ("Blue", (8, 24), "**Blue** on 19% to 28%"),
        ("Brock", (8, 24), "**Brock** on 13% to 23%"),
    ]),
    "League plaza": ("league_plaza", [
        (OPEN, (8, 24), "The plaza is open on about 17% of days from 8 badges"),
        ("Wallace", (18, 20), "Wallace on 51%"),
        ("Lance", (18, 20), "**Lance** on 49% from 18 to 20"),
    ]),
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


def flat(text):
    return re.sub(r"\s+", " ", text)


def worked_examples():
    text = SPEC.read_text()
    out = {}
    for m in re.finditer(r"^## Worked example: (.+)$", text, re.M):
        end = text.find("\n## ", m.end())
        out[m.group(1)] = flat(text[m.end():end if end >= 0 else len(text)])
    return out


class Mirror:
    """Per badge count, each haunt's open rate and each holder's share of its open days, in percent."""

    def __init__(self):
        self.placement = P.Placement()
        self.by_badges = {}

    def at(self, badges):
        if badges not in self.by_badges:
            res = {}
            world = P.World.kanto_badges(min(badges, 8))
            for day in range(2, 3001):
                for h, t, _ in self.placement.place(day, P.world_progress(badges), world):
                    r = res.setdefault(h["slug"], [0, {}])
                    r[0] += 1
                    name = t["name"] if t else EMPTY
                    r[1][name] = r[1].get(name, 0) + 1
            self.by_badges[badges] = {slug: (100 * n / 2999, {k: 100 * c / n for k, c in held.items()})
                                      for slug, (n, held) in res.items()}
        return self.by_badges[badges]

    def values(self, slug, who, span):
        """The unrounded values a quote speaks for."""
        out = []
        for badges in (span if isinstance(span, list) else range(span[0], span[1] + 1)):
            rate, held = self.at(badges).get(slug, (0, {}))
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


class SpecQuoteTest(unittest.TestCase):
    def test_quotes_are_in_their_worked_examples(self):
        examples = worked_examples()
        for title, (_, quotes) in QUOTES.items():
            for _, _, text in quotes:
                with self.subTest(example=title, quote=text):
                    self.assertEqual(examples[title].count(flat(text)), 1)

    def test_every_percentage_is_a_quote_or_set_aside(self):
        examples = worked_examples()
        for title in examples:
            if title not in QUOTES:
                continue
            body = examples[title]
            covered = []
            for text in [q[2] for q in QUOTES[title][1]] + NOT_QUOTES.get(title, []):
                start = body.find(flat(text))
                if start >= 0:
                    covered.append((start, start + len(flat(text))))
            for m in re.finditer(r"\d+%", body):
                with self.subTest(example=title, at=body[max(0, m.start() - 40):m.end() + 10]):
                    self.assertTrue(any(a <= m.start() < b for a, b in covered))

    def test_kanto_worked_examples_are_all_registered(self):
        kanto = {h["slug"] for h in MIRROR.placement.haunts if h["region"] == "kanto"}
        self.assertEqual({slug for slug, _ in QUOTES.values()}, kanto)

    def test_quotes_match_the_mirror(self):
        for title, (slug, quotes) in QUOTES.items():
            for who, span, text in quotes:
                with self.subTest(example=title, quote=text):
                    self.assertIsNone(check(text, MIRROR.values(slug, who, span)))


if __name__ == "__main__":
    unittest.main()
