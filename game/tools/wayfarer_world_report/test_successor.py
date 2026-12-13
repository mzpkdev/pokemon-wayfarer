"""A successor's row changes nothing until they are seated (gym-leader-rematches.md, Viridian).

Blue's routines row names Giovanni's Gym for him, and one helper (WorldSim_HoldsGym) is the only way the
simulation reaches it. The no-successor build compiles that helper as it was before successors existed. With Blue
unseated, every record of every trainer, heartbeat by heartbeat, must come out byte-identical to it.
"""

import os
import subprocess
import tempfile
import unittest
from pathlib import Path

import report

BLUE = "9"  # NOTABLE_TRAINER_BLUE
SCENARIOS = [
    ["--heartbeats", "1500"],
    ["--heartbeats", "1500", "--wp", "120", "--badges", "255,255,255"],
    ["--heartbeats", "1500", "--wp", "40", "--badges", "127,0,0"],
    # The player walking Pallet, Route 1, Viridian and Pewter (map numbers, as sim_report takes them).
    ["--heartbeats", "1000", "--wp", "90", "--badges", "255,255,0", "--path", "32,31,41,32,33"],
    # Blue in an accepted lineup, resolved; and preparing for one.
    ["--heartbeats", "800", "--wp", "150", "--badges", "255,255,255", "--lineup", "9,14,23,24",
     "--resolve-at", "300", "--resolve-won", "1"],
    ["--heartbeats", "800", "--wp", "150", "--badges", "255,255,255", "--provisional", "9,1,38", "--rising", "9,8"],
]


def build(binary, *defines):
    if not report.TABLES.exists():
        raise unittest.SkipTest(f"{report.TABLES} is missing: build the Wayfarer ROM first")
    cc = os.environ.get("HOSTCC", "cc")
    flags = ["-std=gnu11", "-DPOKEMON_WAYFARER", "-iquote", str(report.GAME / "include"),
             "-iquote", str(report.GAME / "src")] + ["-D" + d for d in defines]
    subprocess.run([cc, "-O2", "-Wall"] + flags + ["-o", str(binary)] + [str(s) for s in report.SOURCES], check=True)


def run(binary, args):
    return subprocess.run([str(binary)] + args, check=True, capture_output=True, text=True).stdout


class SuccessorTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        cls.live = Path(cls.tmp.name) / "sim_report"
        cls.before = Path(cls.tmp.name) / "sim_report_no_successors"
        build(cls.live)
        build(cls.before, "WORLD_SIM_NO_SUCCESSORS")

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_unseated_successor_matches_the_world_before_successors(self):
        for args in SCENARIOS:
            with self.subTest(args=" ".join(args)):
                live, before = run(self.live, args), run(self.before, args)
                self.assertIn("\nrec ", live)
                self.assertEqual(live, before)

    def test_seated_successor_takes_the_gym(self):
        # The guard above would pass vacuously if seating changed nothing.
        args = ["--heartbeats", "800", "--wp", "150", "--badges", "255,255,255"]
        self.assertNotEqual(run(self.live, args + ["--seated", BLUE]), run(self.before, args))
        seated = run(self.live, args + ["--seated", BLUE])
        self.assertNotIn("\nvalid 0 0", seated)
        self.assertFalse([line for line in seated.splitlines() if line.startswith("valid ") and line != "valid 0 1"])


if __name__ == "__main__":
    unittest.main()
