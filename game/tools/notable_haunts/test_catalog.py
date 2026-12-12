"""Acceptance item 1 (catalog) of the notable haunts spec: the validator accepts the catalog and refuses bad tags."""

import copy
import itertools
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

    def test_numbers_are_contiguous_and_regions_are_fill_order_blocks(self):
        haunts = CATALOG["haunts"]
        self.assertEqual([h["number"] for h in haunts], list(range(1, len(haunts) + 1)))
        blocks = [region for region, _ in itertools.groupby(h["region"] for h in haunts)]
        self.assertEqual(len(blocks), len(set(blocks)), "a region is split into several blocks")
        self.assertEqual(blocks, sorted(blocks, key=G.REGIONS.index), "regions are out of fill order")
        self.assertEqual([h["number"] for h in haunts if h["region"] == "kanto"], list(range(1, 23)))
        self.assertEqual([h["number"] for h in haunts if h["region"] == "johto"], list(range(23, 42)))
        self.assertEqual([h["number"] for h in haunts if h["region"] == "hoenn"], list(range(42, 60)))

    def test_region_blocks_follow_the_fill_order(self):
        def swap(data):
            a, b = data["haunts"][20:22]     # Kanto's own 21 and 22: an interleaved region would split the block
            a["region"] = "hoenn"
            b["region"] = "johto"
        data = copy.deepcopy(CATALOG)
        swap(data)
        self.assertTrue([e for e in G.validate(data) if "fill order" in e])
        data = copy.deepcopy(CATALOG)
        data["haunts"][5]["region"] = "johto"        # Johto inside Kanto's block
        self.assertTrue([e for e in G.validate(data) if "fill order" in e])
        data = copy.deepcopy(CATALOG)
        data["haunts"][-1]["region"] = "alola"       # a block of its own at the end is fine
        self.assertFalse([e for e in G.validate(data) if "fill order" in e])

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
                         {"dojo_back_room", "victory_road", "cerulean_cave", "indigo_plateau", "league_plaza",
                          "mt_silver", "hoenn_victory_road", "battle_frontier"})
        self.assertTrue(all(h["eliteTR"] in ((None, 120) if h["region"] == "johto" else (None, 80))
                            for h in CATALOG["haunts"]))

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
        # (0, 0) of Route 1 is a tree.
        self.assertTrue(errors_with(lambda h: h["stand"].update(x=0, y=0), maps=True))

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

    def test_a_pair_never_stands_on_a_background_event(self):
        # Cherrygrove City's hidden item at (26, 12) is open ground: a trainer standing on it would hide it.
        errors = errors_with(lambda h: (h["stand"].update(x=26, y=12), h.pop("buddy"), h.pop("buddyDerived")),
                             "cherrygrove_city", maps=True)
        self.assertTrue(any("stand (26, 12) has a background event on it" in e for e in errors), errors)

    def test_a_pair_never_cuts_off_the_maps_events(self):
        # The Burned Tower's (23, 8) and (22, 8) are the hall's only way to the east passage: with the pair standing
        # there, the fire-breather at (14, 4) and the ETHER at (3, 7) are no longer reached from the door.
        errors = errors_with(lambda h: (h["stand"].update(x=23, y=8), h["buddy"].update(x=22, y=8),
                                        h.pop("buddyDerived")), "burned_tower", maps=True)
        self.assertTrue(any("cuts off object 4 at (14, 4), object 14 at (3, 7)" in e for e in errors), errors)
        # One row up the hall's south row stays open, and nothing is cut off.
        self.assertEqual(errors_with(lambda h: None, "burned_tower", maps=True), [])

    def test_a_sign_is_read_only_from_the_side_it_faces(self):
        # The Game Corner's slot machine at (2, 9) is played only facing east, from (1, 9): a buddy there closes it,
        # though the tiles north and south of the machine are still reached.
        errors = errors_with(lambda h: (h["buddy"].update(x=1, y=9), h.pop("buddyDerived")),
                             "mauville_game_corner", maps=True)
        self.assertTrue(any("cuts off sign event at (2, 9)" in e for e in errors), errors)

    def test_a_pair_never_cuts_off_its_own_lost_spot(self):
        # A lost spot on the buddy's tile is searched by no one: facing it meets the buddy.
        errors = errors_with(lambda h: h["quest"]["spots"][0].update(x=0, y=10), "mauville_game_corner", maps=True)
        self.assertTrue(any("cuts off lost spot 0 at (0, 10)" in e for e in errors), errors)

    def test_a_pair_never_closes_the_way_between_a_maps_edges(self):
        # Route 101 has no warps; (10, 17) and (11, 17) are its only way between the north edge (Oldale) and the
        # south edge (Littleroot). Every event is still reached from one edge or the other, so only the split
        # check sees it. One row up the path is wider, and the pair passes.
        route = "MAP_ROUTE101"

        def pair(x, y):
            def change(h):
                h["maps"] = [route]
                h["stand"] = {"map": route, "x": x, "y": y}
                h["buddy"] = {"map": route, "x": x + 1, "y": y}
                h.pop("buddyDerived")
            return [e for e in errors_with(change, maps=True) if "pair at" in e]
        self.assertTrue(any("closes the only way between the map's entrances" in e for e in pair(10, 17)))
        self.assertEqual(pair(10, 16), [])

    def test_events_are_met_as_the_engine_meets_them(self):
        obj = {"x": 5, "y": 5, "elevation": 3}
        # An object is faced from beside it at a matching elevation: equal, or either 0.
        self.assertTrue(G.event_met("object", obj, {(5, 6, 3)}))
        self.assertTrue(G.event_met("object", obj, {(5, 6, 0)}))
        self.assertTrue(G.event_met("object", dict(obj, elevation=0), {(5, 6, 4)}))
        self.assertFalse(G.event_met("object", obj, {(5, 6, 4)}))
        # Two tiles off, only across a counter.
        self.assertFalse(G.event_met("object", obj, {(5, 7, 3)}))
        self.assertTrue(G.event_met("object", obj, {(5, 7, 3)}, counter_at=lambda x, y: (x, y) == (5, 6)))
        # A sign facing north is read from south of it only.
        sign = {"x": 5, "y": 5, "elevation": 0, "facing": "BG_EVENT_PLAYER_FACING_NORTH"}
        self.assertTrue(G.event_met("sign", sign, {(5, 6, 3)}))
        self.assertFalse(G.event_met("sign", sign, {(5, 4, 3), (4, 5, 3), (6, 5, 3)}))
        # A background event at elevation 3 is met at 3 only: just the event's own 0 matches every elevation.
        item = {"x": 5, "y": 5, "elevation": 3}
        self.assertTrue(G.event_met("bg", item, {(4, 5, 3)}))
        self.assertFalse(G.event_met("bg", item, {(5, 6, 0)}))
        # A hidden item or a lost spot under the pair is met by no one; a spot is faced at any elevation.
        self.assertFalse(G.event_met("bg", item, {(4, 5, 3)}, blocked={(5, 5)}))
        self.assertTrue(G.event_met("spot", {"x": 5, "y": 5}, {(4, 5, 7)}))
        self.assertFalse(G.event_met("spot", {"x": 5, "y": 5}, {(4, 5, 7)}, blocked={(5, 5)}))
        # A trigger is stepped on.
        self.assertTrue(G.event_met("trigger", {"x": 5, "y": 5, "elevation": 0}, {(5, 5, 3)}))
        self.assertFalse(G.event_met("trigger", {"x": 5, "y": 5, "elevation": 0}, {(5, 6, 3)}))

    def test_a_buddy_never_stands_on_a_warp(self):
        # Rock Tunnel B1F's warp at (17, 2), beside a standing tile moved next to it.
        self.assertTrue(errors_with(lambda h: (h["stand"].update(x=18, y=2), h["buddy"].update(x=17, y=2),
                                               h.pop("buddyDerived")), "rock_tunnel", maps=True))

    def test_tiles_must_hold_in_every_layout_the_map_can_load(self):
        # Shoal Cave's entrance room loads its high-tide layout through setmaplayoutindex; (12, 12) is dry in the
        # low-tide layout the header names and not in the high-tide one.
        shoal = "MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM"

        def stand(x, y):
            def change(h):
                h["maps"] = [shoal]
                h["stand"] = {"map": shoal, "x": x, "y": y}
                h.pop("buddy"), h.pop("buddyDerived")
            return [e for e in errors_with(change, maps=True) if "stand (" in e]
        self.assertTrue([e for e in stand(12, 12) if "in layout LAYOUT_SHOAL_CAVE_HIGH_TIDE_ENTRANCE_ROOM" in e])
        self.assertEqual(stand(20, 29), [])      # dry in both

        def spot(x, y):
            def change(h):
                h["maps"] = [shoal]
                h["stand"] = {"map": shoal, "x": 20, "y": 29}
                h["quest"] = {"type": "lost_something", "hint": "", "spots": [
                    {"map": shoal, "x": 20, "y": 28, "hint": "by the rock"}, {"map": shoal, "x": x, "y": y, "hint": "by the pool"}]}
                h.pop("buddy"), h.pop("buddyDerived")
            return [e for e in errors_with(change, maps=True) if "lost spot" in e]
        self.assertTrue([e for e in spot(12, 12) if "in layout LAYOUT_SHOAL_CAVE_HIGH_TIDE_ENTRANCE_ROOM" in e])
        self.assertEqual(spot(20, 27), [])

    def test_tiles_a_map_edits_with_setmetatile_are_refused(self):
        # Burned Tower 1F's scripts open a hole at (16, 12).
        tower = "MAP_BURNED_TOWER_1F_HNS"

        def problems(x, y, lost=False):
            def change(h):
                h["maps"] = [tower]
                h["stand"] = {"map": tower, "x": 16 if lost else x, "y": 13 if lost else y}
                h.pop("buddy"), h.pop("buddyDerived")
                if lost:
                    h["quest"] = {"type": "lost_something", "spots": [
                        {"map": tower, "x": x, "y": y, "hint": "by the hole"}, {"map": tower, "x": 16, "y": 14, "hint": "by the wall"}]}
            return [e for e in errors_with(change, maps=True) if "setmetatile" in e]
        self.assertTrue(problems(16, 12))
        self.assertTrue(problems(16, 12, lost=True))
        self.assertEqual(problems(16, 13), [])

    def test_a_standing_tile_among_too_many_objects_is_crowded(self):
        # Slateport's market: 16 live templates within the spawn window of (29, 20); 10 around (33, 33).
        slateport = "MAP_SLATEPORT_CITY"

        def crowded(x, y):
            def change(h):
                h["maps"] = [slateport]
                h["stand"] = {"map": slateport, "x": x, "y": y}
                h.pop("buddy"), h.pop("buddyDerived")
            return [e for e in errors_with(change, maps=True) if "live objects" in e]
        self.assertTrue(crowded(29, 20))
        self.assertEqual(G.crowd([{"x": 0, "y": 0, "gfx": "OBJ_EVENT_GFX_BOY_1", "flag": "0"}] * 11, (0, 0)), 11)
        self.assertEqual(crowded(33, 33), [])

    def test_crowd_counts_live_templates_in_the_spawn_window(self):
        def o(x, y, gfx="OBJ_EVENT_GFX_BOY_1", flag="0"):
            return {"x": x, "y": y, "gfx": gfx, "flag": flag}
        stand = (20, 20)
        # The window is x-9..x+10 by y-7..y+9: its corners count, the tiles past them don't.
        edge = [o(11, 13), o(30, 13), o(11, 29), o(30, 29)]
        self.assertEqual(G.crowd(edge, stand), 4)
        self.assertEqual(G.crowd([o(10, 20), o(31, 20), o(20, 12), o(20, 30)], stand), 0)
        # A retired template and a light sprite take no slot; a flag-hidden one still counts.
        self.assertEqual(G.crowd([o(20, 21, flag="FLAG_WAYFARER_RETIRED_OBJECT"),
                                  o(20, 22, "OBJ_EVENT_GFX_LIGHT_SPRITE"), o(20, 23, flag="FLAG_HIDE_X")], stand), 1)
        self.assertEqual(G.MAX_CROWD, 10)

    def test_every_way_out_of_a_walk_is_an_exit(self):
        self.assertTrue(errors_with(lambda h: h["quest"].update(wrongExits=[]), "digletts_cave", maps=True))

    def test_catch_species_lives_on_the_haunts_land_table(self):
        self.assertTrue(errors_with(lambda h: h["quest"].update(species="SPECIES_MEWTWO"), "viridian_forest",
                                    maps=True))

    def test_catch_species_must_be_its_slots_whole_range(self):
        # Viridian Forest's land table has a Metapod slot: capped at Metapod, it rolls Caterpie until late.
        problems = errors_with(lambda h: h["quest"].update(species="SPECIES_METAPOD"), "viridian_forest", maps=True)
        self.assertTrue([e for e in problems if "steps down to SPECIES_CATERPIE" in e])
        # Pikachu steps down only to the baby Pichu, which the downward rule never enters.
        self.assertNotIn("SPECIES_PIKACHU", G.steps_down())

    def test_obstacle_objects_are_walls_to_the_flood(self):
        # Fortree's Kecleon at (25, 8) walls the Gym's pocket off from both town edges: (19, 11) reaches only the
        # Gym door, and the Gym is a dead end, so it is reached from nowhere. (19, 4) reaches the edges.
        fortree = "MAP_FORTREE_CITY"

        def stand(x, y):
            def change(h):
                h["maps"] = [fortree]
                h["stand"] = {"map": fortree, "x": x, "y": y}
                h.pop("buddy"), h.pop("buddyDerived")
            return [e for e in errors_with(change, maps=True) if "stand (" in e]
        self.assertTrue(stand(19, 11))
        self.assertEqual(stand(19, 4), [])
        self.assertTrue(G.OBSTACLE_GFX.match("OBJ_EVENT_GFX_KECLEON"))
        self.assertTrue(G.OBSTACLE_GFX.match("OBJ_EVENT_GFX_PUSHABLE_BOULDER_HNS"))
        self.assertFalse(G.OBSTACLE_GFX.match("OBJ_EVENT_GFX_KECLEON_DOLL"))

    def test_a_surf_landing_from_a_connected_maps_water_reaches_the_shore(self):
        # Treasure Beach has no warps, and its only edge (north, to One Island) is water: the sand is reached by
        # surfing in and landing.
        beach = "MAP_ONE_ISLAND_TREASURE_BEACH"

        def stand(x, y):
            def change(h):
                h["maps"] = [beach]
                h["stand"] = {"map": beach, "x": x, "y": y}
                h.pop("buddy"), h.pop("buddyDerived")
            return [e for e in errors_with(change, maps=True) if "stand (" in e]
        self.assertEqual(stand(10, 22), [])

    def test_surf_landings_cross_plain_water_only(self):
        # A waterfall needs Waterfall and a current carries the player on: both are surfable behaviours, and the
        # landings never cross them.
        sys.path.insert(0, str(TOOL.parent / "wayfarer_world"))
        import maps as world_maps  # noqa: E402
        world = world_maps.World(ROOT, only={"Route104"})
        for name in G.NOT_PLAIN_SURF:
            with self.subTest(behaviour=name):
                self.assertIn(world.consts.mb[name], world.consts.surfable)

    def test_wanted_needs_local_species_of_any_method(self):
        def wanted(h):
            h["quest"] = {"type": "wanted"}
        # The Pewter Museum has no wild table; the Cinnabar shore has surfing and fishing tables only.
        self.assertTrue([e for e in errors_with(wanted, "pewter_museum", maps=True) if "Wanted" in e])
        self.assertFalse([e for e in errors_with(wanted, "cinnabar_shore", maps=True) if "Wanted" in e])


if __name__ == "__main__":
    unittest.main()
