#!/usr/bin/env python3
"""Validate the notable haunt catalog and emit its C tables.

Spec: the notable-haunts spec ("Haunts", the Kanto haunt list, the worked examples, and
acceptance item 1, "Catalog"). The catalog lives in catalog.json beside this script, in catalog order; a haunt's
number is its place in that order, from 1, and is what the save's open slots hold (7 bits).

Writes:
  include/constants/notable_haunts.h   haunt numbers, the count, and the closed tag lists as plain defines
  src/data/notable_haunts/catalog.h    gNotableHaunts, included by src/notable_haunts.c

    python3 tools/notable_haunts/generate.py [--check] [--maps]

--check compares the committed outputs instead of writing them. --maps also checks the catalog against the
Wayfarer build's maps (run `make BUILD=wayfarer generated` first): standing and buddy tiles, lost spots, a walk's
exits and wrong exits, and each Catch me one species on its haunt's land tables.
"""

import argparse
import copy
import importlib.util
import json
import re
import sys
from pathlib import Path

TOOL = Path(__file__).resolve().parent
ROOT = TOOL.parents[1]
CATALOG = TOOL / "catalog.json"
IDS_OUTPUT = ROOT / "include/constants/notable_haunts.h"
DATA_OUTPUT = ROOT / "src/data/notable_haunts/catalog.h"
WILD_TABLES = ROOT / "src/data/wild_encounters_v2"

# The trainer catalog's message-box measuring, loaded under its own name (both tools' scripts are generate.py).
_spec = importlib.util.spec_from_file_location("notable_trainers_generate",
                                               TOOL.parent / "notable_trainers/generate.py")
_trainers = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_trainers)
glyph_widths, wrap_voice = _trainers.glyph_widths, _trainers.wrap_voice

# The closed lists of the spec's "Haunts" tag table.
REGIONS = ("kanto", "johto", "hoenn", "sevii", "alola")
SETTINGS = ("public", "remote")
ACTIVITIES = ("train", "care", "study", "home", "relax", "gamble", "shop", "lie_low", "sightsee")
QUESTS = ("walk_with_me", "lost_something", "catch_me_one", "quiz", "one_on_one", "bring_me", "swap_battle",
          "trade", "wanted", "egg_sitting", "courier", "handicap")
# Bring me kinds (the spec's kind table); the Bag kind screen resolves each to its pocket and items.
KINDS = ("berry", "healing", "fossil", "stone", "pearl", "drink")
# A haunt's hometown is a Gym city: it draws that city's Gym Leader.
HOMETOWNS = ("viridian", "pewter", "cerulean", "vermilion", "celadon", "fuchsia", "saffron", "cinnabar",
             "violet", "azalea", "goldenrod", "ecruteak", "cianwood", "olivine", "mahogany", "blackthorn",
             "rustboro", "dewford", "mauville", "lavaridge", "petalburg", "fortree", "mossdeep", "sootopolis")
# The eighteen battle types; TYPE_MYSTERY and TYPE_STELLAR are never themes.
TYPES = ("normal", "fighting", "flying", "poison", "ground", "rock", "bug", "ghost", "steel", "fire", "water",
         "grass", "electric", "psychic", "ice", "dragon", "dark", "fairy")
EDGES = ("north", "south", "west", "east")
CONNECTION_EDGE = {"up": "north", "down": "south", "left": "west", "right": "east"}
# Lines a haunt may author for its quest type (the spec's "Quests" and "Dialogue"): a proposal in place of the
# type's own, a done line, and a loss line where the quest can be lost.
LINES = ("proposal", "done", "loss")
LOSS_QUESTS = ("one_on_one", "quiz", "swap_battle", "handicap")
# Quests whose proposal names the trainer's {ACE}: the ones fought against or with it.
ACE_QUESTS = ("one_on_one", "swap_battle", "handicap")
MAX_NAME = 20
MAX_NUMBER = 127          # the save's 7-bit haunt number; 0 is a free slot
CAPACITY_V0 = 1
# Worst-case characters a placeholder prints, and the string var the talk code fills before the line prints.
# {ACE} prints as STR_VAR_3, as in the trainers' voice bits ({BUDDY} is STR_VAR_1 and {ITEM} STR_VAR_2).
PLACEHOLDER_CHARS = {"PLAYER": 7, "ACE": 10}
PLACEHOLDER_TOKEN = {"PLAYER": "{PLAYER}", "ACE": "{STR_VAR_3}"}
PLACEHOLDER = re.compile(r"\{(\w+)\}")
HINT_PIXELS = 120         # "Something valuable went missing around here, {HINT}." leaves about this much


def symbol(prefix: str, name: str) -> str:
    return prefix + re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_")


def map_ids(root: Path = ROOT) -> dict:
    """MAP_* constant -> map folder, from each map.json's id (the source, so no build is needed)."""
    out = {}
    for path in sorted((root / "data/maps").glob("*/map.json")):
        data = json.loads(path.read_text())
        if "id" in data:
            out[data["id"]] = path.parent.name
    return out


# A trainer's hometown is the city of their badge encounter: Gym Leaders only (notable haunts spec, "Trainer
# values"). Keyed by the trainer catalog's slug.
TRAINER_HOMETOWNS = {
    "brock": "pewter", "misty": "cerulean", "lt-surge": "vermilion", "erika": "celadon", "janine": "fuchsia",
    "sabrina": "saffron", "blaine": "cinnabar", "giovanni": "viridian",
    "falkner": "violet", "bugsy": "azalea", "whitney": "goldenrod", "morty": "ecruteak", "chuck": "cianwood",
    "jasmine": "olivine", "pryce": "mahogany", "clair": "blackthorn",
    "roxanne": "rustboro", "brawly": "dewford", "wattson": "mauville", "flannery": "lavaridge",
    "norman": "petalburg", "winona": "fortree", "tate-liza": "mossdeep", "juan": "sootopolis",
}
TRAINERS_CATALOG = TOOL.parent / "notable_trainers/catalog.json"
ROUTINES = TOOL.parent / "wayfarer_world/routines.json"
# Badges the routines don't author (Tate & Liza have no world record): (region, index).
EXTRA_BADGES = {"tate-liza": ("Hoenn", 6)}
# Gyms the routines don't author: the map folder.
EXTRA_GYMS = {"tate-liza": "MossdeepCity_Gym"}


def hometown_badges() -> dict:
    """Hometown -> (region, badge index) of its Gym's badge, from the world routines' Gym Leaders."""
    out = {}
    badges = {t["slug"]: (t["badge"]["region"], t["badge"]["index"])
              for t in json.loads(ROUTINES.read_text())["trainers"] if t.get("badge")}
    badges.update(EXTRA_BADGES)
    for slug, town in TRAINER_HOMETOWNS.items():
        if slug not in badges:
            raise SystemExit(f"hometown {town}: {slug} has no badge in {ROUTINES.name}")
        out[town] = badges[slug]
    return out


def face_only_gyms(root: Path = ROOT) -> dict:
    """Hometown -> (MAP_ constant, [local ids], town object) of the Gym objects of a leader with no world record (a
    face-only sprite: the routines don't simulate them), as the Wayfarer build numbers them (a wayfarer_exclude
    object takes no id). The leader's object runs "<map>_EventScript_<Name>", as the routines match a leader's own
    object; Tate & Liza's Gym has one for each twin. The town object is the leader's own object on their home map,
    (MAP_ constant, local id) or None: Wattson's, out in Mauville during his New Mauville request. A leader the
    routines simulate is matched by their world record instead, so they are not listed."""
    routines = {t["slug"]: t for t in json.loads(ROUTINES.read_text())["trainers"]}
    names = {t["slug"]: t["name"] for t in json.loads(TRAINERS_CATALOG.read_text())["trainers"]}
    out = {}
    for slug, town in TRAINER_HOMETOWNS.items():
        routine = routines.get(slug, {})
        if routine.get("simulated"):
            continue
        gym = routine.get("gym") or EXTRA_GYMS.get(slug)
        if gym is None:
            raise SystemExit(f"hometown {town}: {slug} has no Gym map in {ROUTINES.name} or EXTRA_GYMS")
        key = re.sub(r"[^A-Za-z]", "", names[slug].replace("&", "And"))

        def own(map_name):
            d = json.loads((root / "data/maps" / map_name / "map.json").read_text())
            kept = [o for o in d["object_events"] if not o.get("wayfarer_exclude")]
            return d["id"], [n for n, o in enumerate(kept, 1) if o["script"].endswith("_EventScript_" + key)]
        gym_id, ids = own(gym)
        if not 1 <= len(ids) <= 2:
            raise SystemExit(f"hometown {town}: {gym} has {len(ids)} objects running *_EventScript_{key}, expected"
                             f" 1 (or 2 for twins)")
        town_object = None
        if routine.get("home"):
            home_id, home_ids = own(routine["home"])
            if len(home_ids) > 1:
                raise SystemExit(f"hometown {town}: {routine['home']} has {len(home_ids)} objects running"
                                 f" *_EventScript_{key}, expected at most 1")
            town_object = (home_id, home_ids[0]) if home_ids else None
        out[town] = (gym_id, ids, town_object)
    return out


OUTDOOR = ("MAP_TYPE_CITY", "MAP_TYPE_TOWN", "MAP_TYPE_ROUTE", "MAP_TYPE_OCEAN_ROUTE")


def next_door(root: Path = ROOT) -> dict:
    """Gym town -> the maps next door to it (notable haunts spec, "Candidates", qualifier 5): the town's own maps
    (its map section: the town and every building in it), the maps connected to the town by an edge, and the
    buildings and caves entered by a warp from the town or from such a map, with their own floors (warps to maps
    of the same section and map type), and a forest entered by such a warp (`is_side_trip`: Petalburg Woods,
    off Route 104). A gate's far side is not next door. From each map.json, so no build is
    needed."""
    maps = {}
    for path in (root / "data/maps").glob("*/map.json"):
        d = json.loads(path.read_text())
        if "id" in d:
            maps[d["id"]] = d

    def warps(m):
        return {w["dest_map"] for w in maps[m].get("warp_events") or [] if w["dest_map"] in maps}

    def floors(start):
        sec, kind = maps[start]["region_map_section"], maps[start]["map_type"]
        seen, queue = {start}, [start]
        while queue:
            for d in warps(queue.pop()):
                if d not in seen and maps[d]["region_map_section"] == sec and maps[d]["map_type"] == kind:
                    seen.add(d)
                    queue.append(d)
        return seen

    def is_side_trip(d, m):
        """A forest off map m: a route-type map of another section, with no edges of its own, whose every warp
        leads back to m (Petalburg Woods, off Route 104). A route on the far side of a seam-warp strip (Route 40
        to 41) has edges, and a pass that leads on (Jagged Pass, to Mt. Chimney) warps elsewhere: neither counts."""
        t = maps[d]
        return (t["map_type"] == "MAP_TYPE_ROUTE" and t["region_map_section"] != maps[m]["region_map_section"]
                and not t.get("connections") and warps(d) == {m})

    out = {}
    for town in HOMETOWNS:
        secs = {d["region_map_section"] for d in maps.values() if d.get("map_type") in OUTDOOR[:2]
                and d["region_map_section"].startswith(f"MAPSEC_{town.upper()}_")}
        if len(secs) != 1:
            raise SystemExit(f"hometown {town}: expected one town map section, found {sorted(secs) or 'none'}")
        (sec,) = secs
        own = {m for m, d in maps.items() if d["region_map_section"] == sec}
        towns = {m for m in own if maps[m]["map_type"] in OUTDOOR[:2]}
        edges = {c["map"] for t in towns for c in maps[t].get("connections") or [] if c["map"] in maps}
        entered = set()
        for m in towns | edges:
            for d in warps(m):
                if maps[d]["map_type"] not in OUTDOOR:
                    entered |= floors(d)
                elif is_side_trip(d, m):
                    entered.add(d)
        out[town] = own | edges | entered
    return out


def known_species(root: Path = ROOT) -> set:
    return set(re.findall(r"\bSPECIES_[A-Z0-9_]+", (root / "include/constants/species.h").read_text()))


def measure(text: str, widths: dict) -> str:
    """The line with each placeholder as that many of the widest letter, for wrap_voice to measure."""
    widest = max("ABCDEFGHIJKLMNOPQRSTUVWXYZ", key=lambda c: widths[c])
    return PLACEHOLDER.sub(lambda m: widest * PLACEHOLDER_CHARS[m.group(1)], text)


def check_text(errors: list, where: str, text, widths: dict, placeholders=()) -> None:
    if not isinstance(text, str) or not text.strip() or text != text.strip() or "  " in text:
        errors.append(f"{where}: must be plain text with single spaces")
        return
    unknown = set(PLACEHOLDER.findall(text)) - set(placeholders)
    if unknown:
        errors.append(f"{where}: placeholder {', '.join(sorted(unknown))} not allowed here")
        return
    bad = [c for c in PLACEHOLDER.sub("", text) if c not in widths]
    if bad:
        errors.append(f"{where}: {bad[0]!r} is not in the game charmap")


def validate(data: dict, root: Path = ROOT) -> list:
    """Every tag and quest detail that needs no map data. Returns the errors, all of them."""
    errors = []
    if data.get("version") != 1:
        return ["catalog version must be 1"]
    haunts = data.get("haunts")
    if not isinstance(haunts, list) or not haunts:
        return ["the catalog needs a list of haunts"]
    if len(haunts) > MAX_NUMBER:
        errors.append(f"at most {MAX_NUMBER} haunts fit the save's 7-bit number")
    ids = map_ids(root)
    species = known_species(root)
    widths = glyph_widths()
    slugs, names = set(), set()
    # Regions come in fill order, one block each (placement fills Kanto, then Johto, Hoenn, the islands).
    seen = []
    for index, h in enumerate(haunts, 1):
        region = h.get("region")
        if region not in REGIONS or (seen and region == seen[-1]):
            continue
        if region in seen or (seen and REGIONS.index(region) < REGIONS.index(seen[-1])):
            errors.append(f"haunt {index} ({h.get('slug', '?')}): region {region} breaks the fill order "
                          f"{', '.join(REGIONS)} (one block each, never interleaved)")
        seen.append(region)
    for index, h in enumerate(haunts, 1):
        where = f"haunt {index} ({h.get('slug', '?')})"
        if h.get("number") != index:
            errors.append(f"{where}: number must be {index}, its place in catalog order")
        slug = h.get("slug")
        if not isinstance(slug, str) or not re.fullmatch(r"[a-z0-9_]+", slug) or slug in slugs:
            errors.append(f"{where}: slug must be unique lowercase snake case")
        slugs.add(slug)
        name = h.get("name")
        check_text(errors, f"{where} name", name, widths)
        if isinstance(name, str):
            if len(name) > MAX_NAME:
                errors.append(f"{where}: name {name!r} is over {MAX_NAME} characters")
            if name.replace("é", "E") != name.replace("é", "E").upper():
                errors.append(f"{where}: name is written in capitals (POKéMON keeps its é)")
            if name in names:
                errors.append(f"{where}: name {name!r} is not unique (Courier names the haunt)")
            names.add(name)
        if h.get("region") not in REGIONS:
            errors.append(f"{where}: region must be one of {', '.join(REGIONS)}")
        themes = h.get("themes")
        if not isinstance(themes, list) or len(themes) > 3 or len(set(themes)) != len(themes) \
                or any(t not in TYPES for t in themes):
            errors.append(f"{where}: themes are zero to three distinct battle types")
        elite = h.get("eliteTR")
        if elite is not None and (type(elite) is not int or not 1 <= elite <= 255):
            errors.append(f"{where}: eliteTR is null or a TR from 1 to 255")
        if h.get("hometown") is not None and h["hometown"] not in HOMETOWNS:
            errors.append(f"{where}: hometown must be null or a Gym city")
        activities = h.get("activities")
        if not isinstance(activities, list) or not 1 <= len(activities) <= 2 \
                or len(set(activities)) != len(activities) or any(a not in ACTIVITIES for a in activities):
            errors.append(f"{where}: one or two activities from {', '.join(ACTIVITIES)}")
        if h.get("setting") not in SETTINGS:
            errors.append(f"{where}: setting must be public or remote")
        if h.get("capacity") != CAPACITY_V0:
            errors.append(f"{where}: capacity is {CAPACITY_V0} in v0")
        maps = h.get("maps")
        if not isinstance(maps, list) or not maps or len(set(maps)) != len(maps):
            errors.append(f"{where}: maps lists the quest maps once each")
            maps = []
        for m in maps:
            if m not in ids:
                errors.append(f"{where}: map {m} does not exist")
        tiles = [("stand", h.get("stand"))]
        # Every haunt has a buddy tile: authored, or derived from the maps (generate.py --maps --derive-buddies).
        if "buddy" not in h:
            errors.append(f"{where}: no buddy tile; run generate.py --maps --derive-buddies")
        else:
            tiles.append(("buddy", h["buddy"]))
        if "buddyDerived" in h and (h["buddyDerived"] is not True or "buddy" not in h):
            errors.append(f"{where}: buddyDerived marks a derived buddy tile (true), or is absent")
        for label, tile in tiles:
            if not isinstance(tile, dict) or tile.get("map") not in maps \
                    or any(type(tile.get(k)) is not int or not 0 <= tile[k] <= 255 for k in ("x", "y")):
                errors.append(f"{where}: {label} is a tile on one of the haunt's maps")
        if "buddy" in h and isinstance(h["buddy"], dict) and isinstance(h.get("stand"), dict) \
                and (h["buddy"].get("map") != h["stand"].get("map")
                     or abs(h["buddy"].get("x", 0) - h["stand"].get("x", 0))
                     + abs(h["buddy"].get("y", 0) - h["stand"].get("y", 0)) != 1):
            errors.append(f"{where}: the buddy stands beside the standing tile")
        quest = h.get("quest") or {}
        kind = quest.get("type")
        if kind not in QUESTS:
            errors.append(f"{where}: quest type must be one of {', '.join(QUESTS)}")
        allowed = {"type"}
        if kind == "walk_with_me":
            allowed |= {"bySea", "exit", "wrongExits"}
            by_sea = quest.get("bySea")
            if type(by_sea) is not bool:
                errors.append(f"{where}: a walk says whether it goes by sea")
            exits = ([] if by_sea else [quest.get("exit")]) + list(quest.get("wrongExits") or [])
            if by_sea and "exit" in quest:
                errors.append(f"{where}: a walk by sea ends at the ship's next port, so it authors no exit")
            if not quest.get("wrongExits"):
                errors.append(f"{where}: a walk authors its wrong exits")
            for e in exits:
                if not isinstance(e, dict) or e.get("map") not in maps:
                    errors.append(f"{where}: a walk's exits are on its quest maps")
                elif "edge" in e:
                    if e["edge"] not in EDGES or set(e) != {"map", "edge"}:
                        errors.append(f"{where}: an edge exit is a map and one of {', '.join(EDGES)}")
                elif set(e) != {"map", "x", "y"} or any(type(e[k]) is not int for k in ("x", "y")):
                    errors.append(f"{where}: a warp exit is a map and a tile")
            keys = [json.dumps(e, sort_keys=True) for e in exits]
            if len(set(keys)) != len(keys):
                errors.append(f"{where}: an exit is listed twice")
        elif kind == "lost_something":
            allowed |= {"spots"}
            spots = quest.get("spots")
            if not isinstance(spots, list) or not 2 <= len(spots) <= 3:
                errors.append(f"{where}: a Lost something haunt authors two or three lost spots")
                spots = []
            for n, spot in enumerate(spots):
                if not isinstance(spot, dict) or spot.get("map") not in maps \
                        or any(type(spot.get(k)) is not int for k in ("x", "y")):
                    errors.append(f"{where}: lost spot {n} is a tile on one of the haunt's maps")
                    continue
                check_text(errors, f"{where} lost spot {n} hint", spot.get("hint"), widths)
                if isinstance(spot.get("hint"), str) and spot["hint"] != spot["hint"].lower():
                    errors.append(f"{where}: lost spot {n} hint follows \"around here,\" in lower case")
                if isinstance(spot.get("hint"), str) and \
                        sum(widths.get(c, 0) for c in spot["hint"]) > HINT_PIXELS:
                    errors.append(f"{where}: lost spot {n} hint is too long for the proposal")
            tiles = [(s.get("map"), s.get("x"), s.get("y")) for s in spots if isinstance(s, dict)]
            if len(set(tiles)) != len(tiles):
                errors.append(f"{where}: two lost spots share a tile")
        elif kind == "catch_me_one":
            allowed |= {"species"}
            if quest.get("species") not in species or quest.get("species") == "SPECIES_NONE":
                errors.append(f"{where}: Catch me one names a SPECIES_* constant")
        elif kind == "bring_me":
            allowed |= {"kind"}
            if quest.get("kind") not in KINDS:
                errors.append(f"{where}: Bring me names a kind from {', '.join(KINDS)}")
        extra = set(quest) - allowed
        if extra:
            errors.append(f"{where}: quest {kind} takes no {', '.join(sorted(extra))}")
        lines = h.get("lines", {})
        if not isinstance(lines, dict) or set(lines) - set(LINES):
            errors.append(f"{where}: lines may be {', '.join(LINES)}")
            lines = {}
        if "loss" in lines and kind not in LOSS_QUESTS:
            errors.append(f"{where}: a {kind} quest has no loss line")
        for key, text in lines.items():
            check_text(errors, f"{where} {key} line", text, widths,
                       ("PLAYER", "ACE") if key == "proposal" and kind in ACE_QUESTS else ("PLAYER",))
            if isinstance(text, str) and not any(e.startswith(f"{where} {key} line") for e in errors) \
                    and len(wrap_voice(measure(text, widths), widths)) != 1:
                errors.append(f"{where}: {key} line does not fit one message box")
        extra = set(h) - {"number", "slug", "name", "region", "themes", "eliteTR", "hometown", "activities",
                          "setting", "capacity", "maps", "stand", "buddy", "buddyDerived", "quest", "lines"}
        if extra:
            errors.append(f"{where}: unknown field {', '.join(sorted(extra))}")
    return errors


# --------------------------------------------------------------------------
# Map checks: the haunt's tiles against the Wayfarer build's maps.
# --------------------------------------------------------------------------

WILD_METHODS = ("land", "surf", "fish", "rock")


def wild_species(map_const: str, methods=WILD_METHODS) -> set:
    """Every species of a map's v2 tables of the methods, day and night.

    Reads the base map key only. Wanted's pool is the map's base header: a weekday header (`MAP_X:TUESDAY`) is
    never read here, and the runtime engine reads the base header alone to match."""
    out = set()
    for path in sorted(WILD_TABLES.glob("*.json")):
        if path.stem in ("meta", "tiles", "safari_tiles"):
            continue  # the projection's metadata and tile maps, not encounter tables
        data = json.loads(path.read_text())
        entry = data.get(map_const) if isinstance(data, dict) else None
        if isinstance(entry, dict):
            for method in methods:
                for times in (entry.get(method) or {}).values():
                    out |= {"SPECIES_" + s for s in times}
    return out


_STEPS_DOWN = {}


def steps_down() -> dict:
    """{species: (the stage it steps down to, level)}: the runtime's downward rule (StepDownSpeciesToLevel, which
    never enters a baby form). A v2 slot names its cap and rolls these earlier stages below their levels."""
    if not _STEPS_DOWN:
        sys.path.insert(0, str(TOOL.parent / "notable_trainers"))
        import evolution  # noqa: E402
        _STEPS_DOWN.update(evolution.stage_table())
    return _STEPS_DOWN


def land_species(map_const: str) -> set:
    """Every species of a map's v2 land table, day and night."""
    return wild_species(map_const, ("land",))


BUDDY_ORDER = ((1, 0), (-1, 0), (0, 1), (0, -1))   # E, W, S, N of the standing tile

# Crowding: the runtime spawns the haunt pair only if NotableHaunt_PairFits (notable_haunt_talk.c): 2 free object
# slots beyond the WALKER_SPAWN_FREE_SLOTS (3, wayfarer_walkers.h) the walkers keep, of OBJECT_EVENTS_COUNT (16).
OBJECT_SLOTS = 16
PAIR_SLOTS = 2
WALKER_RESERVE = 3
# The player's own object takes one. The POKéMON follower (OW_FOLLOWERS_ENABLED) is not counted: it is the
# lowest-priority object, and the walker layer takes it off while slots run short (UpdateFollower). A follower
# that stays out costs a tight map one more slot.
PLAYER_SLOTS = 1
MAX_CROWD = OBJECT_SLOTS - PAIR_SLOTS - WALKER_RESERVE - PLAYER_SLOTS   # live templates the pair can sit among: 10
# The engine spawns a map's templates inside TrySpawnObjectEvents' window around the camera position (event_object_
# movement.c: left pos.x-2, right pos.x+MAP_OFFSET_W+2, top pos.y, bottom pos.y+MAP_OFFSET_H+2, tested against
# template + MAP_OFFSET), which is the player's tile in map coordinates: 20 tiles wide, 17 tall, from
# (x-9, y-7) to (x+10, y+9). The pair is spawned when its tiles are in that window (NotableHaunt_TrySpawnObjects,
# IsInView), retried at every camera step, and the talk happens with the player beside the standing tile, so the
# crowd to count is the window of a player on the standing tile: the objects the engine keeps in view there.
SPAWN_LEFT, SPAWN_RIGHT, SPAWN_TOP, SPAWN_BOTTOM = 9, 10, 7, 9
# Templates that take no object slot: light sprites (IsLightSpriteGfxId).
LIGHT_GFX = {"OBJ_EVENT_GFX_LIGHT_SPRITE", "OBJ_EVENT_GFX_LIGHT_HNS", "OBJ_EVENT_GFX_POKE_CENTER_LIGHT_HNS",
             "OBJ_EVENT_GFX_MART_LIGHT_HNS", "OBJ_EVENT_GFX_SMALL_LIGHT_HNS"}
RETIRED_FLAG = "FLAG_WAYFARER_RETIRED_OBJECT"
# Objects that stay where they stand until a field move or an item clears them: Strength boulders, Cut trees, Rock
# Smash rocks, and the Kecleon the DEVON SCOPE reveals. A haunt is reached on foot, so they are walls to the flood,
# whatever their flag (a stand must hold before they are cleared, too).
OBSTACLE_GFX = re.compile(r"^OBJ_EVENT_GFX_(PUSHABLE_BOULDER|CUTTABLE_TREE|BREAKABLE_ROCK)(_HNS|_FRLG)?$|"
                          r"^OBJ_EVENT_GFX_KECLEON$")
# A map's scripts can load another of the layouts and edit single tiles of the one loaded.
# Water the Surf landings never cross: a waterfall needs Waterfall, and a current carries the player on.
NOT_PLAIN_SURF = ("MB_WATERFALL", "MB_EASTWARD_CURRENT", "MB_WESTWARD_CURRENT", "MB_NORTHWARD_CURRENT",
                  "MB_SOUTHWARD_CURRENT")
LAYOUT_SWAP = re.compile(r"^\s*setmaplayoutindex\s+(LAYOUT_\w+)", re.M)
METATILE_SET = re.compile(r"^\s*setmetatile\s+(\d+)\s*,\s*(\d+)\s*,", re.M)


def crowd(objects: list, stand: tuple) -> int:
    """How many of the map's templates are live in the spawn window around the standing tile. `objects` are the
    map's templates as built for Wayfarer (wayfarer_exclude ones are already gone); retired ones and light sprites
    take no slot. A template with a hide flag counts: its flag may be clear when the player is there."""
    x0, y0 = stand
    return sum(1 for o in objects
               if o["flag"] != RETIRED_FLAG and o["gfx"] not in LIGHT_GFX
               and x0 - SPAWN_LEFT <= o["x"] <= x0 + SPAWN_RIGHT and y0 - SPAWN_TOP <= o["y"] <= y0 + SPAWN_BOTTOM)


SIDES = ((0, 1), (0, -1), (1, 0), (-1, 0))
# Where a player stands to read a sign, by its player_facing_dir: facing north is standing south of it.
SIGN_SIDES = {"BG_EVENT_PLAYER_FACING_NORTH": ((0, 1),), "BG_EVENT_PLAYER_FACING_SOUTH": ((0, -1),),
              "BG_EVENT_PLAYER_FACING_EAST": ((-1, 0),), "BG_EVENT_PLAYER_FACING_WEST": ((1, 0),)}


def event_met(kind: str, event: dict, states: set, blocked=(), counter_at=lambda x, y: False) -> bool:
    """Whether a player on the flood's states, (x, y, elevation), meets the event as the engine does
    (src/field_control_avatar.c). An object is faced from a tile beside it, or across a counter from two tiles
    off, with the two elevations matching (equal, or either 0: ObjectEventDoesElevationMatch). A sign is faced
    from the sides its player_facing_dir allows, and a hidden item from any side; a trigger is stepped on; for
    both, the event's elevation is 0 or the player's (GetBackgroundEventAtPosition, GetCoordEventScriptAtPosition).
    A lost spot is faced from any side at any elevation (NotableHaunt_SearchableSpotAt). A sign, hidden item or
    spot under a blocked tile is met by no one: the trainer on it answers first."""
    x, y, elevation = event["x"], event["y"], event.get("elevation", 0)
    if kind == "object":
        tiles = [(x - dx, y - dy) for dx, dy in SIDES]
        tiles += [(x - 2 * dx, y - 2 * dy) for dx, dy in SIDES if counter_at(x - dx, y - dy)]
        matches = lambda e: e == 0 or elevation == 0 or e == elevation
    elif kind == "trigger":
        tiles, matches = [(x, y)], lambda e: elevation == 0 or e == elevation
    else:
        if (x, y) in blocked:
            return False
        sides = SIGN_SIDES.get(event.get("facing"), SIDES) if kind == "sign" else SIDES
        tiles = [(x + dx, y + dy) for dx, dy in sides]
        matches = (lambda e: True) if kind == "spot" else (lambda e: elevation == 0 or e == elevation)
    return any((tx, ty, e) in states and matches(e) for tx, ty in tiles for e in range(16))


def validate_maps(data: dict, root: Path = ROOT, derive: dict = None) -> list:
    """The map checks. With derive (a dict), a haunt with no buddy tile gets the first good one beside its
    standing tile, recorded in derive[slug] rather than reported."""
    sys.path.insert(0, str(TOOL.parent / "wayfarer_world"))
    import maps as world_maps  # noqa: E402
    import graph as world_graph  # noqa: E402

    ids = map_ids(root)
    haunt_maps = {ids[m] for h in data["haunts"] for m in h["maps"] if m in ids}
    wanted = set(haunt_maps)
    # The maps across each quest map's edges too, to see where an edge can be crossed on foot.
    for name in haunt_maps:
        text = (root / "data/maps" / name / "connections.inc")
        if text.exists():
            wanted |= {ids[c["map"]] for c in world_maps.parse_connections(text.read_text()) if c["map"] in ids}
    # And the maps the quest maps' warps lead to, to see whether a warp leads in from anywhere reached: a pocket
    # whose only warp is a dead-end Gym's door is reached from nowhere.
    behind = set()
    for name in haunt_maps:
        d = json.loads((root / "data/maps" / name / "map.json").read_text())
        behind |= {ids[w["dest_map"]] for w in d.get("warp_events") or [] if w.get("dest_map") in ids}
    wanted |= behind
    reach_scope = haunt_maps | behind
    world = world_maps.World(root, only=wanted)
    walk = world_graph.Walk(world)
    # Tiles nobody stands on: water (surfable or fishable), ledges, and warp tiles.
    not_standing = walk.solid_behaviours | walk.fishable | walk.fireable
    entry_blocked = [walk.blocked[side] for side in ("North", "South", "East", "West")]
    # Water crossed by Surf alone: never a waterfall (Waterfall) or a current, which carries the player on.
    plain_surf = set(walk.consts.surfable) - {walk.consts.mb[n] for n in NOT_PLAIN_SURF if n in walk.consts.mb}
    errors = []

    def info_of(const):
        return world.by_const.get(const)

    def walkable(info, x, y):
        """A tile the player can stand on: no collision, a walking behaviour, and enterable from some side."""
        grid = world.grid(info)
        if not grid.inside(x, y) or grid.col[y * grid.w + x] != 0:
            return False
        behaviour = grid.b(x, y)
        return behaviour not in not_standing and not all(behaviour in blocked for blocked in entry_blocked)

    def water(info, x, y):
        grid = world.grid(info)
        return grid.inside(x, y) and grid.b(x, y) in walk.consts.surfable | walk.fishable

    def obstacles(info):
        """The tiles of the map's obstacle objects (OBSTACLE_GFX), as MapFlood's solid tiles."""
        grid = world.grid(info)
        return {o["y"] * grid.w + o["x"] for o in info.events["objects"]
                if OBSTACLE_GFX.match(o["gfx"]) and o["flag"] != RETIRED_FLAG and grid.inside(o["x"], o["y"])}

    def landings(info, seeds):
        """The walkable tiles beside the water the player can surf over from the seed tiles: a Surf landing."""
        grid = world.grid(info)
        seen = {t for t in seeds if grid.b(*t) in plain_surf}
        queue = list(seen)
        while queue:
            x, y = queue.pop()
            for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                n = (x + dx, y + dy)
                if n not in seen and grid.inside(*n) and grid.col[n[1] * grid.w + n[0]] == 0 \
                        and grid.b(*n) in plain_surf:
                    seen.add(n)
                    queue.append(n)
        return {(x + dx, y + dy) for x, y in seen for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0))
                if walkable(info, x + dx, y + dy)}

    floods = {}

    def map_flood(info):
        key = (info.name, info.layout["id"])
        if key not in floods:
            floods[key] = world_graph.MapFlood(info, world.grid(info), obstacles(info), walk)
        return floods[key]

    edge_cache = {}

    def edge_entries(info):
        """The tiles a player arrives on across the map's edges, from a connected map's open ground or, by Surf, its
        water. The connected map's origin sits at `offset` along the shared edge. A connected map the check
        doesn't load is taken as reached ground all along the edge."""
        key = (info.name, info.layout["id"])
        if key in edge_cache:
            return edge_cache[key][0]
        grid = world.grid(info)
        entries, sea, by_edge = [], [], {}
        for c in info.connections:
            edge = CONNECTION_EDGE.get(c["direction"])
            if edge is None:
                continue
            other = world.by_const.get(c["map"])
            if edge in ("north", "south"):
                y = 0 if edge == "north" else grid.h - 1
                here = [(x, y) for x in range(grid.w)]
            else:
                x = 0 if edge == "west" else grid.w - 1
                here = [(x, y) for y in range(grid.h)]
            if other is None or getattr(other, "header", None) is None:
                entries += here
                by_edge.setdefault(edge, []).extend(here)
                continue
            og = world.grid(other)
            if edge in ("north", "south"):
                oy = og.h - 1 if edge == "north" else 0
                pairs = [((x, y), (x - c["offset"], oy)) for x, y in here]
            else:
                ox = og.w - 1 if edge == "west" else 0
                pairs = [((x, y), (ox, y - c["offset"])) for x, y in here]
            land = [h for h, there in pairs
                    if og.inside(*there) and og.col[there[1] * og.w + there[0]] == 0
                    and og.b(*there) not in walk.consts.surfable | walk.fishable]
            # Where water meets water across the edge the player surfs in, and lands on the ground beside that
            # water (Treasure Beach has no other way in).
            water_in = [h for h, there in pairs
                        if og.inside(*there) and og.b(*there) in plain_surf
                        and grid.col[h[1] * grid.w + h[0]] == 0 and grid.b(*h) in plain_surf]
            entries += land
            sea += water_in
            by_edge.setdefault(edge, []).extend(land + sorted(landings(info, water_in)))
        edge_cache[key] = (entries + sorted(landings(info, sea)), by_edge)
        return edge_cache[key][0]

    def edges_of(info):
        """{edge: the tiles a player arrives on across it}, for each of the map's connected edges."""
        edge_entries(info)
        return edge_cache[(info.name, info.layout["id"])][1]

    def warp_tiles(w):
        return [(w["x"] + dx, w["y"] + dy) for dx, dy in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0))]

    def warp_arrival(w):
        """The (map, warp) a warp lands on, when both are among the maps whose reach is worked out; else None."""
        dest = world.by_const.get(w["dest_map"])
        if dest is None or dest.name not in reach_scope or getattr(dest, "header", None) is None:
            return None
        try:
            j = int(w["dest_warp"], 0)
        except ValueError:
            return None
        return (dest, dest.events["warps"][j]) if 0 <= j < len(dest.events["warps"]) else None

    # Warps (by index, per map) that lead in from somewhere reached: a warp to a map the check doesn't load is
    # taken as reached from outside; one to a map it does is reached once the tile it lands on is.
    lead_in = {}

    def comps_of(info, tiles):
        result = map_flood(info)
        out = set()
        for x, y in tiles:
            if result.in_any(x, y):
                out |= {k for _, k in result.states_of(x, y)}
        return out

    def reached_comps(info):
        tiles = list(edge_entries(info))
        for n, w in enumerate(info.events["warps"]):
            if info.name not in reach_scope or warp_arrival(w) is None or n in lead_in.get(info.name, ()):
                tiles += warp_tiles(w)
        comps = comps_of(info, tiles)
        if info.name in haunt_maps:
            return comps
        # A map on the way to a haunt may be crossed by Surf (Route 10's river to the Power Plant): its water
        # beside reached ground lands on more of it. The haunt's own maps are reached on foot from an entrance.
        result, grid = map_flood(info), world.grid(info)
        while True:
            ground = {s // 16 for s, k in result.comp_of.items() if k in comps}
            shore = [(i % grid.w + dx, i // grid.w + dy) for i in ground
                     for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0))]
            shore = [t for t in shore if grid.inside(*t) and grid.col[t[1] * grid.w + t[0]] == 0
                     and grid.b(*t) in plain_surf]
            more = comps | comps_of(info, landings(info, shore))
            if more == comps:
                return comps
            comps = more

    changed = True
    while changed:
        changed = False
        for name in sorted(reach_scope):
            info = world.maps.get(name)
            if info is None or getattr(info, "header", None) is None:
                continue
            for n, w in enumerate(info.events["warps"]):
                arrival = warp_arrival(w)
                if arrival is None or n in lead_in.get(name, ()):
                    continue
                dest, landing = arrival
                if comps_of(dest, warp_tiles(landing)) & reached_comps(dest):
                    lead_in.setdefault(name, set()).add(n)
                    changed = True

    flood_cache = {}

    def flood(info):
        """The walker's flood of one map (wayfarer_world graph.MapFlood: elevation, ledges and stairs as the engine
        moves, obstacle objects solid), and the components a player arrives in: those touching a connected edge,
        a Surf landing from a connected map's water, or a warp that leads in from somewhere reached."""
        key = (info.name, info.layout["id"])
        if key not in flood_cache:
            flood_cache[key] = (map_flood(info), reached_comps(info))
        return flood_cache[key]

    def reached(info, x, y):
        result, comps = flood(info)
        return result.in_any(x, y) and any(k in comps for _, k in result.states_of(x, y))

    def standable(info, x, y):
        return walkable(info, x, y) and reached(info, x, y)

    def objects_at(info, x, y):
        # A retired object keeps its template but never shows, so it leaves its tile free.
        return [o for o in info.events["objects"]
                if (o["x"], o["y"]) == (x, y) and o["flag"] != world_maps.RETIRED_OBJECT_FLAG]

    def entrance_groups(info, blocked):
        """The map's entrances, its warps and its connected edges, grouped by which reach which on foot with the
        blocked tiles solid (elevation ignored: this only asks whether two objects close a way through). An edge
        is one entrance however many tiles it has."""
        grid = world.grid(info)

        def passable(x, y):
            return (grid.inside(x, y) and (x, y) not in blocked and grid.col[y * grid.w + x] == 0
                    and not water(info, x, y))

        entrances = ([(f"warp {n}", [(w["x"], w["y"])]) for n, w in enumerate(info.events["warps"])]
                     + [(f"{edge} edge", [t for t in tiles if passable(*t)])
                        for edge, tiles in sorted(edges_of(info).items())])
        label = {}
        for n, (_, tiles) in enumerate(entrances):
            for start in tiles:
                if start in label or not grid.inside(*start):
                    continue
                label[start] = (n, start)
                queue = [start]
                while queue:
                    x, y = queue.pop()
                    for dx, dy in SIDES:
                        nxt = (x + dx, y + dy)
                        if nxt not in label and passable(*nxt):
                            label[nxt] = (n, start)
                            queue.append(nxt)
        # Entrances that share a reached area are one group.
        group = list(range(len(entrances)))

        def root(n):
            while group[n] != n:
                n = group[n]
            return n
        owner = {}
        for n, (_, tiles) in enumerate(entrances):
            for t in tiles:
                if t in label:
                    area = label[t]
                    if area in owner:
                        group[root(n)] = root(owner[area])
                    else:
                        owner[area] = n
        out = {}
        for n, (name, _) in enumerate(entrances):
            out.setdefault(root(n), []).append(name)
        return sorted(sorted(names) for names in out.values())

    cut_cache = {}

    def reached_states(info, blocked):
        """The states, (x, y, elevation), reached on foot from the map's entrances (its connected edges, and the
        warps that lead in from somewhere reached) with the blocked tiles solid, as the flood moves: elevation,
        ledges and stairs."""
        key = (info.name, info.layout["id"], frozenset(blocked))
        if key in cut_cache:
            return cut_cache[key]
        grid = world.grid(info)
        solid = obstacles(info) | {y * grid.w + x for x, y in blocked if grid.inside(x, y)}
        result = world_graph.MapFlood(info, grid, solid, walk)
        entries = list(edge_entries(info))
        for n, w in enumerate(info.events["warps"]):
            if info.name not in reach_scope or warp_arrival(w) is None or n in lead_in.get(info.name, ()):
                entries += warp_tiles(w)
        comps = set()
        for x, y in entries:
            if (x, y) not in blocked and result.in_any(x, y):
                comps |= {k for _, k in result.states_of(x, y)}
        cut_cache[key] = {(x, y, e) for y in range(grid.h) for x in range(grid.w) if result.in_any(x, y)
                          for e, k in result.states_of(x, y) if k in comps}
        return cut_cache[key]

    def events_cut_off(info, blocked, spots=()):
        """The map's events met before the blocked tiles turn solid and not after (see event_met): its objects,
        signs, hidden items and triggers, and the haunt's own lost spots on the map, (n, x, y)."""
        before, after = reached_states(info, ()), reached_states(info, blocked)
        grid = world.grid(info)
        counter = walk.consts.mb.get("MB_COUNTER")

        def counter_at(x, y):
            return grid.inside(x, y) and grid.b(x, y) == counter
        events = ([(f"object {n + 1}", "object", o) for n, o in enumerate(info.events["objects"])
                   if o["flag"] != world_maps.RETIRED_OBJECT_FLAG]
                  + [(f"{b['kind']} event", "sign" if b["kind"] == "sign" else "bg", b) for b in info.events["bgs"]]
                  + [("trigger", "trigger", c) for c in info.events["coords"]]
                  + [(f"lost spot {n}", "spot", {"x": x, "y": y}) for n, x, y in spots])
        return [f"{label} at ({e['x']}, {e['y']})" for label, kind, e in events
                if event_met(kind, e, before, (), counter_at) and not event_met(kind, e, after, blocked, counter_at)]

    layout_cache = {}

    def layouts_of(info):
        """[(map, layout id or None)]: the map with its own layout, then a copy for each other layout its scripts
        load (setmaplayoutindex), which has the same events and its own grid."""
        if info.name not in layout_cache:
            out = [(info, None)]
            for layout_id in dict.fromkeys(LAYOUT_SWAP.findall(world.scripts_text(info))):
                layout = world.layouts.get(layout_id)
                if layout is None or layout_id == info.layout["id"]:
                    continue
                alt = copy.copy(info)
                alt.layout, alt.family, alt.grid = layout, world_maps.layout_family(layout), None
                out.append((alt, layout_id))
            layout_cache[info.name] = out
        return layout_cache[info.name]

    def edited_tiles(info):
        """The tiles the map's scripts change with setmetatile: a tile that looks one way may be another."""
        return {(int(x), int(y)) for x, y in METATILE_SET.findall(world.scripts_text(info))}

    def tile_problem(h, label, info, x, y):
        """Why a standing or buddy tile can't be used in the map's layout, in every layout its scripts can load, or
        on a tile its scripts edit; None if it can."""
        if (x, y) in edited_tiles(info):
            return f"{label} ({x}, {y}) is a tile the map's scripts change with setmetatile"
        for alt, layout_id in layouts_of(info):
            problem = tile_problem_in(h, label, alt, x, y)
            if problem:
                return problem + (f" in layout {layout_id}" if layout_id else "")
        return None

    def tile_problem_in(h, label, info, x, y):
        if not standable(info, x, y):
            return f"{label} ({x}, {y}) is not a walkable tile reached on foot"
        if objects_at(info, x, y):
            return f"{label} ({x}, {y}) has an object on it"
        # A sign or a hidden item under a trainer can't be read or found while the trainer stands there.
        if any((b["x"], b["y"]) == (x, y) for b in info.events["bgs"]):
            return f"{label} ({x}, {y}) has a background event on it"
        if any((w["x"], w["y"]) == (x, y) for w in info.events["warps"]):
            return f"{label} ({x}, {y}) is a warp"
        if any((c["x"], c["y"]) == (x, y) for c in info.events["coords"]):
            return f"{label} ({x}, {y}) is a trigger"
        if label == "buddy":
            stand = (h["stand"]["x"], h["stand"]["y"])
            if entrance_groups(info, {stand, (x, y)}) != entrance_groups(info, ()):
                return f"the pair at {stand} and buddy ({x}, {y}) closes the only way between the map's entrances"
            spots = [(n, s["x"], s["y"]) for n, s in enumerate(h["quest"].get("spots", ()))
                     if s["map"] == h["stand"]["map"]]
            cut = events_cut_off(info, {stand, (x, y)}, spots)
            if cut:
                return f"the pair at {stand} and buddy ({x}, {y}) cuts off {', '.join(cut)}"
        return None

    def first_buddy(h, info):
        sx, sy = h["stand"]["x"], h["stand"]["y"]
        for dx, dy in BUDDY_ORDER:
            if tile_problem(h, "buddy", info, sx + dx, sy + dy) is None:
                return {"map": h["stand"]["map"], "x": sx + dx, "y": sy + dy}
        return None

    for h in data["haunts"]:
        where = f"haunt {h['number']} ({h['slug']})"
        quest = h["quest"]
        infos = {m: info_of(m) for m in h["maps"]}
        missing = [m for m, i in infos.items() if i is None or getattr(i, "header", None) is None]
        if missing:
            errors.append(f"{where}: {', '.join(missing)} not compiled in the Wayfarer build")
            continue
        # The standing and buddy tiles: walkable, reached on foot, and clear of the map's objects, background
        # events, warps, and triggers. With both solid, the pair leaves every way between the map's warps and
        # edges open and cuts off none of its events or the haunt's lost spots. A buddy tile is authored, or
        # derived: the first good tile beside the standing tile, east, west, south, then north.
        stand_info = infos[h["stand"]["map"]]
        problem = tile_problem(h, "stand", stand_info, h["stand"]["x"], h["stand"]["y"])
        if problem:
            errors.append(f"{where}: {problem} on {h['stand']['map']}")
        crowded = crowd(stand_info.events["objects"], (h["stand"]["x"], h["stand"]["y"]))
        if crowded > MAX_CROWD:
            errors.append(f"{where}: {crowded} live objects of {h['stand']['map']} stand within the spawn window"
                          f" of the standing tile; the pair needs the count at {MAX_CROWD} or less (the player"
                          f" and the walkers' {WALKER_RESERVE} slots stay free of {OBJECT_SLOTS})")
        if derive is not None and "buddy" not in h:
            derive[h["slug"]] = first_buddy(h, stand_info)
            if derive[h["slug"]] is None:
                errors.append(f"{where}: no tile beside the standing tile can hold the buddy")
        elif "buddy" in h:
            tile = h["buddy"]
            problem = tile_problem(h, "buddy", infos[tile["map"]], tile["x"], tile["y"])
            if problem:
                errors.append(f"{where}: {problem} on {tile['map']}")
            if h.get("buddyDerived") and tile != first_buddy(h, stand_info):
                errors.append(f"{where}: the derived buddy tile is no longer the first good one; rerun"
                              f" generate.py --maps --derive-buddies")
        if quest["type"] == "lost_something":
            for n, spot in enumerate(quest["spots"]):
                base, x, y = infos[spot["map"]], spot["x"], spot["y"]
                for info, layout_id in layouts_of(base):
                    grid = world.grid(info)
                    where_spot = f"{where}: lost spot {n} ({x}, {y})" + (f" in layout {layout_id}" if layout_id else "")
                    if not grid.inside(x, y):
                        errors.append(f"{where_spot} is off {spot['map']}")
                        continue
                    # Walkable, or a dry tile faced from a walkable tile beside it: never water, which needs Surf.
                    if water(info, x, y) or (not standable(info, x, y)
                                             and not any(standable(info, x + dx, y + dy)
                                                         for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)))):
                        errors.append(f"{where_spot} can't be reached or faced")
                    if objects_at(info, x, y) or any((b["x"], b["y"]) == (x, y) for b in info.events["bgs"]):
                        errors.append(f"{where_spot} already has an object or a background event")
                if (x, y) in edited_tiles(base):
                    errors.append(f"{where}: lost spot {n} ({x}, {y}) is a tile the map's scripts change with setmetatile")
        if quest["type"] == "walk_with_me":
            authored = set()
            for e in ([quest["exit"]] if "exit" in quest else []) + quest["wrongExits"]:
                info = infos[e["map"]]
                if "edge" in e:
                    edges = {CONNECTION_EDGE.get(c["direction"]) for c in info.connections
                             if c["map"] not in h["maps"]}
                    if e["edge"] not in edges:
                        errors.append(f"{where}: {e['map']} has no {e['edge']} edge out of the quest maps")
                    authored.add((e["map"], e["edge"]))
                else:
                    warps = [w for w in info.events["warps"] if (w["x"], w["y"]) == (e["x"], e["y"])]
                    if not warps:
                        errors.append(f"{where}: no warp at ({e['x']}, {e['y']}) on {e['map']}")
                    elif any(w["dest_map"] in h["maps"] for w in warps):
                        errors.append(f"{where}: the warp at ({e['x']}, {e['y']}) on {e['map']} stays inside")
                    authored.add((e["map"], e["x"], e["y"]))
            # Every other way out of the quest maps is a wrong exit (a walk by sea also crosses the berth and
            # the ships, which the catalog doesn't list, so only its authored ones are checked).
            if not quest["bySea"]:
                for m, info in infos.items():
                    for w in info.events["warps"]:
                        if w["dest_map"] not in h["maps"] and (m, w["x"], w["y"]) not in authored:
                            errors.append(f"{where}: the warp at ({w['x']}, {w['y']}) on {m} leaves the quest"
                                          f" maps but is no exit")
                    for c in info.connections:
                        edge = CONNECTION_EDGE.get(c["direction"])
                        if edge and c["map"] not in h["maps"] and (m, edge) not in authored:
                            errors.append(f"{where}: the {edge} edge of {m} leaves the quest maps but is no exit")
        if quest["type"] == "catch_me_one":
            if not any(quest["species"] in land_species(m) for m in h["maps"]):
                errors.append(f"{where}: {quest['species']} is on no land table of the haunt's maps")
            elif quest["species"] in steps_down():
                errors.append(f"{where}: {quest['species']} steps down to {steps_down()[quest['species']][0]}: its"
                              f" slot rolls the earlier stage until late, so the species must be its slot's whole"
                              f" range (base the same as the cap)")
        if quest["type"] == "wanted":
            # Every method counts: land, surfing, fishing, and trees and rocks.
            if not any(wild_species(m) for m in h["maps"]):
                errors.append(f"{where}: a Wanted haunt needs local species on its maps' wild tables")
    return errors


# --------------------------------------------------------------------------
# Output.
# --------------------------------------------------------------------------

def c_text(text: str, widths: dict) -> str:
    (box,) = wrap_voice(measure(text, widths), widths)
    # Break the real text where the measured one broke: same words, placeholders measured at their widest.
    words, out, i = text.split(" "), [], 0
    for line in box:
        n = len(line.split(" "))
        out.append(" ".join(words[i:i + n]))
        i += n
    joined = "\\n".join(out)
    return PLACEHOLDER.sub(lambda m: PLACEHOLDER_TOKEN[m.group(1)], joined).replace('"', '\\"')


def generate(data: dict, root: Path = ROOT) -> tuple:
    haunts = data["haunts"]
    near = next_door(root)
    trainers = sorted(json.loads(TRAINERS_CATALOG.read_text())["trainers"], key=lambda t: t["characterId"])
    unknown = set(TRAINER_HOMETOWNS) - {t["slug"] for t in trainers}
    if unknown:
        raise SystemExit(f"hometowns name trainers the catalog doesn't hold: {', '.join(sorted(unknown))}")
    badges = hometown_badges()
    face_only = face_only_gyms(root)
    widths = glyph_widths()
    ids = ["// Generated from game/tools/notable_haunts/catalog.json. Do not edit by hand.",
           "#ifndef GUARD_CONSTANTS_NOTABLE_HAUNTS_H", "#define GUARD_CONSTANTS_NOTABLE_HAUNTS_H", "",
           "// Haunt numbers in catalog order (notable-haunts.md#haunts); 0 is no haunt. Numbers never move: a",
           "// region's haunts are appended after the last one.", "", "#define NOTABLE_HAUNT_NONE 0"]
    ids += [f"#define {symbol('NOTABLE_HAUNT_', h['slug'])} {h['number']}" for h in haunts]
    ids += [f"#define NOTABLE_HAUNT_COUNT {len(haunts)}", ""]

    def defines(title, prefix, names, start=0, bits=False):
        out = [f"// {title}"]
        for i, n in enumerate(names):
            out.append(f"#define {symbol(prefix, n)} {('(1 << %d)' % i) if bits else i + start}")
        return out + [""]

    ids += defines("Regions.", "HAUNT_REGION_", REGIONS)
    ids += defines("Settings.", "HAUNT_SETTING_", SETTINGS)
    ids += defines("Activities, as bits: a haunt carries one or two.", "HAUNT_ACTIVITY_", ACTIVITIES, bits=True)
    ids += defines("Quest types.", "HAUNT_QUEST_", QUESTS, start=1)
    # The Bag kind screen's kinds (src/haunt_picks.c), from 0.
    ids += defines("Bring me kinds.", "HAUNT_ITEM_KIND_", KINDS)[:-1] + [f"#define HAUNT_ITEM_KIND_COUNT {len(KINDS)}", ""]
    ids += ["#define HAUNT_HOMETOWN_NONE 0"] + defines("Hometowns: Gym cities.", "HAUNT_HOMETOWN_", HOMETOWNS, 1)[:-1]
    ids += [f"#define HAUNT_HOMETOWN_COUNT {len(HOMETOWNS) + 1}", ""]
    ids += ["// A walk's exit on a whole map edge; HAUNT_EDGE_NONE is the warp at the exit's tile.",
            "#define HAUNT_EDGE_NONE 0"] + defines("Edges.", "HAUNT_EDGE_", EDGES, start=1)
    ids += ["// Saved state values (notable-haunts.md#saved-state).",
            "#define HAUNT_SEARCH_NONE 0", "#define HAUNT_SEARCH_SEARCHING 1", "#define HAUNT_SEARCH_FOUND 2",
            "#define HAUNT_IN_PROGRESS_NONE 0", "#define HAUNT_IN_PROGRESS_WALK 1",
            "#define HAUNT_IN_PROGRESS_SWAP_BATTLE 2",
            "#define HAUNT_IN_PROGRESS_HANDICAP 3",
            "#define NOTABLE_HAUNT_COUNTER_MAX 15  // a reward counter's 4 bits",
            "#define NOTABLE_HAUNT_EGG_CAP 15      // eggs given per trainer", "",
            "#endif // GUARD_CONSTANTS_NOTABLE_HAUNTS_H", ""]

    lines = ["// Generated from game/tools/notable_haunts/catalog.json. Do not edit by hand.",
             "// {STR_VAR_3} is the trainer's ace, set by the talk code before the line prints.", ""]
    for h in haunts:
        key = symbol("", h["slug"]).title().replace("_", "")
        lines.append(f"static const u8 sHauntName_{key}[] = _(\"{h['name']}\");")
        lines.append(f"static const u16 sHauntMaps_{key}[] = {{{', '.join(h['maps'])}}};")
        for line_key, text in sorted(h.get("lines", {}).items()):
            lines.append(f"static const u8 sHaunt{line_key.title()}_{key}[] = _(\"{c_text(text, widths)}\");")
        quest = h["quest"]
        if quest["type"] == "lost_something":
            for n, spot in enumerate(quest["spots"]):
                lines.append(f"static const u8 sHauntHint{n}_{key}[] = _(\"{spot['hint']}\");")
            lines.append(f"static const struct NotableHauntLostSpot sHauntLostSpots_{key}[] =")
            lines.append("{")
            for n, spot in enumerate(quest["spots"]):
                lines.append(f"    {{{{{spot['map']}, {spot['x']}, {spot['y']}}}, sHauntHint{n}_{key}}},")
            lines.append("};")
        if quest["type"] == "walk_with_me":
            def exit_c(e):
                if "edge" in e:
                    return f"{{{{{e['map']}, 0, 0}}, {symbol('HAUNT_EDGE_', e['edge'])}}}"
                return f"{{{{{e['map']}, {e['x']}, {e['y']}}}, HAUNT_EDGE_NONE}}"
            if "exit" in quest:
                lines.append(f"static const struct NotableHauntExit sHauntExit_{key} = {exit_c(quest['exit'])};")
            lines.append(f"static const struct NotableHauntExit sHauntWrongExits_{key}[] =")
            lines += ["{"] + [f"    {exit_c(e)}," for e in quest["wrongExits"]] + ["};"]
        lines.append("")
    lines += ["const struct NotableHaunt gNotableHaunts[NOTABLE_HAUNT_COUNT] =", "{"]
    for h in haunts:
        key = symbol("", h["slug"]).title().replace("_", "")
        quest = h["quest"]
        themes = " | ".join(f"(1 << {symbol('TYPE_', t)})" for t in h["themes"]) or "0"
        activities = " | ".join(symbol("HAUNT_ACTIVITY_", a) for a in h["activities"])
        buddy = h.get("buddy")
        arg = {"catch_me_one": quest.get("species"),
               "bring_me": symbol("HAUNT_ITEM_KIND_", quest.get("kind") or "")}.get(quest["type"], "0")
        body = [f"        .name = sHauntName_{key},",
                f"        .maps = sHauntMaps_{key},"]
        if quest["type"] == "lost_something":
            body.append(f"        .lostSpots = sHauntLostSpots_{key},")
        if quest["type"] == "walk_with_me":
            if "exit" in quest:
                body.append(f"        .exit = &sHauntExit_{key},")
            body.append(f"        .wrongExits = sHauntWrongExits_{key},")
        for line_key in LINES:
            if line_key in h.get("lines", {}):
                body.append(f"        .{line_key}Line = sHaunt{line_key.title()}_{key},")
        body += [f"        .themeMask = {themes},",
                 f"        .stand = {{{h['stand']['map']}, {h['stand']['x']}, {h['stand']['y']}}},",
                 "        .buddy = " + (f"{{{buddy['map']}, {buddy['x']}, {buddy['y']}}}," if buddy
                                       else "{MAP_UNDEFINED, 0, 0},"),
                 f"        .questArg = {arg},",
                 f"        .activities = {activities},",
                 f"        .number = {symbol('NOTABLE_HAUNT_', h['slug'])},",
                 f"        .region = {symbol('HAUNT_REGION_', h['region'])},",
                 f"        .setting = {symbol('HAUNT_SETTING_', h['setting'])},",
                 f"        .bySea = {'TRUE' if quest.get('bySea') else 'FALSE'},",
                 f"        .capacity = {h['capacity']},",
                 f"        .quest = {symbol('HAUNT_QUEST_', quest['type'])},",
                 f"        .eliteTR = {h['eliteTR'] or 0},",
                 f"        .hometown = {symbol('HAUNT_HOMETOWN_', h['hometown'] or 'none')},",
                 "        .nextDoor = " + (" | ".join(f"(1 << {symbol('HAUNT_HOMETOWN_', t)})" for t in HOMETOWNS
                                                      if set(h["maps"]) & near[t]) or "0") + ",",
                 f"        .mapCount = ARRAY_COUNT(sHauntMaps_{key}),"]
        if quest["type"] == "lost_something":
            body.append(f"        .lostSpotCount = ARRAY_COUNT(sHauntLostSpots_{key}),")
        if quest["type"] == "walk_with_me":
            body.append(f"        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_{key}),")
        lines += [f"    [{symbol('NOTABLE_HAUNT_', h['slug'])} - 1] =", "    {"] + body + ["    },"]
    lines += ["};", "",
              "// Each trainer's hometown, by characterId: the city of their badge encounter (Gym Leaders only).",
              "const u8 gNotableHauntTrainerHometowns[NOTABLE_TRAINER_COUNT + 1] =", "{"]
    lines += [f"    [{symbol('NOTABLE_TRAINER_', t['slug'])}] = {symbol('HAUNT_HOMETOWN_', TRAINER_HOMETOWNS[t['slug']])},"
              for t in trainers if t["slug"] in TRAINER_HOMETOWNS]
    lines += ["};", "", "// Each hometown's Gym badge.",
              "const struct NotableHauntBadge gNotableHauntHometownBadges[HAUNT_HOMETOWN_COUNT] =", "{"]
    lines += [f"    [{symbol('HAUNT_HOMETOWN_', t)}] = {{{symbol('REGION_', badges[t][0])}, {badges[t][1]}}},"
              for t in HOMETOWNS]
    lines += ["};", "",
              "// The Gym objects of each leader with no world record (a face-only sprite), by hometown: the Gym's map",
              "// and the leader's objects (one for each of twins), then their own object on their home map if they",
              "// have one (Wattson's, out in Mauville); none for a leader the world records.",
              "const struct NotableHauntGymObject gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_COUNT] =", "{"]
    lines += [f"    [{symbol('HAUNT_HOMETOWN_', t)}] = {{{m}, {{{', '.join(str(i) for i in local_ids)}}}"
              + (f", {town_object[0]}, {town_object[1]}" if town_object else "") + "},"
              for t, (m, local_ids, town_object) in sorted(face_only.items(), key=lambda kv: HOMETOWNS.index(kv[0]))]
    lines += ["};", ""]
    return "\n".join(ids), "\n".join(lines)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true", help="compare the committed outputs without writing")
    parser.add_argument("--maps", action="store_true", help="also check tiles, exits and species against the maps")
    parser.add_argument("--derive-buddies", action="store_true",
                        help="with --maps: give each haunt with no buddy tile the first good one, in catalog.json")
    args = parser.parse_args()
    data = json.loads(CATALOG.read_text())
    if args.derive_buddies:
        if not args.maps:
            raise SystemExit("--derive-buddies reads the maps: add --maps")
        derived = {}
        errors = validate_maps(data, derive=derived)
        if errors:
            raise SystemExit("notable haunt catalog is invalid:\n  " + "\n  ".join(errors))
        for h in data["haunts"]:
            if h["slug"] in derived:
                # Keep the catalog's key order: the buddy follows the standing tile.
                items = list(h.items())
                at = [k for k, _ in items].index("stand") + 1
                items[at:at] = [("buddy", derived[h["slug"]]), ("buddyDerived", True)]
                h.clear()
                h.update(items)
        CATALOG.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n")
        print(f"derived {len(derived)} buddy tiles")
    errors = validate(data)
    if not errors and args.maps:
        errors = validate_maps(data)
    if errors:
        raise SystemExit("notable haunt catalog is invalid:\n  " + "\n  ".join(errors))
    ids, table = generate(data)
    if args.check:
        if not IDS_OUTPUT.exists() or not DATA_OUTPUT.exists() \
                or IDS_OUTPUT.read_text() != ids or DATA_OUTPUT.read_text() != table:
            raise SystemExit("notable haunt generated data is stale; run tools/notable_haunts/generate.py")
    else:
        DATA_OUTPUT.parent.mkdir(parents=True, exist_ok=True)
        IDS_OUTPUT.write_text(ids)
        DATA_OUTPUT.write_text(table)
    print(f"{len(data['haunts'])} haunts" + (", maps checked" if args.maps else ""))


if __name__ == "__main__":
    main()
