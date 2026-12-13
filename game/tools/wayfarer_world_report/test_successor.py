"""A successor's row changes nothing until they are seated (frlg-kanto-viridian-finale.md, Blue succeeds Giovanni).

Blue's routines row names Giovanni's Gym for him ("succeeds"). The guard builds the offline sim twice: on the tables
as generated, and on tables generated from the same routines without "succeeds", the world as it was before
successors. With Blue unseated, every trainer's record, heartbeat by heartbeat, must come out byte-identical. So any
reader of his new Gym fields that skips the seat check shows up here.
"""

import json
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

import report

sys.path.insert(0, str(report.GAME / "tools/wayfarer_world"))
import generate  # noqa: E402
import maps  # noqa: E402

BLUE = "9"  # NOTABLE_TRAINER_BLUE
ROUTINES = report.GAME / "tools/wayfarer_world/routines.json"
# The table dump (node, spot, trainer, tables lines) differs by construction; the simulation's lines must not.
SIMULATED = ("rec ", "beat ", "occ ", "skip ", "valid ")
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


def build(binary, data_source):
    cc = os.environ.get("HOSTCC", "cc")
    flags = ["-std=gnu11", "-DPOKEMON_WAYFARER", "-iquote", str(report.GAME / "include"),
             "-iquote", str(report.GAME / "src")]
    sources = [report.HERE / "sim_report.c", report.GAME / "src/wayfarer_world_sim.c", data_source]
    subprocess.run([cc, "-O2", "-Wall"] + flags + ["-o", str(binary)] + [str(s) for s in sources], check=True)


def data_without_successors(directory):
    """wayfarer_world_data.c beside tables generated without "succeeds": a file's own directory comes first for
    #include "data/wayfarer_world/tables.h", so the build's tables never reach this copy."""
    routines = json.loads(ROUTINES.read_text())
    for trainer in routines["trainers"]:
        trainer.pop("succeeds", None)
    path = directory / "routines.json"
    directory.mkdir(parents=True)
    path.write_text(json.dumps(routines))
    _, _, text, _ = generate.generate(maps.DEFAULT_ROOT, routines_path=path)
    (directory / "data/wayfarer_world").mkdir(parents=True)
    (directory / "data/wayfarer_world/tables.h").write_text(text)
    source = directory / "wayfarer_world_data.c"
    shutil.copy(report.GAME / "src/wayfarer_world_data.c", source)
    return source


def run(binary, args):
    return subprocess.run([str(binary)] + args, check=True, capture_output=True, text=True).stdout


def lines(output, prefixes):
    return [line for line in output.splitlines() if line.startswith(prefixes)]


class SuccessorTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not report.TABLES.exists():
            raise unittest.SkipTest(f"{report.TABLES} is missing: build the Wayfarer ROM first")
        cls.tmp = tempfile.TemporaryDirectory()
        directory = Path(cls.tmp.name)
        cls.live = directory / "sim_report"
        cls.before = directory / "sim_report_before"
        build(cls.live, report.GAME / "src/wayfarer_world_data.c")
        build(cls.before, data_without_successors(directory / "before"))

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_the_before_tables_lack_only_the_successor_row(self):
        # Otherwise the guard below would compare a world with itself.
        live = lines(run(self.live, ["--heartbeats", "1"]), ("trainer ",))
        before = lines(run(self.before, ["--heartbeats", "1"]), ("trainer ",))
        self.assertEqual(len(live), len(before))
        self.assertEqual([a.split()[2] for a, b in zip(live, before) if a != b], [BLUE])  # slot, character, ...

    def test_unseated_successor_matches_the_world_before_successors(self):
        for args in SCENARIOS:
            with self.subTest(args=" ".join(args)):
                live, before = lines(run(self.live, args), SIMULATED), lines(run(self.before, args), SIMULATED)
                self.assertTrue(any(line.startswith("rec ") for line in live))
                self.assertEqual(live, before)

    def test_seated_successor_takes_the_gym(self):
        # Seating changes the world, and every heartbeat stays valid.
        args = ["--heartbeats", "800", "--wp", "150", "--badges", "255,255,255"]
        seated = run(self.live, args + ["--seated", BLUE])
        self.assertNotEqual(lines(seated, SIMULATED), lines(run(self.before, args), SIMULATED))
        self.assertEqual([line for line in lines(seated, ("valid ",)) if line != "valid 0 1"], [])


if __name__ == "__main__":
    unittest.main()
