"""Daily swarm lists: the shipped data is sound and the checker catches each broken rule."""
from pathlib import Path
import re
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "v2"))
import swarms  # noqa: E402
import v2_emit  # noqa: E402


class SwarmTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = v2_emit._json(swarms.DATA)

    def errors_with(self, region, pair):
        data = {name: list(pairs) for name, pairs in self.data.items()}
        data[region] = data[region] + [pair]
        return swarms.check(data)

    def test_shipped_lists_are_sound(self):
        self.assertEqual(swarms.check(self.data), [])

    def test_every_swarm_is_a_visitor_or_a_local_rarity(self):
        _, tables, meta = v2_emit.load()
        lines = v2_emit.Lines(v2_emit._json(v2_emit.DATA_DIR / "species.json"))
        every, _ = swarms.line_shares(tables, meta, lines)
        visitors = sum(swarms.family(lines, cap) not in every[region] for region, pairs in self.data.items() for _, cap in pairs)
        total = sum(len(pairs) for pairs in self.data.values())
        # About two in three swarms are visitors (the daily swarms spec, "The lists").
        self.assertGreaterEqual(visitors * 100 / total, 60)
        self.assertLessEqual(visitors * 100 / total, 75)

    def test_slot_weights_are_the_engines(self):
        source = (v2_emit.ROOT / "src/wild_encounter.c").read_text(encoding="utf-8")
        for name, weights in (("Land", swarms.LAND_WEIGHTS), ("Water", swarms.WATER_WEIGHTS), ("Rock", swarms.ROCK_WEIGHTS)):
            body = re.search(r"sWildEncounter" + name + r"Weights\[\w+\] =\s*\{([^}]*)\}", source).group(1)
            self.assertEqual(tuple(int(n) for n in re.findall(r"\d+", body)), weights, name)
        self.assertEqual(len(swarms.slot_weights()["fish"]), 3)
        self.assertTrue(all(len(rod) == 10 for rod in swarms.slot_weights()["fish"]))

    def test_a_baby_counts_for_its_line(self):
        lines = v2_emit.Lines(v2_emit._json(v2_emit.DATA_DIR / "species.json"))
        self.assertEqual(swarms.family(lines, "MIME_JR"), swarms.family(lines, "MR_MIME"))
        self.assertEqual(swarms.family(lines, "TOGEPI"), swarms.family(lines, "TOGEKISS"))

    def test_a_safari_zone_counts_for_its_region(self):
        _, _, meta = v2_emit.load()
        self.assertEqual(swarms.region_of("MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS", meta), "Kanto")
        self.assertEqual(swarms.region_of("MAP_SAFARI_ZONE_NORTH", meta), "Hoenn")
        self.assertEqual(swarms.region_of("MAP_NATIONAL_PARK_BUG_CONTEST_HNS:TUESDAY", meta), "Johto")

    def test_each_rule_is_enforced(self):
        for region, pair, message in (
            ("Kanto", ["MAP_ROUTE1_HNS", "PIDGEOT"], "already lives there"),
            ("Kanto", ["MAP_ROUTE29_HNS", "TANGELA"], "the map is in Johto"),
            ("Kanto", ["MAP_PALLET_TOWN_HNS", "TANGELA"], "no land table"),
            ("Kanto", ["MAP_ROUTE1_HNS", "KANGASKHAN"], "isn't allowed in Road"),
            ("Kanto", ["MAP_ROUTE1_HNS", "ARCANINE"], "non-level evolution"),
            ("Kanto", ["MAP_ROUTE1_HNS", "LINOONE"], "listed twice"),
            ("Kanto", ["MAP_ROUTE1_HNS", "DODRIO"], "too common to swarm there"),
            ("Sinjoh", ["MAP_ROUTE50_HNS", "ABSOL"], "a visitor can't be a prowler"),
            ("Kanto", ["MAP_ROUTE1_HNS", "EMOLGA"], "a visitor must be common at home"),
            ("Johto", ["MAP_ROUTE29_HNS", "SPRITZEE"], "too common to swarm there"),
            ("Sevii", ["MAP_ONE_ISLAND_KINDLE_ROAD", "SPRITZEE"], "a visitor must be common at home"),
            ("Sevii", ["MAP_ONE_ISLAND_TREASURE_BEACH", "PYUKUMUKU"], "too common to swarm there"),
            ("Kanto", ["MAP_ROUTE1_HNS", "NOT_A_MON"], "unknown species"),
        ):
            with self.subTest(pair=pair):
                self.assertTrue(any(message in error for error in self.errors_with(region, pair)), self.errors_with(region, pair))


if __name__ == "__main__":
    unittest.main()
