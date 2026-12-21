#!/usr/bin/env python3
"""Daily swarms: checks src/data/wild_swarms.json and writes src/data/wild_swarms.h.

The data is {region: [[map, stage cap], ...]}. Rules (the daily swarms spec, "The lists"):
- the map has a land table and belongs to the list's region;
- the species' line is not in the map's own land table, day or night;
- it is a visitor or a local rarity: a visitor's line lives nowhere in the region, isn't a prowler and is
  common at home (VISITOR_HOME_SHARE of a grass table in another region); a rarity's line is at most
  RARITY_SHARE of every table in the region;
- its temperament is allowed in the map's reach (.product/specs/prowlers.md#prowlers);
- a cap reached by a non-level evolution appears only in Outlands, and no swarm is in a dungeon;
- no pair is listed twice.
Not checked: that a player can walk to the grass (Route 23's is closed off) and that the map's section names the place.
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import v2_emit  # noqa: E402

DATA = v2_emit.ROOT / "src/data/wild_swarms.json"
OUTPUT = v2_emit.ROOT / "src/data/wild_swarms.h"
REGIONS = ("Kanto", "Johto", "Hoenn", "Sevii", "Alola", "Sinjoh")
ALLOWED = {"Road": {"Harmless"}, "Wilds": {"Harmless", "Fierce"}, "Outlands": {"Harmless", "Fierce", "Dangerous"}}
RARITY_SHARE = 5  # percent: the most a local rarity's line has of any of its region's tables
VISITOR_HOME_SHARE = 10  # percent: the least a visitor's line has of one grass table in another region
# Slot weights of each table, as the engine rolls them (GetWildEncounterProfileView in src/wild_encounter.c):
# land, water and rock use sWildEncounter*Weights there; every rod rolls all ten fishing slots with its row of
# src/data/standard_rod_fishing.json, so each rod is its own table.
LAND_WEIGHTS = (20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1)
WATER_WEIGHTS = (60, 30, 5, 4, 1)
ROCK_WEIGHTS = (60, 30, 5, 4, 1)
ROD_WEIGHTS = v2_emit.ROOT / "src/data/standard_rod_fishing.json"


def slot_weights(path=ROD_WEIGHTS):
    """{method: [weights of one table, ...]}: one table for land, surf and rock, one per rod for fishing."""
    rods = v2_emit._json(path)["qualityWeights"]
    return {"land": [LAND_WEIGHTS], "surf": [WATER_WEIGHTS], "rock": [ROCK_WEIGHTS],
            "fish": [tuple(rods[rod]) for rod in ("OLD_ROD", "GOOD_ROD", "SUPER_ROD")]}


def family(lines, name):
    """The line a species belongs to, babies included: Mime Jr. counts as Mr. Mime's line."""
    root = lines.root(name)
    while root in lines.babies and lines.species[root]["evolves_to"]:
        root = lines.root(lines.species[root]["evolves_to"][0]["target"])
    return root


def region_of(key, meta):
    """The region a map is in. Safari Zones and the Bug-Catching Contest count for the region they're in."""
    region = meta[key]["region"]
    if region != "Safari":
        return region
    return "Johto" if meta[key]["band"].startswith("Bug-Catching") else meta[key]["band"].split()[0]


def line_shares(tables, meta, lines):
    """({region: {line: best share}} over every table, {region: {line: best share}} over grass tables outside
    the Safari Zones and the Bug-Catching Contest), a share being the percent of a table's encounters (day or
    night, one rod) that are the line, babies included. A Safari Zone's Pokémon count as living in its region, but they are
    the reserve's, so they don't make a line common at home."""
    every, grass = {}, {}
    for key, methods in tables.items():
        region = region_of(key, meta)
        ordinary = meta[key]["region"] != "Safari"
        for method, tables_weights in slot_weights().items():
            if method not in methods:
                continue
            for time in ("day", "night"):
                for weights in tables_weights:
                    shares = {}
                    for species, weight in zip(methods[method][time], weights):
                        line = family(lines, species)
                        shares[line] = shares.get(line, 0) + weight * 100 / sum(weights)
                    for line, share in shares.items():
                        for out, wanted in ((every, True), (grass, method == "land" and ordinary)):
                            if wanted and share > out.setdefault(region, {}).get(line, 0):
                                out[region][line] = share
    return every, grass


def temperaments(path=v2_emit.PROWLERS_SPEC):
    """{line key: temperament}, keyed like v2_emit.parse_prowler_minimums."""
    out = {}
    suffixes = {"Alolan": "_ALOLA", "Galarian": "_GALAR", "Hisuian": "_HISUI", "White-Striped": "_WHITE_STRIPED"}
    for name, temperament in re.findall(r"^\| (.+?) \| .+? \| (Harmless|Fierce|Dangerous) \| (?:\d+|—) \|",
                                        Path(path).read_text(encoding="utf-8"), re.M):
        name = name.replace(" line", "")
        form = re.match(r"(.+) \((Alolan|Galarian|Hisuian|White-Striped)\)", name)
        out[v2_emit.normalize(form.group(1)) + suffixes[form.group(2)] if form else v2_emit.normalize(name)] = temperament
    return out


def check(swarms, tables=None, meta=None):
    """Every broken rule as a message; an empty list when the data is sound."""
    if tables is None:
        _, tables, meta = v2_emit.load()
    lines = v2_emit.Lines(v2_emit._json(v2_emit.DATA_DIR / "species.json"))
    tempers = temperaments()
    every, grass = line_shares(tables, meta, lines)
    errors = []
    if tuple(swarms) != REGIONS:
        errors.append(f"regions must be {REGIONS} in that order, found {tuple(swarms)}")
    seen = set()
    for region, pairs in swarms.items():
        if not pairs:
            errors.append(f"{region}: no swarms")
        for key, cap in pairs:
            where = f"{region} {key} {cap}"
            if (key, cap) in seen:
                errors.append(f"{where}: listed twice")
            seen.add((key, cap))
            if key not in meta or "land" not in tables[key]:
                errors.append(f"{where}: the map has no land table")
                continue
            if cap not in lines.species:
                errors.append(f"{where}: unknown species")
                continue
            if meta[key]["region"] != region:
                errors.append(f"{where}: the map is in {meta[key]['region']}")
            root = lines.root(cap)
            locals_ = {lines.root(name) for time in ("day", "night") for name in tables[key]["land"][time]}
            if root in locals_:
                errors.append(f"{where}: the line already lives there")
            reach = meta[key]["reach"]
            if reach not in ALLOWED:
                errors.append(f"{where}: swarms stay out of {reach} maps")
                continue
            temper = tempers.get(cap, tempers.get(root))
            if temper is None:
                form = v2_emit.form_key(cap, {name: 1 for name in tempers})
                temper = tempers.get(form)
            if temper is not None and temper not in ALLOWED[reach]:
                errors.append(f"{where}: a {temper} prowler isn't allowed in {reach}")
            line = family(lines, cap)
            local = every.get(region, {}).get(line)
            if local is None:
                home = max((shares.get(line, 0) for other, shares in grass.items() if other != region), default=0)
                if temper is not None:
                    errors.append(f"{where}: a visitor can't be a prowler")
                elif home < VISITOR_HOME_SHARE:
                    errors.append(f"{where}: a visitor must be common at home, but its best grass table has {home:.0f}%")
            elif local > RARITY_SHARE:
                errors.append(f"{where}: the line has {local:.0f}% of a table in {region}, too common to swarm there")
            if reach != "Outlands":
                for parent in lines.predecessors.get(cap, []):
                    if parent in lines.babies:
                        continue
                    if not any(edge["target"] == cap and edge["method"].startswith("LEVEL") for edge in lines.species[parent]["evolves_to"]):
                        errors.append(f"{where}: {cap} is a non-level evolution, which {reach} doesn't allow")
    return errors


def render(swarms, species_ids):
    out = ["// Generated by tools/wild_encounters/v2/swarms.py from src/data/wild_swarms.json. Do not edit.", ""]
    for region, pairs in swarms.items():
        out += [f"static const struct WildSwarm sWildSwarms{region}[] =", "{"]
        for key, cap in pairs:
            if f"SPECIES_{cap}" not in species_ids:
                raise v2_emit.V2Error(f"SPECIES_{cap} is not a species constant")
            out.append(f"    {{ MAP_GROUP({key}), MAP_NUM({key}), SPECIES_{cap} }},")
        out += ["};", ""]
    out += ["static const struct WildSwarmList sWildSwarmLists[WILD_SWARM_REGION_COUNT] =", "{"]
    for region in swarms:
        out.append(f"    [WILD_SWARM_REGION_{region.upper()}] = {{ sWildSwarms{region}, ARRAY_COUNT(sWildSwarms{region}) }},")
    out += ["};", ""]
    return "\n".join(out)


def main():
    import wild_encounters_to_header as generator
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", default=str(OUTPUT))
    args = parser.parse_args()
    swarms = v2_emit._json(DATA)
    errors = check(swarms)
    if errors:
        sys.exit("wild_swarms.json:\n  " + "\n  ".join(errors))
    Path(args.output).write_text(render(swarms, generator.species_ids(generator.DEFAULT_SPECIES)), encoding="utf-8")


if __name__ == "__main__":
    main()
