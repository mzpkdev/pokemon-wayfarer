"""Host mirror of haunt placement (the notable-haunts spec, "Placement").

The same rules as src/notable_haunts_placement.c, over the same catalogs: Hash32 (wayfarer_daily_slots.c), the
TR growth curves and EvaluateTrainerScaler's rounding (notable_trainers.c, trainer_scaler.c), and the haunt and
trainer catalogs. The game's mechanics tests check the C against fixtures taken from the spec's worked examples;
this mirror reproduces the spec's day-by-day draws and its open rates and draw shares (`--report`).

A world state the mirror can't read from a save is passed in: which badges are held, which story flags are set.
"""

import argparse
import json
import math
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import generate as catalog  # noqa: E402  (the haunt catalog's generator: hometowns and next door)
ROOT = HERE.parents[1]
HAUNTS = HERE / "catalog.json"
TRAINERS = ROOT / "tools/notable_trainers/catalog.json"

MASK = 0xFFFFFFFF
# enum DailyRollKind (include/wayfarer_daily_slots.h): the haunt draws' kind, after the phone kinds.
DAILY_ROLL_HAUNT = 9

# Placeholders the spec names.
REACH_BAND = 30
HANDICAP_MARGIN = 40
HANDICAP_BAND = 70
MOMENTUM_WINDOW = 20
MOMENTUM_RISE = 5
MIN_SCORE = 2
OPEN_SHARE = 6
REGIONS = ("kanto", "johto", "hoenn", "islands")   # fill order; Sevii and Alola open as one group

STYLE_ACTIVITIES = {
    "gambler": {"gamble"}, "bomber": {"study"}, "sweeper": {"train"}, "field_marshal": {"study", "sightsee"},
    "hexer": {"lie_low"}, "turtle": {"relax"}, "brawler": {"train"}, "tactician": {"study"},
}
MOMENTUM_ACTIVITIES = {"rising": {"train"}, "settled": {"relax", "sightsee"}}

CURVES = {
    "steady": [(0, 0), (40, 25), (80, 50), (120, 75), (160, 100)],
    "prodigy": [(0, 0), (40, 50), (80, 80), (120, 95), (160, 100)],
    "sleeper": [(0, 0), (40, 10), (80, 25), (120, 55), (160, 100)],
    "veteran": [(0, 0), (40, 60), (80, 100), (120, 100), (160, 100)],
    "rival": [(0, 0), (20, 15), (40, 29), (80, 53), (120, 76), (160, 100)],
    "legend": [(0, 0), (160, 0)],
    "star": [(0, 0), (40, 10), (80, 50), (120, 90), (160, 100)],
    "comeback": [(0, 0), (40, 45), (80, 50), (120, 55), (160, 100)],
    "burst": [(0, 0), (40, 25), (80, 50), (120, 75), (160, 100)],
}
STEPPED = {"burst"}

# Each region's badges in story order, for the worked examples' badge counts. Alola has no Gym badges.
BADGE_ORDERS = {
    "kanto": ("brock", "misty", "lt-surge", "erika", "janine", "sabrina", "blaine", "giovanni"),
    "johto": ("falkner", "bugsy", "whitney", "morty", "chuck", "jasmine", "pryce", "clair"),
    "hoenn": ("roxanne", "brawly", "wattson", "flannery", "norman", "winona", "tate-liza", "juan"),
}
KANTO_BADGE_ORDER = BADGE_ORDERS["kanto"]
# How a badge count reads: "start", that many badges in the start region's order alone (a player who has only
# played it); "each", that many in every region's order at once (a player who has travelled; the roadmap's "Who's
# likely" tables for Johto and Hoenn). Past eight a region holds all eight; world progress still counts every badge.
BADGE_MODES = ("start", "each")


def rotr(v, bits):
    return ((v >> bits) | (v << (32 - bits))) & MASK


def mix_in(h, k):
    k = (k * 0xCC9E2D51) & MASK
    k = rotr(k, 17)
    k = (k * 0x1B873593) & MASK
    h ^= k
    h = rotr(h, 19)
    return (h * 5 + 0xE6546B64) & MASK


def hash32(seed, day, kind, a, b):
    h = seed & MASK
    for v in (day, kind, a, b):
        h = mix_in(h, v & MASK)
    h ^= h >> 16
    h = (h * 0x85EBCA6B) & MASK
    h ^= h >> 13
    h = (h * 0xC2B2AE35) & MASK
    h ^= h >> 16
    return h


def evaluate(anchors, rating, step=False):
    """EvaluateTrainerScaler: piecewise linear, rounded half up, or a step."""
    for (tr0, v0), (tr1, v1) in zip(anchors, anchors[1:]):
        if rating < tr1:
            if step:
                return v0
            width = tr1 - tr0
            return v0 + (2 * (rating - tr0) * (v1 - v0) + width) // (2 * width)
    return anchors[-1][1]


def trainer_tr(t, wp):
    fraction = evaluate(CURVES[t["archetype"]], wp, t["archetype"] in STEPPED)
    return t["startTR"] + ((t["peakTR"] - t["startTR"]) * fraction + 50) // 100


def momentum(t, wp):
    recent = trainer_tr(t, wp) - trainer_tr(t, max(0, wp - MOMENTUM_WINDOW))
    return "rising" if recent >= MOMENTUM_RISE else "settled"


def species_types():
    """SPECIES_* -> its types, from the species info (P_UPDATED_TYPES at its latest: an #if's first branch)."""
    out = {}
    macros = {}
    for path in sorted((ROOT / "src/data/pokemon/species_info").glob("gen_*_families.h")):
        text = path.read_text()
        # Keep each #if's first branch.
        lines, stack = [], []
        for line in text.splitlines():
            s = line.strip()
            if s.startswith("#if"):
                stack.append(True)
                continue
            if s.startswith("#elif") or s.startswith("#else"):
                stack[-1] = False
                continue
            if s.startswith("#endif"):
                stack.pop()
                continue
            if all(stack):
                lines.append(line)
        text = "\n".join(lines)
        for m in re.finditer(r"#define (\w+_TYPES) \{ ?(TYPE_\w+), ?(TYPE_\w+) ?\}", text):
            macros[m.group(1)] = (m.group(2), m.group(3))
        # A family's one changed type, such as RALTS_FAMILY_TYPE2 (P_UPDATED_TYPES >= GEN_6 ? TYPE_FAIRY : ...):
        # its latest, the first branch.
        for m in re.finditer(r"#define (\w+_TYPE\d) \(P_UPDATED_TYPES >= GEN_\d+ \? (TYPE_\w+) : TYPE_\w+\)", text):
            macros[m.group(1)] = m.group(2)
        for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\n    \},", text, re.S):
            t = re.search(r"\.types = (?:MON_TYPES\(([^)]*)\)|(\w+_TYPES))", m.group(2))
            if not t:
                continue
            if t.group(2):
                types = macros[t.group(2)]
            else:
                types = [macros.get(a.strip(), a.strip()) for a in t.group(1).split(",")]
                assert all(x.startswith("TYPE_") for x in types), (m.group(1), types)
            out[m.group(1)] = {x[len("TYPE_"):].lower() for x in types}
    return out


def symbol(prefix, name):
    return prefix + re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_")


@dataclass
class World:
    """What placement reads beyond day and world progress."""
    badges: set = field(default_factory=set)          # trainer slugs whose badge the player holds
    hidden_gym_leaders: set = field(default_factory=lambda: {"giovanni"})  # leader objects hidden
    flags: set = field(default_factory=set)            # story flags set (FLAG_* names)
    lineup: set = field(default_factory=set)           # the accepted event lineup's slugs
    partner: str = None                                # the resolved Masters partner's slug
    walking: str = None                                # the trainer walking with the player
    native_hoenn_household: bool = False

    @classmethod
    def kanto_badges(cls, count, **kw):
        return cls(badges=set(KANTO_BADGE_ORDER[:count]), **kw)

    @classmethod
    def with_badges(cls, count, mode="start", region="kanto", **kw):
        """`count` badges: in `region`'s order alone ("start"), or in every region's order at once ("each")."""
        if mode not in BADGE_MODES:
            raise ValueError(f"badge mode {mode!r}: expected one of {BADGE_MODES}")
        orders = [BADGE_ORDERS[region]] if mode == "start" else BADGE_ORDERS.values()
        return cls(badges={slug for order in orders for slug in order[:count]}, **kw)


class Placement:
    def __init__(self, next_door=None):
        self.haunts = json.loads(HAUNTS.read_text())["haunts"]
        self.trainers = sorted(json.loads(TRAINERS.read_text())["trainers"], key=lambda t: t["characterId"])
        types = species_types()
        for t in self.trainers:
            aces = [s for s in t["roster"] if s["isAce"]]
            t["_signature"] = types[symbol("SPECIES_", aces[0]["species"])]
            t["_others"] = set().union(*[types[symbol("SPECIES_", s["species"])] for s in aces[1:]])
            t["_region"] = t["homeRegion"].lower()
            t["_hometown"] = catalog.TRAINER_HOMETOWNS.get(t["slug"])
        # haunt slug -> the Gym towns it is next door to
        if next_door is None:
            near = catalog.next_door(ROOT)
            next_door = {h["slug"]: {town for town, maps in near.items() if set(h["maps"]) & maps} for h in self.haunts}
        self.next_door = next_door
        self._badge_stats = {}

    # --- Candidates ---------------------------------------------------------------------------------------------
    def qualifies(self, t, h, wp, world):
        slug = t["slug"]
        # 1. Placeable.
        if slug == "tate-liza" or slug in world.lineup or slug in (world.partner, world.walking):
            return False
        # 2. Region (Sevii counts as Kanto; Alola is nobody's home).
        region = "kanto" if h["region"] == "sevii" else h["region"]
        if t["_region"] != region and not t["traveller"]:
            return False
        # 3. Aloof: only at a remote elite haunt.
        if t["aloof"] and not (h.get("eliteTR") and h["setting"] == "remote"):
            return False
        # 4. Story.
        if not self.story_allows(t, h, world):
            return False
        # 5. Next door to their own Gym.
        town = t["_hometown"]
        if (town and slug not in world.badges and slug not in world.hidden_gym_leaders
                and town in self.next_door.get(h["slug"], ())):
            return False
        # 6. Within reach.
        tr = trainer_tr(t, wp)
        if h["quest"]["type"] == "handicap":
            return wp + HANDICAP_MARGIN <= tr <= wp + HANDICAP_BAND
        return tr <= wp + REACH_BAND

    def story_allows(self, t, h, world):
        slug, maps, near = t["slug"], set(h["maps"]), self.next_door.get(h["slug"], ())
        if slug == "giovanni" and maps & {"MAP_VIRIDIAN_CITY_HNS", "MAP_TOHJO_FALLS_CAVERN_HNS",
                                          "MAP_TOHJO_FALLS_GIOVANNI_ROOM_HNS"}:
            return False
        if slug == "bugsy" and "MAP_ILEX_FOREST_HNS" in maps and slug not in world.badges:
            return False
        if slug == "misty" and "MAP_ROUTE25_HNS" in maps and "FLAG_HIDE_CERULEAN_GYM_TRAINERS" in world.flags:
            return False
        if slug == "whitney" and "goldenrod" in near and "FLAG_ENABLE_RADIO" not in world.flags:
            return False
        if slug == "jasmine" and "olivine" in near and "FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE" in world.flags:
            return False
        if slug == "wattson" and "mauville" in near and "WATTSON_OUTSIDE" in world.flags:
            return False
        if slug == "norman" and world.native_hoenn_household:
            return False
        return True

    # --- Score ---------------------------------------------------------------------------------------------------
    def score(self, t, h, wp):
        themes = set(h["themes"])
        acts = set(h["activities"])
        s = 0
        if t["_signature"] & themes:
            s += 4
        elif t["_others"] & themes:
            s += 2
        if STYLE_ACTIVITIES[t["playStyle"]] & acts:
            s += 2
        if MOMENTUM_ACTIVITIES[momentum(t, wp)] & acts:
            s += 1
        if h.get("hometown") and h["hometown"] == t["_hometown"]:
            s += 3
        return s

    # --- Open haunts and fill ------------------------------------------------------------------------------------
    # i, a haunt's catalog position in the draws: 0-based.
    POSITION_BASE = 0

    def position(self, ih):
        return ih[0] + self.POSITION_BASE

    def active(self, h, wp):
        return not h.get("eliteTR") or wp >= h["eliteTR"]

    def open_haunts(self, day, wp):
        if day <= 1:
            return []
        out = []
        for region in REGIONS:
            members = [(i, h) for i, h in enumerate(self.haunts)
                       if (h["region"] in ("sevii", "alola")) == (region == "islands")
                       and (region == "islands" or h["region"] == region) and self.active(h, wp)]
            k = math.ceil(len(members) / OPEN_SHARE)
            # i: the catalog position, the haunt's number.
            members.sort(key=lambda ih: (hash32(0, day, DAILY_ROLL_HAUNT, self.position(ih), 0), ih[0]))
            out += members[:k]
        return [h for _, h in out]

    def place(self, day, wp, world=None):
        """[(haunt, trainer or None, (r, W) or None)] in fill order."""
        world = world or World()
        placed = set()
        out = []
        for h in self.open_haunts(day, wp):
            pool = []
            for t in self.trainers:
                if t["slug"] in placed or not self.qualifies(t, h, wp, world):
                    continue
                s = self.score(t, h, wp)
                if s >= MIN_SCORE:
                    pool.append((t, s * s))
            total = sum(w for _, w in pool)
            if not total:
                out.append((h, None, None))
                continue
            r = hash32(0, day, DAILY_ROLL_HAUNT, self.position((self.haunts.index(h), h)), 1) % total
            run = 0
            for t, w in pool:
                run += w
                if run > r:
                    break
            placed.add(t["slug"])
            out.append((h, t, (r, total)))
        return out


    # --- The spec's worked-example numbers ---------------------------------------------------------------------
    def badge_stats(self, badges, last_day=3000, mode="start", region="kanto", flags=frozenset()):
        """Per badge count (`mode` and `region` as World.with_badges; Kanto's by default; the story `flags` set;
        no league event, no partner), for each haunt that opens:
        (the share of days 2 to last_day it is open, {who holds it, "(empty)" for no one: their share of its open
        days}). Each badge count is simulated once and kept."""
        key = (badges, last_day, mode, region, frozenset(flags))
        if key not in self._badge_stats:
            wp, world = world_progress(badges), World.with_badges(badges, mode, region, flags=set(flags))
            counts = {}
            for day in range(2, last_day + 1):
                for h, t, _ in self.place(day, wp, world):
                    held = counts.setdefault(h["slug"], {})
                    name = t["name"] if t else "(empty)"
                    held[name] = held.get(name, 0) + 1
            self._badge_stats[key] = {
                slug: (sum(held.values()) / (last_day - 1), {n: c / sum(held.values()) for n, c in held.items()})
                for slug, held in counts.items()}
        return self._badge_stats[key]


_SHARED = None


def shared():
    """One Placement for every caller in a process, so a test run simulates each badge count once."""
    global _SHARED
    if _SHARED is None:
        _SHARED = Placement()
    return _SHARED


def world_progress(badges):
    """v0 world progress: +10 for each of the first eight badges, then +5 each."""
    return badges * 10 if badges <= 8 else 80 + (badges - 8) * 5


def report(pl, slug, last_day=3000, badge_counts=range(0, 13), mode="start", region="kanto"):
    """The spec's worked-example numbers for a haunt: per badge count, how often it opens over days 2 to
    last_day, and who holds it on its open days (no league event, no partner, badges as World.with_badges)."""
    lines = []
    for badges in badge_counts:
        rate, held = pl.badge_stats(badges, last_day, mode, region).get(slug, (0, {}))
        shares = ", ".join(f"{n} {100 * s:.0f}%" for n, s in sorted(held.items(), key=lambda kv: -kv[1]))
        lines.append(f"{badges:2} badges (wp {world_progress(badges):3}): open {100 * rate:.1f}%: {shares}")
    return "\n".join(lines)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--day", type=int, help="print the placement of this day")
    p.add_argument("--badges", type=int, default=0, help="badges held, in story order (see --badge-mode)")
    p.add_argument("--badge-mode", choices=BADGE_MODES, default="start",
                   help="start: that many badges in the start region's order; each: in every region's order at once")
    p.add_argument("--start-region", choices=tuple(BADGE_ORDERS), default="kanto",
                   help="the region whose badge order 'start' mode follows (default kanto)")
    p.add_argument("--report", metavar="SLUG", help="open rate and draw shares of a haunt, per badge count")
    args = p.parse_args()
    pl = Placement()
    if args.report:
        print(report(pl, args.report, mode=args.badge_mode, region=args.start_region))
        return 0
    if args.day is None:
        p.error("give --day or --report")
    for h, t, rw in pl.place(args.day, world_progress(args.badges), World.with_badges(args.badges, args.badge_mode, args.start_region)):
        print(f"{h['slug']:22} {t['name'] if t else '-':10} {'%d of %d' % rw if rw else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
