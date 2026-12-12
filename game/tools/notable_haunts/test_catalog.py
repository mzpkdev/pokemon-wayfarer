"""Acceptance item 1 (catalog) of the notable haunts spec: the validator accepts the catalog and refuses bad tags."""

import copy
import json
import os
import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL))
import generate as G  # noqa: E402

ROOT = TOOL.parents[1]
CATALOG = json.loads(G.CATALOG.read_text())
MAPS_BUILT = (ROOT / "data/maps/groups.inc").exists() and (ROOT / "include/constants/map_groups.h").exists()
REQUIRE_MAPS = os.environ.get("NOTABLE_HAUNTS_REQUIRE_MAPS") == "1"


def haunt(slug):
    return next(h for h in CATALOG["haunts"] if h["slug"] == slug)


def errors_with(change, slug="route_1", maps=False):
    data = copy.deepcopy(CATALOG)
    change(next(h for h in data["haunts"] if h["slug"] == slug))
    return G.validate_maps(data) if maps else G.validate(data)


class CatalogTagTest(unittest.TestCase):
    def test_catalog_is_valid(self):
        self.assertEqual(G.validate(CATALOG), [])

    def test_kanto_is_numbered_one_to_twenty_two_in_catalog_order(self):
        self.assertEqual([h["number"] for h in CATALOG["haunts"]], list(range(1, 23)))
        self.assertTrue(all(h["region"] == "kanto" for h in CATALOG["haunts"]))

    def test_generated_output_is_current(self):
        ids, table = G.generate(CATALOG)
        self.assertEqual(G.IDS_OUTPUT.read_text(), ids)
        self.assertEqual(G.DATA_OUTPUT.read_text(), table)

    def test_names_fit_twenty_characters(self):
        self.assertEqual(haunt("fighting_dojo")["name"], "FIGHTING DOJO")
        self.assertEqual(haunt("indigo_plateau")["name"], "INDIGO PLATEAU")
        self.assertTrue(errors_with(lambda h: h.update(name="SAFFRON FIGHTING DOJO")))

    def test_activities_are_one_or_two_from_the_shared_list(self):
        self.assertTrue(errors_with(lambda h: h.update(activities=[])))
        self.assertTrue(errors_with(lambda h: h.update(activities=["train", "relax", "study"])))
        self.assertTrue(errors_with(lambda h: h.update(activities=["picnic"])))
        self.assertEqual(errors_with(lambda h: h.update(activities=["train", "lie_low"])), [])

    def test_capacity_is_one_in_v0(self):
        self.assertTrue(errors_with(lambda h: h.update(capacity=2)))

    def test_themes_are_at_most_three_battle_types(self):
        self.assertTrue(errors_with(lambda h: h.update(themes=["rock", "fighting", "dragon", "steel"])))
        self.assertTrue(errors_with(lambda h: h.update(themes=["stellar"])))
        self.assertEqual(errors_with(lambda h: h.update(themes=[])), [])

    def test_maps_must_exist(self):
        self.assertTrue(errors_with(lambda h: h.update(maps=["MAP_NOWHERE"])))

    def test_elite_gates(self):
        self.assertEqual({h["slug"] for h in CATALOG["haunts"] if h["eliteTR"]},
                         {"dojo_back_room", "victory_road", "cerulean_cave", "indigo_plateau", "league_plaza"})
        self.assertTrue(all(h["eliteTR"] in (None, 80) for h in CATALOG["haunts"]))

    def test_walks_author_an_exit_and_wrong_exits(self):
        self.assertTrue(errors_with(lambda h: h["quest"].pop("wrongExits"), "rock_tunnel"))
        self.assertTrue(errors_with(lambda h: h["quest"].update(exit={"map": "MAP_ROUTE10_HNS", "x": 1, "y": 1}),
                                    "rock_tunnel"))
        self.assertTrue(errors_with(lambda h: h["quest"].update(exit={"map": "MAP_ROUTE1_HNS", "x": 1, "y": 1}),
                                    "vermilion_harbour"))

    def test_lost_something_has_two_or_three_hinted_spots(self):
        self.assertTrue(errors_with(lambda h: h["quest"].update(spots=h["quest"]["spots"][:1]), "mt_moon_outside"))
        self.assertTrue(errors_with(lambda h: h["quest"]["spots"][0].update(hint=""), "mt_moon_outside"))
        self.assertTrue(errors_with(lambda h: h["quest"]["spots"][0].update(hint="By The Rock"), "mt_moon_outside"))

    def test_catch_species_and_bring_me_kind(self):
        self.assertTrue(errors_with(lambda h: h["quest"].update(species="SPECIES_NOT_A_MON"), "viridian_forest"))
        self.assertTrue(errors_with(lambda h: h["quest"].update(kind="sandwich")))
        self.assertEqual(haunt("celadon_rooftop")["quest"], {"type": "bring_me", "kind": "drink"})

    def test_lines_fit_one_message_box_and_use_known_placeholders(self):
        self.assertTrue(errors_with(lambda h: h.update(lines={"done": "word " * 30 + "end"})))
        self.assertTrue(errors_with(lambda h: h.update(lines={"done": "Hi {BUDDY}."})))
        self.assertTrue(errors_with(lambda h: h.update(lines={"loss": "Lost."})))   # Bring me can't be lost
        # {ACE} only in the proposal of a quest fought against or with the ace.
        self.assertTrue(errors_with(lambda h: h.update(lines={"proposal": "Your best against {ACE}?"})))
        self.assertEqual(errors_with(lambda h: h.update(lines={"proposal": "Your best against {ACE}?"}),
                                     "seafoam_islands"), [])


@unittest.skipUnless(MAPS_BUILT or REQUIRE_MAPS, "needs the Wayfarer map outputs (make BUILD=wayfarer generated)")
class CatalogMapTest(unittest.TestCase):
    def test_catalog_matches_the_maps(self):
        self.assertEqual(G.validate_maps(CATALOG), [])

    def test_standing_tile_must_be_walkable_and_free(self):
        # (0, 0) of Route 1 is a tree; the Dojo back room's tile is Sabrina's seat unless the haunt replaces it.
        self.assertTrue(errors_with(lambda h: h["stand"].update(x=0, y=0), maps=True))
        self.assertTrue(errors_with(lambda h: h.pop("standReplaces"), "dojo_back_room", maps=True))

    def test_water_is_never_a_standing_tile(self):
        # Open sea off Cinnabar, the water east of the cape, and the harbour water by the pier.
        self.assertTrue(errors_with(lambda h: h["stand"].update(x=2, y=0), "cinnabar_shore", maps=True))
        self.assertTrue(errors_with(lambda h: h["stand"].update(x=108, y=15), "cerulean_cape", maps=True))
        self.assertTrue(errors_with(lambda h: h["stand"].update(x=3, y=0), "vermilion_harbour", maps=True))

    def test_tiles_must_be_reached_on_foot(self):
        # Mt. Moon's top-left corner is open ground on a level no path climbs to.
        self.assertTrue(errors_with(lambda h: h["quest"]["spots"][0].update(x=0, y=0), "mt_moon_outside", maps=True))

    def test_every_haunt_has_a_buddy_tile(self):
        self.assertTrue(errors_with(lambda h: (h.pop("buddy"), h.pop("buddyDerived"))))
        derived = {}
        data = copy.deepcopy(CATALOG)
        for h in data["haunts"]:
            if h.get("buddyDerived"):
                del h["buddy"], h["buddyDerived"]
        self.assertEqual(G.validate_maps(data, derive=derived), [])
        # Deriving again gives the tiles the catalog holds.
        self.assertEqual(derived, {h["slug"]: h["buddy"] for h in CATALOG["haunts"] if h.get("buddyDerived")})

    def test_a_derived_buddy_is_the_first_good_tile(self):
        # Route 1's derived buddy is east of the standing tile; west is a good tile too, but not the first.
        self.assertTrue(errors_with(lambda h: h["buddy"].update(x=h["stand"]["x"] - 1), maps=True))
        self.assertEqual(errors_with(lambda h: (h["buddy"].update(x=h["stand"]["x"] - 1), h.pop("buddyDerived")),
                                     maps=True), [])

    def test_a_buddy_never_stands_on_a_warp(self):
        # Rock Tunnel B1F's warp at (17, 2), beside a standing tile moved next to it.
        self.assertTrue(errors_with(lambda h: (h["stand"].update(x=18, y=2), h["buddy"].update(x=17, y=2),
                                               h.pop("buddyDerived")), "rock_tunnel", maps=True))

    def test_stand_replaces_the_object_on_its_tile(self):
        self.assertTrue(errors_with(lambda h: h.update(standReplaces="SaffronCity_FightingDojoVIP_EventScript_Nobody"),
                                    "dojo_back_room", maps=True))

    def test_every_way_out_of_a_walk_is_an_exit(self):
        self.assertTrue(errors_with(lambda h: h["quest"].update(wrongExits=[]), "digletts_cave", maps=True))

    def test_catch_species_lives_on_the_haunts_land_table(self):
        self.assertTrue(errors_with(lambda h: h["quest"].update(species="SPECIES_MEWTWO"), "viridian_forest",
                                    maps=True))

    def test_wanted_needs_local_species_of_any_method(self):
        def wanted(h):
            h["quest"] = {"type": "wanted"}
        # The Pewter Museum has no wild table; the Cinnabar shore has surfing and fishing tables only.
        self.assertTrue([e for e in errors_with(wanted, "pewter_museum", maps=True) if "Wanted" in e])
        self.assertFalse([e for e in errors_with(wanted, "cinnabar_shore", maps=True) if "Wanted" in e])


if __name__ == "__main__":
    unittest.main()
