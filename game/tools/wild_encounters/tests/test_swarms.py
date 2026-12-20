"""Daily swarm lists: the shipped data is sound and the checker catches each broken rule."""
from pathlib import Path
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

    def test_each_rule_is_enforced(self):
        for region, pair, message in (
            ("Kanto", ["MAP_ROUTE1_HNS", "PIDGEOT"], "already lives there"),
            ("Kanto", ["MAP_ROUTE29_HNS", "TANGELA"], "the map is in Johto"),
            ("Kanto", ["MAP_PALLET_TOWN_HNS", "TANGELA"], "no land table"),
            ("Kanto", ["MAP_ROUTE1_HNS", "KANGASKHAN"], "isn't allowed in Road"),
            ("Kanto", ["MAP_ROUTE1_HNS", "ARCANINE"], "non-level evolution"),
            ("Kanto", ["MAP_ROUTE1_HNS", "DODRIO"], "listed twice"),
            ("Kanto", ["MAP_ROUTE1_HNS", "NOT_A_MON"], "unknown species"),
        ):
            with self.subTest(pair=pair):
                self.assertTrue(any(message in error for error in self.errors_with(region, pair)), self.errors_with(region, pair))


if __name__ == "__main__":
    unittest.main()
