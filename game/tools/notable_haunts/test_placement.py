"""Haunt placement's host mirror against the notable haunts spec: the worked examples' day-by-day scenes, the
open rates and draw shares they quote, and the "next door" rule (Candidates, qualifier 5)."""

import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL))
import placement as P  # noqa: E402

# The scenes the worked examples quote: (day, Kanto badges in story order, haunt, who holds it, (their weight,
# the pool's total weight)). None for a haunt the scene says is closed that day; weights where the scene gives them.
SCENES = [
    (10, 2, "route_1", "Janine", (9, 46)),
    (11, 2, "route_1", None, None),
    (11, 2, "viridian_forest", "Bugsy", None),
    (11, 2, "viridian_city", "Brock", None),
    (12, 2, "route_1", "Janine", None),
    (22, 5, "route_1", "Drake", (49, 119)),
    (6, 1, "viridian_city", "Misty", (9, 9)),
    (6, 1, "safari_zone", "Brock", None),
    (6, 1, "mt_moon_outside", "Giovanni", None),
    (21, 3, "viridian_city", "Brock", (36, 36)),
    (21, 3, "vermilion_harbour", "Misty", (49, 102)),
    (21, 3, "celadon_game_corner", "Blaine", None),
    (22, 3, "viridian_city", "Brock", None),
    (22, 3, "vermilion_harbour", "Lt. Surge", None),
    (23, 3, "cerulean_cape", "Misty", (100, 104)),
    (23, 3, "celadon_rooftop", "Brock", None),
    (36, 5, "viridian_city", "Drake", (4, 44)),
    (8, 2, "mt_moon_outside", "Giovanni", (25, 50)),
    (26, 2, "mt_moon_outside", "Brock", (16, 50)),
    (36, 2, "mt_moon_outside", "Brock", None),
    (7, 2, "rock_tunnel", "Brawly", (36, 97)),
    (8, 5, "rock_tunnel", "Bruno", (49, 199)),
    (37, 3, "power_plant", "Lt. Surge", (16, 28)),
    (38, 3, "power_plant", None, None),
    (39, 3, "power_plant", None, None),
    (40, 3, "power_plant", "Lt. Surge", None),
    (37, 3, "lavender_soul_house", "Erika", (4, 8)),
    (43, 3, "viridian_forest", "Erika", None),
    (47, 3, "safari_zone", "Erika", None),
    (49, 3, "lavender_soul_house", "Janine", (4, 8)),
    (59, 3, "lavender_soul_house", "Janine", None),
    (13, 3, "vermilion_harbour", "Lt. Surge", (49, 102)),
    (4, 1, "celadon_rooftop", "Brock", (4, 13)),
    (16, 4, "celadon_rooftop", "Erika", (49, 53)),
    (9, 1, "fighting_dojo", "Brawly", (36, 56)),
    (50, 4, "fighting_dojo", "Bruno", (49, 123)),
    (7, 8, "dojo_back_room", "Sabrina", (49, 145)),
    (25, 8, "dojo_back_room", "Will", (36, 109)),
    (46, 4, "safari_zone", "Erika", (16, 29)),
    (54, 5, "safari_zone", "Janine", (49, 77)),
    (5, 5, "seafoam_islands", "Lorelei", (49, 119)),
    (30, 5, "seafoam_islands", "Drake", (9, 119)),
    (9, 5, "cinnabar_shore", "Blue", (4, 12)),
    (26, 6, "cinnabar_shore", "Blue", (4, 12)),
    (57, 8, "victory_road", "Brawly", (49, 235)),
    (70, 8, "victory_road", "Bruno", (36, 226)),
    (13, 12, "cerulean_cave", "Sabrina", (25, 141)),
    (23, 12, "cerulean_cave", "Steven", (16, 112)),
    (8, 8, "indigo_plateau", "Misty", (4, 16)),
    (36, 8, "indigo_plateau", "Blue", (4, 12)),
    (36, 8, "mt_moon_outside", "Brock", None),
    (5, 8, "league_plaza", "Steven", (9, 9)),
    (7, 8, "league_plaza", None, None),
    (12, 12, "league_plaza", "Wallace", (25, 25)),
    (5, 18, "league_plaza", "Lance", (25, 50)),
    (6, 18, "league_plaza", "Wallace", (25, 50)),
    (5, 21, "league_plaza", "Lance", (25, 25)),
]

# Qualifier 5's Kanto list in the spec, and what the map data adds to it.
SPEC_NEXT_DOOR = {
    "pewter": {"pewter_museum", "digletts_cave"},
    "vermilion": {"vermilion_harbour", "digletts_cave"},
    "celadon": {"celadon_game_corner", "celadon_rooftop"},
    "saffron": {"fighting_dojo", "dojo_back_room"},
    "fuchsia": {"safari_zone"},
    "cinnabar": {"cinnabar_shore"},
    "cerulean": {"cerulean_cave"},
    "viridian": {"route_1", "viridian_city"},
}
# Seafoam Islands is entered from Route 20, which meets Cinnabar; Diglett's Cave from Route 2, which meets Viridian.
MAP_ADDS = {"cinnabar": {"seafoam_islands"}, "viridian": {"digletts_cave"}}

PLACEMENT = P.Placement()


def scene_world(badges):
    return P.World.kanto_badges(min(badges, 8))


class PlacementSceneTest(unittest.TestCase):
    def test_worked_example_scenes(self):
        haunts = {h["slug"]: h for h in PLACEMENT.haunts}
        for day, badges, slug, who, weights in SCENES:
            with self.subTest(day=day, badges=badges, haunt=slug):
                wp = P.world_progress(badges)
                placed = {h["slug"]: (t, rw) for h, t, rw in PLACEMENT.place(day, wp, scene_world(badges))}
                if who is None:
                    self.assertNotIn(slug, placed)
                    continue
                trainer, roll = placed[slug]
                self.assertEqual(trainer["name"], who)
                if weights:
                    weight = PLACEMENT.score(trainer, haunts[slug], wp) ** 2
                    self.assertEqual((weight, roll[1]), weights)

    def test_route_1_first_open_days(self):
        days = [d for d in range(1, 13) if any(h["slug"] == "route_1" for h in PLACEMENT.open_haunts(d, 0))]
        self.assertEqual(days, [4, 5, 10, 12])

    def test_day_one_opens_nothing(self):
        self.assertEqual(PLACEMENT.open_haunts(1, 0), [])
        self.assertEqual(PLACEMENT.open_haunts(1, 160), [])

    def test_open_haunts_per_region(self):
        # One in six: 3 of Kanto's 17 below TR 80, 4 of 22 from 80.
        self.assertEqual(len(PLACEMENT.open_haunts(2, 0)), 3)
        self.assertEqual(len(PLACEMENT.open_haunts(2, 80)), 4)


class PlacementRateTest(unittest.TestCase):
    """Diglett's Cave's quoted open rate and draw shares, over days 2 to 3000."""

    def shares(self, badges):
        held, open_days = {}, 0
        for day in range(2, 3001):
            for h, t, _ in PLACEMENT.place(day, P.world_progress(badges), scene_world(badges)):
                if h["slug"] == "digletts_cave":
                    open_days += 1
                    held[t["name"]] = held.get(t["name"], 0) + 1
        return open_days / 2999, {n: c / open_days for n, c in held.items()}

    def test_digletts_cave(self):
        rate, new_save = self.shares(0)
        self.assertAlmostEqual(rate, 0.18, delta=0.01)
        self.assertEqual(round(new_save["Giovanni"] * 100), 64)
        self.assertNotIn("Brock", new_save)          # next door to his Gym until his badge
        _, one = self.shares(1)
        self.assertTrue(0.38 <= one["Giovanni"] < 0.445 and 0.175 <= one["Brock"] < 0.265)
        _, five = self.shares(5)
        self.assertTrue(0.105 <= five["Drake"] < 0.195)


class LeaguePlazaTest(unittest.TestCase):
    """The League plaza's quoted open rate and hosts: one Handicap host per badge band, never empty."""

    def shares(self, badges):
        held, open_days = {}, 0
        for day in range(2, 3001):
            for h, t, _ in PLACEMENT.place(day, P.world_progress(badges), scene_world(badges)):
                if h["slug"] == "league_plaza":
                    open_days += 1
                    held[t["name"] if t else None] = held.get(t["name"] if t else None, 0) + 1
        return open_days / 2999, {n: c / open_days for n, c in held.items()}

    def test_inactive_before_eight_badges(self):
        rate, _ = self.shares(7)
        self.assertEqual(rate, 0)

    def test_hosts_by_badges(self):
        for badges, hosts in ((8, {"Steven"}), (9, {"Wallace"}), (17, {"Wallace"}), (18, {"Wallace", "Lance"}),
                              (20, {"Wallace", "Lance"}), (21, {"Lance"}), (24, {"Lance"})):
            with self.subTest(badges=badges):
                rate, held = self.shares(badges)
                self.assertAlmostEqual(rate, 0.17, delta=0.01)
                self.assertEqual(set(held), hosts)
        _, both = self.shares(18)
        self.assertTrue(0.45 <= both["Lance"] <= 0.55)


class NextDoorTest(unittest.TestCase):
    def test_kanto_next_door_matches_the_spec_and_the_maps(self):
        for town, haunts in SPEC_NEXT_DOOR.items():
            with self.subTest(town=town):
                found = {slug for slug, towns in PLACEMENT.next_door.items() if town in towns}
                self.assertEqual(found, haunts | MAP_ADDS.get(town, set()))


if __name__ == "__main__":
    unittest.main()
