"""Giovanni after his finale: a drifter (frlg-kanto-viridian-finale.md, Victory, reward, and departure).

Two guards over the offline sim:

- **Flag clear, nothing changes.** The sim core built with WORLD_SIM_NO_DEPARTURE (every departure path compiled out)
  and the live one run the same scenarios with no --departed. Every record, heartbeat by heartbeat and byte by byte,
  must come out identical, so departure touches nobody until the flag is set.
- **Departed, a drifter.** With --departed, Giovanni never takes a home step, never holds the Viridian Gym, and never
  stops or heads anywhere in Viridian City; with Blue seated too, only Blue goes home to the Gym.
"""

import os
import subprocess
import tempfile
import unittest
from pathlib import Path

import report

GIOVANNI, BLUE = "8", "9"  # NOTABLE_TRAINER_*
SIMULATED = ("rec ", "beat ", "occ ", "skip ", "valid ", "raw ")
DEST_HOME = 2
DWELLING = 1
DEPARTED_BIT = 30  # the record's second word: arrival 3, crossing 8, step 2, activity 4, dwell 6, lifeEvent 2,
                   # lifeSteps 2, stayBits 2, seated 1, then departed
SCENARIOS = [
    ["--heartbeats", "1500"],
    ["--heartbeats", "1500", "--wp", "120", "--badges", "255,255,255"],
    ["--heartbeats", "1500", "--wp", "40", "--badges", "127,0,0"],
    # The player walking Pallet, Route 1, Viridian and Pewter (map numbers, as sim_report takes them).
    ["--heartbeats", "1000", "--wp", "90", "--badges", "255,255,0", "--path", "32,31,41,32,33"],
    # Giovanni in an accepted lineup, resolved; and preparing for one. Blue seated.
    ["--heartbeats", "800", "--wp", "150", "--badges", "255,255,255", "--lineup", "8,14,23,24",
     "--resolve-at", "300", "--resolve-won", "1"],
    ["--heartbeats", "800", "--wp", "150", "--badges", "255,255,255", "--provisional", "8,1,38", "--seated", "9"],
]


def build(binary, *defines):
    cc = os.environ.get("HOSTCC", "cc")
    flags = ["-std=gnu11", "-DPOKEMON_WAYFARER", "-iquote", str(report.GAME / "include"),
             "-iquote", str(report.GAME / "src")] + [f"-D{define}" for define in defines]
    sources = [report.HERE / "sim_report.c", report.GAME / "src/wayfarer_world_sim.c",
               report.GAME / "src/wayfarer_world_data.c"]
    subprocess.run([cc, "-O2", "-Wall", "-Werror"] + flags + ["-o", str(binary)] + [str(s) for s in sources],
                   check=True)


def run(binary, args):
    return subprocess.run([str(binary)] + args, check=True, capture_output=True, text=True).stdout


def lines(output, prefixes):
    return [line for line in output.splitlines() if line.startswith(prefixes)]


def viridian_maps():
    return {num for num, name in report.map_names().items() if name.startswith("MAP_VIRIDIAN_CITY")}


def slot_of(output, character):
    return next(line.split()[1] for line in lines(output, ("trainer ",)) if line.split()[2] == character)


class DepartureTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not report.TABLES.exists():
            raise unittest.SkipTest(f"{report.TABLES} is missing: build the Wayfarer ROM first")
        cls.tmp = tempfile.TemporaryDirectory()
        directory = Path(cls.tmp.name)
        cls.live = directory / "sim_report"
        build(cls.live)
        cls.before = directory / "sim_report_no_departure"
        build(cls.before, "WORLD_SIM_NO_DEPARTURE")

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_flag_clear_matches_the_sim_without_departure(self):
        for args in SCENARIOS:
            with self.subTest(args=" ".join(args)):
                live, before = lines(run(self.live, args), SIMULATED), lines(run(self.before, args), SIMULATED)
                self.assertTrue(any(line.startswith("raw ") for line in live))
                self.assertEqual(live, before)

    def departed(self, args):
        output = run(self.live, args)
        self.assertEqual([line for line in lines(output, ("valid ",)) if not line.endswith(" 1")], [])
        return output, slot_of(output, GIOVANNI)

    def test_departed_never_home_never_in_viridian(self):
        viridian = viridian_maps()
        self.assertGreaterEqual(len(viridian), 5)
        for args in SCENARIOS:
            with self.subTest(args=" ".join(args)):
                output, slot = self.departed(args + ["--departed", GIOVANNI])
                activities = set()
                for line in lines(output, ("raw ",)):
                    hb, s, _, word1 = line.split()[1:]
                    if s == slot:
                        self.assertTrue(int(word1) >> DEPARTED_BIT & 1, line)
                for line in lines(output, ("rec ",)):
                    hb, s, node, map_, state, dest_kind, dest_id, dest_map, activity = line.split()[1:10]
                    if s != slot:
                        continue
                    self.assertNotEqual(int(dest_kind), DEST_HOME, line)
                    if int(dest_kind) != 0:
                        self.assertNotIn(int(dest_map), viridian, line)
                    if int(state) == DWELLING:
                        self.assertNotIn(int(map_), viridian, line)
                        activities.add(int(activity))
                self.assertTrue(activities, args)

    def test_with_blue_seated_only_blue_goes_home_to_the_gym(self):
        output, giovanni = self.departed(["--heartbeats", "1500", "--wp", "150", "--badges", "255,255,255",
                                          "--departed", GIOVANNI, "--seated", BLUE])
        blue = slot_of(output, BLUE)
        gym = next(num for num, name in report.map_names().items() if name == "MAP_VIRIDIAN_CITY_GYM")
        # rec: heartbeat, slot, node, map, state, destKind, destId, destMap, ...
        home = {line.split()[2] for line in lines(output, ("rec ",))
                if int(line.split()[6]) == DEST_HOME and int(line.split()[8]) == gym}
        self.assertEqual(home, {blue})


if __name__ == "__main__":
    unittest.main()
