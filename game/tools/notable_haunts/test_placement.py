"""Haunt placement's host mirror against the notable haunts spec: the worked examples' day-by-day scenes, the
open rates and draw shares they quote, and the "next door" rule (Candidates, qualifier 5)."""

import json
import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL))
import generate as G  # noqa: E402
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

# The scenes the Johto worked examples quote, as SCENES; their badges are that many in each region's order at once,
# with the Radio Tower quiz solved (the spec's "Days, badges, and placement"). "(empty)" for a haunt open with no one.
JOHTO_SCENES = [
    (43, 1, "cherrygrove_city", "Whitney", (9, 13)),
    (43, 1, "trainer_school", "Falkner", (25, 29)),
    (213, 4, "cherrygrove_city", "Whitney", (9, 25)),
    (213, 4, "olivine_cafe", "Misty", None),
    (45, 1, "trainer_school", "Falkner", (25, 33)),
    (148, 2, "trainer_school", "Blue", (4, 29)),
    (296, 8, "trainer_school", "Will", (4, 33)),
    (11, 0, "sprout_tower", "Drake", (36, 72)),
    (18, 1, "sprout_tower", "Drake", (49, 108)),
    (26, 2, "sprout_tower", "(empty)", None),
    (18, 0, "union_cave", "Jasmine", (16, 20)),
    (77, 2, "union_cave", "Chuck", (36, 69)),
    (128, 5, "union_cave", "Drake", (25, 225)),
    (38, 1, "ruins_of_alph", "Blue", (16, 29)),
    (47, 3, "ruins_of_alph", "Misty", (49, 94)),
    (61, 8, "ruins_of_alph", "Will", (36, 124)),
    (44, 1, "ilex_forest", "Morty", (9, 13)),
    (44, 2, "ilex_forest", "Bugsy", (25, 33)),
    (71, 2, "ilex_forest", "Bugsy", (25, 33)),
    (48, 5, "ilex_forest", "Koga", (4, 32)),
    (5, 1, "route34_daycare", "Falkner", (4, 8)),
    (22, 2, "route34_daycare", "Falkner", (4, 8)),
    (37, 3, "route34_daycare", "Whitney", (9, 21)),
    (44, 3, "route34_daycare", "Whitney", (9, 30)),
    (25, 2, "goldenrod_game_corner", "(empty)", None),
    (27, 2, "goldenrod_game_corner", "Falkner", (4, 13)),
    (41, 3, "goldenrod_game_corner", "Whitney", (16, 24)),
    (5, 1, "national_park", "Whitney", (49, 114)),
    (17, 3, "national_park", "Bugsy", (25, 122)),
    (28, 3, "national_park", "Whitney", (49, 82)),
    (24, 2, "burned_tower", "Brock", (4, 12)),
    (25, 2, "burned_tower", None, None),
    (30, 2, "burned_tower", "Blue", (4, 13)),
    (37, 4, "burned_tower", "Morty", (36, 57)),
    (38, 4, "burned_tower", None, None),
    (12, 1, "moomoo_farm", "Falkner", (16, 65)),
    (16, 1, "moomoo_farm", "Whitney", (49, 74)),
    (51, 4, "moomoo_farm", "Pryce", (4, 69)),
    (7, 0, "olivine_harbour", "Falkner", (9, 9)),
    (32, 2, "olivine_harbour", "Chuck", (25, 29)),
    (56, 6, "olivine_harbour", "Jasmine", (9, 54)),
    (8, 2, "olivine_cafe", "Chuck", (25, 42)),
    (130, 6, "olivine_cafe", "Jasmine", (25, 62)),
    (19, 0, "olivine_cafe", "Whitney", (9, 18)),
    (11, 3, "cianwood_shore", "Brawly", (36, 40)),
    (7, 6, "cianwood_shore", "Chuck", (81, 166)),
    (40, 3, "johto_safari_zone", "Falkner", (36, 113)),
    (43, 8, "johto_safari_zone", "Pryce", (25, 121)),
    (21, 2, "mt_mortar", "Giovanni", (36, 88)),
    (23, 8, "mt_mortar", "Bruno", (36, 201)),
    (4, 4, "lake_of_rage", "Misty", (49, 86)),
    (41, 11, "lake_of_rage", "Drake", (25, 114)),
    (12, 2, "tohjo_falls", "Chuck", (49, 76)),
    (58, 2, "tohjo_falls", "Brock", (25, 101)),
    (107, 8, "tohjo_falls", "Will", (25, 61)),
    (11, 16, "mt_silver", "Clair", (49, 216)),
    (139, 16, "mt_silver", "Karen", (25, 155)),
    (40, 15, "mt_silver", None, None),
]

# The scenes the Hoenn worked examples quote, as JOHTO_SCENES, by a player who didn't grow up in Norman's household
# and whose New Mauville request isn't standing.
HOENN_SCENES = [
    (24, 0, "oldale_town", "Norman", (9, 18)),
    (24, 0, "slateport_market", "Winona", (9, 18)),
    (58, 0, "oldale_town", "Bugsy", (9, 27)),
    (5, 1, "petalburg_woods", "Bugsy", (25, 34)),
    (20, 2, "petalburg_woods", "Roxanne", (4, 4)),
    (5, 0, "petalburg_woods", "(empty)", None),
    (45, 0, "rustboro_school", "Brock", (9, 9)),
    (7, 1, "rustboro_school", "Roxanne", (16, 24)),
    (45, 2, "rustboro_school", "Wattson", (4, 12)),
    (28, 0, "granite_cave", "Roxanne", (16, 24)),
    (39, 2, "granite_cave", "Brawly", (36, 99)),
    (45, 5, "granite_cave", "Bruno", (49, 192)),
    (16, 0, "seashore_house", "Norman", (9, 36)),
    (6, 2, "seashore_house", "Roxanne", (9, 36)),
    (53, 6, "seashore_house", "Sidney", (9, 54)),
    (24, 1, "slateport_market", "Flannery", (9, 13)),
    (4, 6, "slateport_market", "Winona", (4, 8)),
    (27, 2, "slateport_market", "Misty", (9, 22)),
    (11, 1, "mauville_game_corner", "Flannery", (4, 8)),
    (15, 2, "mauville_game_corner", "Winona", (4, 8)),
    (11, 3, "mauville_game_corner", "Wattson", (9, 17)),
    (18, 0, "route117_daycare", "Roxanne", (9, 18)),
    (62, 2, "route117_daycare", "Roxanne", (4, 8)),
    (35, 3, "route117_daycare", "Wattson", (4, 16)),
    (37, 0, "trainer_hill", "Bruno", (4, 12)),
    (31, 1, "trainer_hill", "Drake", (9, 18)),
    (62, 2, "trainer_hill", "(empty)", None),
    (57, 1, "fiery_path", "Norman", (9, 22)),
    (19, 2, "fiery_path", "Blue", (9, 22)),
    (33, 4, "fiery_path", "Flannery", (16, 34)),
    (13, 0, "lavaridge_hot_springs", "Roxanne", (9, 18)),
    (28, 2, "lavaridge_hot_springs", "Blue", (4, 8)),
    (22, 4, "lavaridge_hot_springs", "Flannery", (25, 33)),
    (37, 0, "fortree_city", "Roxanne", (9, 59)),
    (11, 5, "fortree_city", "Drake", (16, 20)),
    (37, 6, "fortree_city", "Winona", (49, 101)),
    (36, 3, "mt_pyre", "Juan", (4, 8)),
    (18, 4, "mt_pyre", "Phoebe", (36, 48)),
    (324, 5, "mt_pyre", "Blue", (4, 48)),
    (14, 3, "hoenn_safari_zone", "Norman", (16, 41)),
    (31, 4, "hoenn_safari_zone", "Norman", (16, 36)),
    (60, 5, "hoenn_safari_zone", "Drake", (16, 48)),
    (15, 2, "lilycove_harbour", "Juan", (16, 20)),
    (25, 3, "lilycove_harbour", "Winona", (16, 32)),
    (146, 6, "lilycove_harbour", "Misty", (36, 76)),
    (47, 2, "shoal_cave", "Juan", (25, 25)),
    (38, 4, "shoal_cave", "Norman", (9, 65)),
    (29, 8, "shoal_cave", "Sidney", (25, 90)),
    (40, 7, "hoenn_victory_road", None, None),
    (51, 8, "hoenn_victory_road", "Bugsy", (49, 209)),
    (330, 12, "hoenn_victory_road", "Steven", (16, 185)),
    (63, 7, "battle_frontier", None, None),
    (96, 8, "battle_frontier", "Norman", (9, 67)),
    (111, 16, "battle_frontier", "Sidney", (9, 48)),
]

# The scenes the Sevii and Alola worked examples quote, as JOHTO_SCENES, by a player who started in Kanto.
ISLAND_SCENES = [
    (3, 2, "ember_spa", "Blaine", (16, 16)),
    (12, 3, "ember_spa", "Blaine", (16, 20)),
    (235, 4, "ember_spa", "Misty", (9, 13)),
    (7, 2, "treasure_beach", "Giovanni", (25, 25)),
    (38, 5, "treasure_beach", "Lorelei", (16, 20)),
    (46, 5, "treasure_beach", "Drake", (4, 4)),
    (7, 0, "cape_brink", "Erika", (25, 50)),
    (6, 4, "cape_brink", "Lt. Surge", (16, 36)),
    (9, 6, "cape_brink", "Giovanni", (9, 33)),
    (8, 1, "resort_gorgeous", "Lt. Surge", (4, 4)),
    (8, 5, "resort_gorgeous", "Lorelei", (16, 24)),
    (11, 6, "resort_gorgeous", "Lorelei", (16, 29)),
    (11, 2, "trainer_tower", "Giovanni", (4, 4)),
    (63, 1, "trainer_tower", "Brawly", (4, 4)),
    (92, 5, "viridian_city", "Brock", (36, 44)),
    (92, 5, "trainer_tower", "Lorelei", (9, 18)),
    (13, 2, "tanoby_ruins", "Blue", (16, 16)),
    (51, 6, "tanoby_ruins", "Will", (36, 68)),
    (22, 0, "tanoby_ruins", "(empty)", None),
    (78, 1, "melemele_beach", "Brawly", (9, 9)),
    (15, 5, "melemele_beach", "Giovanni", (25, 43)),
    (21, 1, "melemele_beach", "(empty)", None),
    (4, 1, "akala_forest", "Bugsy", (49, 49)),
    (17, 5, "akala_forest", "Drake", (9, 18)),
    (9, 0, "akala_forest", "(empty)", None),
]

# Qualifier 5, per region: Gym town -> the haunts next door, as the spec lists them and what the map data adds.
# A region's entries go in with its content PR; a region with no haunts in the catalog is not checked.
SPEC_NEXT_DOOR = {
    "kanto": {
        "pewter": {"pewter_museum", "digletts_cave"},
        "vermilion": {"vermilion_harbour", "digletts_cave"},
        "celadon": {"celadon_game_corner", "celadon_rooftop"},
        "saffron": {"fighting_dojo", "dojo_back_room"},
        "fuchsia": {"safari_zone"},
        "cinnabar": {"cinnabar_shore"},
        "cerulean": {"cerulean_cave"},
        "viridian": {"route_1", "viridian_city"},
    },
    "johto": {
        "violet": {"trainer_school", "sprout_tower"},
        "goldenrod": {"route34_daycare", "goldenrod_game_corner"},
        "ecruteak": {"burned_tower"},
        "olivine": {"moomoo_farm", "olivine_harbour", "olivine_cafe"},
        "cianwood": {"cianwood_shore"},
    },
    "hoenn": {
        "rustboro": {"rustboro_school"},
        "mauville": {"mauville_game_corner", "route117_daycare"},
        "lavaridge": {"lavaridge_hot_springs"},
        "fortree": {"fortree_city"},
    },
}
# Seafoam Islands is entered from Route 20, which meets Cinnabar; Diglett's Cave from Route 2, which meets Viridian.
MAP_ADDS = {
    "kanto": {"cinnabar": {"seafoam_islands"}, "viridian": {"digletts_cave"}},
    # Union Cave is entered from Routes 32 and 33, which meet Violet and Azalea; Mt. Mortar from Route 42, which
    # meets Ecruteak and Mahogany.
    "johto": {"violet": {"union_cave"}, "azalea": {"union_cave"}, "ecruteak": {"mt_mortar"},
              "mahogany": {"mt_mortar"}},
    # Petalburg Woods is a forest off Route 104, which meets Rustboro and Petalburg; Granite Cave is entered from
    # Route 106, which meets Dewford; Trainer Hill from Route 111, which meets Mauville; Fiery Path from Route 112,
    # which meets Lavaridge; Shoal Cave from Route 125, which meets Mossdeep (Tate & Liza are never placed).
    "hoenn": {"rustboro": {"petalburg_woods"}, "petalburg": {"petalburg_woods"}, "dewford": {"granite_cave"},
              "mauville": {"trainer_hill"}, "lavaridge": {"fiery_path"}, "mossdeep": {"shoal_cave"}},
}

# Per region: (the elite gate's TR, how many open below it, how many open from it), one in six of the active haunts,
# rounded up. Kanto: 3 of 17 below TR 80, 4 of 22 from 80. Johto: 3 of 18 below TR 120, 4 of 19 from 120. Hoenn: 3 of
# 16 below TR 80, 3 of 18 from 80. The islands, Sevii and Alola as one group with no elite haunt: 2 of 8 throughout.
OPEN_COUNTS = {"kanto": (80, 3, 4), "johto": (120, 3, 4), "hoenn": (80, 3, 3), "islands": (80, 2, 2)}

PLACEMENT = P.shared()


def scene_world(badges):
    return P.World.kanto_badges(min(badges, 8))


def johto_scene_world(badges):
    return P.World.with_badges(badges, "each", "johto", flags={"FLAG_ENABLE_RADIO"})


def hoenn_scene_world(badges):
    return P.World.with_badges(badges, "each", "hoenn", flags={"FLAG_ENABLE_RADIO"})


def island_scene_world(badges):
    return P.World.with_badges(badges, "each", "kanto", flags={"FLAG_ENABLE_RADIO"})


def courier_recipient(haunt, sender, wp, placed, ticket, home_gyms):
    """NotableHaunt_PickRecipient: the recipient list and the pick for `sender` at `haunt`. `placed` maps each placed
    trainer's name to the region of the haunt they hold; `home_gyms` names the Gym Leaders the player has met who are
    at home in their Gym (the ROM's HomeGyms, before it drops the placed ones)."""
    trainers = PLACEMENT.trainers
    by_name = {t["name"]: t for t in trainers}
    home = by_name[sender]["_region"]
    group = {"sevii": "kanto"}
    region = haunt["region"]
    away = home != group.get(region, region) if region != "alola" else True
    reach = lambda name: ticket or group.get(placed[name], placed[name]) == group.get(region, region)
    i = [t["name"] for t in trainers].index(sender)
    after = [t["name"] for t in trainers[i + 1:] + trainers[:i]]
    gyms = {n for n in home_gyms if by_name[n]["_hometown"] and n not in placed}
    for in_list in (lambda n: by_name[n]["_region"] == home
                    and ((n in placed and reach(n)) or (away and ticket and n in gyms)),
                    lambda n: n in placed and reach(n)):
        names = [n for n in after if in_list(n)]
        if names:
            return names, names[wp % len(names)]
    return [], None


# The Courier scenes the worked examples quote: (world, day, badges, haunt, sender, the player holds the S.S. Ticket,
# the Gym Leaders the player has met who are at home, the recipient list, the recipient).
COURIER_SCENES = [
    # Viridian City: Misty's parcel, Brock's, and Drake's, home to Hoenn.
    ("kanto", 6, 1, "viridian_city", "Misty", False, set(), ["Lt. Surge", "Giovanni", "Brock"], "Giovanni"),
    ("kanto", 21, 3, "viridian_city", "Brock", False, set(), ["Misty", "Erika", "Blaine"], "Misty"),
    ("kanto", 36, 5, "viridian_city", "Drake", True, set(), ["Roxanne", "Brawly"], "Roxanne"),
    # Cherrygrove City: Whitney's two parcels.
    ("johto", 43, 1, "cherrygrove_city", "Whitney", True, set(), ["Falkner", "Bugsy"], "Falkner"),
    ("johto", 213, 4, "cherrygrove_city", "Whitney", True, set(),
     ["Brawly", "Wattson", "Norman", "Brock", "Misty", "Erika", "Blaine", "Blue", "Bruno"], "Misty"),
    # Oldale Town: Norman's parcel, and Bugsy's, from the fallback list before the Ticket.
    ("hoenn", 24, 0, "oldale_town", "Norman", False, set(), ["Winona"], "Winona"),
    ("hoenn", 58, 0, "oldale_town", "Bugsy", False, set(), ["Roxanne", "Juan"], "Roxanne"),
    # Trainer Tower: Giovanni's parcel and Brawly's; Brock's at Viridian City, delivered at the tower.
    ("islands", 11, 2, "trainer_tower", "Giovanni", True, set(), ["Brock", "Misty", "Blaine"], "Blaine"),
    ("islands", 63, 1, "trainer_tower", "Brawly", True, set(), ["Norman", "Roxanne"], "Norman"),
    ("islands", 92, 5, "viridian_city", "Brock", True, set(), ["Misty", "Giovanni", "Lorelei"], "Lorelei"),
]
COURIER_WORLDS = {"kanto": scene_world, "johto": johto_scene_world, "hoenn": hoenn_scene_world,
                  "islands": island_scene_world}


class PlacementSceneTest(unittest.TestCase):
    def test_worked_example_scenes(self):
        haunts = {h["slug"]: h for h in PLACEMENT.haunts}
        scenes = ([(s, scene_world) for s in SCENES] + [(s, johto_scene_world) for s in JOHTO_SCENES]
                  + [(s, hoenn_scene_world) for s in HOENN_SCENES] + [(s, island_scene_world) for s in ISLAND_SCENES])
        for (day, badges, slug, who, weights), world in scenes:
            with self.subTest(day=day, badges=badges, haunt=slug):
                wp = P.world_progress(badges)
                placed = {h["slug"]: (t, rw) for h, t, rw in PLACEMENT.place(day, wp, world(badges))}
                if who is None:
                    self.assertNotIn(slug, placed)
                    continue
                if who == "(empty)":
                    self.assertIsNone(placed[slug][0])
                    continue
                trainer, roll = placed[slug]
                self.assertEqual(trainer["name"], who)
                if weights:
                    weight = PLACEMENT.score(trainer, haunts[slug], wp) ** 2
                    self.assertEqual((weight, roll[1]), weights)

    def test_courier_scenes(self):
        haunts = {h["slug"]: h for h in PLACEMENT.haunts}
        for world, day, badges, slug, sender, ticket, home_gyms, names, recipient in COURIER_SCENES:
            with self.subTest(world=world, day=day, sender=sender):
                wp = P.world_progress(badges)
                placed = {t["name"]: h for h, t, _ in PLACEMENT.place(day, wp, COURIER_WORLDS[world](badges)) if t}
                self.assertEqual(placed[sender]["slug"], slug)
                regions = {name: h["region"] for name, h in placed.items()}
                self.assertEqual(courier_recipient(haunts[slug], sender, wp, regions, ticket, home_gyms),
                                 (names, recipient))

    def test_courier_reach(self):
        # Without the Ticket, the fallback list keeps to the haunt's region, Sevii counting as Kanto; with it, anyone.
        haunts = {h["slug"]: h for h in PLACEMENT.haunts}
        placed = {"Brock": "kanto", "Norman": "hoenn", "Misty": "johto", "Lorelei": "sevii"}
        tower, oldale = haunts["trainer_tower"], haunts["oldale_town"]
        self.assertEqual(courier_recipient(tower, "Brawly", 0, placed, True, set()), (["Norman"], "Norman"))
        self.assertEqual(courier_recipient(tower, "Brawly", 0, placed, False, set()), (["Brock", "Lorelei"], "Brock"))
        self.assertEqual(courier_recipient(oldale, "Giovanni", 0, placed, False, set()), (["Norman"], "Norman"))
        # Away with the Ticket, a met leader at home in their Gym counts; without it, never.
        self.assertEqual(courier_recipient(tower, "Drake", 0, {"Brock": "kanto"}, True, {"Roxanne", "Juan"}),
                         (["Roxanne", "Juan"], "Roxanne"))
        self.assertEqual(courier_recipient(tower, "Drake", 0, {"Brock": "kanto"}, False, {"Roxanne", "Juan"}),
                         (["Brock"], "Brock"))

    def test_route_1_first_open_days(self):
        days = [d for d in range(1, 13) if any(h["slug"] == "route_1" for h in PLACEMENT.open_haunts(d, 0))]
        self.assertEqual(days, [4, 5, 10, 12])

    def test_day_one_opens_nothing(self):
        self.assertEqual(PLACEMENT.open_haunts(1, 0), [])
        self.assertEqual(PLACEMENT.open_haunts(1, 160), [])

    def test_open_haunts_per_region(self):
        # One in six of a group's active haunts, rounded up, below and above its elite gate.
        groups = {}
        for h in PLACEMENT.haunts:
            groups.setdefault("islands" if h["region"] in ("sevii", "alola") else h["region"], []).append(h)
        self.assertEqual(set(groups) - set(OPEN_COUNTS), set(), "a region in the catalog needs its open counts")
        for region, haunts in groups.items():
            gate, below, above = OPEN_COUNTS[region]
            with self.subTest(region=region):
                for wp, want in ((0, below), (gate - 1, below), (gate, above), (160, above)):
                    active = [h for h in haunts if PLACEMENT.active(h, wp)]
                    opened = [h for h in PLACEMENT.open_haunts(2, wp) if h in haunts]
                    self.assertEqual(len(opened), want)
                    self.assertEqual(want, -(-len(active) // 6))

    def test_kanto_open_counts(self):
        # 3 of Kanto's 17 below TR 80, 4 of 22 from 80.
        kanto = [h for h in PLACEMENT.haunts if h["region"] == "kanto"]
        self.assertEqual(len([h for h in kanto if PLACEMENT.active(h, 0)]), 17)
        self.assertEqual(len([h for h in kanto if PLACEMENT.active(h, 80)]), 22)
        self.assertEqual(len([h for h in PLACEMENT.open_haunts(2, 0) if h in kanto]), 3)
        self.assertEqual(len([h for h in PLACEMENT.open_haunts(2, 80) if h in kanto]), 4)

    def test_badge_modes(self):
        self.assertEqual(P.World.with_badges(2).badges, {"brock", "misty"})
        self.assertEqual(P.World.with_badges(2).badges, P.World.kanto_badges(2).badges)
        self.assertEqual(P.World.with_badges(2, "start", "johto").badges, {"falkner", "bugsy"})
        self.assertEqual(P.World.with_badges(1, "each").badges, {"brock", "falkner", "roxanne"})
        self.assertEqual(len(P.World.with_badges(30, "each").badges), 24)
        for region, order in P.BADGE_ORDERS.items():
            self.assertEqual(len(set(order)), 8, region)
        self.assertEqual(P.BADGE_ORDERS["hoenn"][6], "tate-liza")


class PlacementRateTest(unittest.TestCase):
    """Diglett's Cave's quoted open rate and draw shares, over days 2 to 3000."""

    def shares(self, badges):
        return PLACEMENT.badge_stats(badges)["digletts_cave"]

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
        return PLACEMENT.badge_stats(badges).get("league_plaza", (0, {}))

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


class StoryRules:
    def allows(self, slug, haunt, world):
        t = next(t for t in PLACEMENT.trainers if t["slug"] == slug)
        h = next(h for h in PLACEMENT.haunts if h["slug"] == haunt)
        return PLACEMENT.story_allows(t, h, world)


class JohtoStoryTest(StoryRules, unittest.TestCase):
    """Qualifier 4's Johto rules."""

    def test_bugsy_is_kept_out_of_ilex_forest_until_his_badge(self):
        # The gate keeps the forest from being next door to Azalea, but his Gym is a few steps past it (user,
        # 2026-12-12).
        self.assertFalse(self.allows("bugsy", "ilex_forest", P.World()))
        self.assertTrue(self.allows("bugsy", "ilex_forest", P.World(badges={"bugsy"})))
        self.assertTrue(self.allows("bugsy", "national_park", P.World()))
        # On a new save he is in reach and scores 5 there, so placement is where the rule shows.
        for badges in (0, 1):
            world = P.World.with_badges(badges, "each", "johto", flags={"FLAG_ENABLE_RADIO"})
            for day in range(2, 301):
                with self.subTest(badges=badges, day=day):
                    held = {h["slug"]: t for h, t, _ in PLACEMENT.place(day, P.world_progress(badges), world)}
                    self.assertNotEqual((held.get("ilex_forest") or {}).get("slug"), "bugsy")

    def test_giovanni_is_never_at_tohjo_falls(self):
        self.assertFalse(self.allows("giovanni", "tohjo_falls", P.World(badges={"giovanni"})))

    def test_whitney_waits_for_the_radio_quiz_next_door_to_goldenrod(self):
        for haunt in ("goldenrod_game_corner", "route34_daycare"):
            with self.subTest(haunt=haunt):
                self.assertFalse(self.allows("whitney", haunt, P.World(badges={"whitney"})))
                self.assertTrue(self.allows("whitney", haunt, P.World(badges={"whitney"}, flags={"FLAG_ENABLE_RADIO"})))

    def test_jasmine_tends_amphy_away_from_olivine(self):
        tending = P.World(flags={"FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE"})
        for haunt in ("olivine_harbour", "olivine_cafe", "moomoo_farm"):
            with self.subTest(haunt=haunt):
                self.assertFalse(self.allows("jasmine", haunt, tending))
                self.assertTrue(self.allows("jasmine", haunt, P.World()))


class HoennStoryTest(StoryRules, unittest.TestCase):
    """Qualifier 4's Hoenn rules."""

    def test_wattson_stays_outside_for_new_mauville_next_door_to_mauville(self):
        outside = P.World(badges={"wattson"}, flags={"WATTSON_OUTSIDE"})
        for haunt in ("mauville_game_corner", "route117_daycare", "trainer_hill"):
            with self.subTest(haunt=haunt):
                self.assertFalse(self.allows("wattson", haunt, outside))
                self.assertTrue(self.allows("wattson", haunt, P.World(badges={"wattson"})))
        self.assertTrue(self.allows("wattson", "slateport_market", outside))

    def test_norman_is_never_placed_for_a_player_raised_in_his_household(self):
        home = P.World(badges={"norman"}, native_hoenn_household=True)
        for haunt in ("oldale_town", "seashore_house", "hoenn_safari_zone", "battle_frontier"):
            with self.subTest(haunt=haunt):
                self.assertFalse(self.allows("norman", haunt, home))
                self.assertTrue(self.allows("norman", haunt, P.World(badges={"norman"})))


class NextDoorTest(unittest.TestCase):
    def test_a_forest_off_an_edge_map_is_next_door_and_nothing_else_is(self):
        # Petalburg Woods is a route-type map of its own section, with no edges, whose every warp leads back to
        # Route 104, which edges both Rustboro and Petalburg: next door to both, so Roxanne and Norman are kept out
        # before their badges (2026-12-10). Route 40 and 41 (a seam-warp strip, with edges of their own) and Jagged
        # Pass (which leads on to Mt. Chimney) are not.
        near = G.next_door()
        self.assertIn("MAP_PETALBURG_WOODS", near["rustboro"])
        self.assertIn("MAP_PETALBURG_WOODS", near["petalburg"])
        self.assertNotIn("MAP_ROUTE40_HNS", near["cianwood"])
        self.assertNotIn("MAP_ROUTE41_HNS", near["olivine"])
        self.assertNotIn("MAP_JAGGED_PASS", near["lavaridge"])

    def test_johto_and_hoenn_next_door_sets_are_pinned(self):
        # The exact maps next door to each Johto and Hoenn Gym town, before their haunts are in the catalog: a map
        # or rule change that moves one fails here, naming the town (test_next_door.json).
        pinned = json.loads((TOOL / "test_next_door.json").read_text())
        near = G.next_door()
        for region, towns in pinned.items():
            for town, maps in towns.items():
                with self.subTest(region=region, town=town):
                    self.assertEqual(sorted(near[town]), maps)

    def test_next_door_matches_the_spec_and_the_maps(self):
        regions = {h["region"] for h in PLACEMENT.haunts}
        for region, spec in SPEC_NEXT_DOOR.items():
            if region not in regions:
                continue
            slugs = {h["slug"] for h in PLACEMENT.haunts if h["region"] == region}
            for town, haunts in spec.items():
                with self.subTest(region=region, town=town):
                    found = {slug for slug, towns in PLACEMENT.next_door.items() if town in towns and slug in slugs}
                    self.assertEqual(found, haunts | MAP_ADDS[region].get(town, set()))


if __name__ == "__main__":
    unittest.main()
