#!/usr/bin/env python3
"""Validate the game-owned v0 trainer catalog and emit its C tables."""

import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CATALOG = Path(__file__).with_name("catalog.json")
DATA_OUTPUT = ROOT / "src/data/notable_trainers/catalog.h"
REGISTRY_OUTPUT = ROOT / "src/data/notable_trainers/league_registry.h"
IDS_OUTPUT = ROOT / "include/constants/notable_trainers.h"
VOICE_OUTPUT = ROOT / "src/data/notable_trainers/voices.h"
CHARMAP = ROOT / "charmap.txt"
FONTS = ROOT / "src/fonts.c"
BADGE_ENCOUNTERS = {
    "TRAINER_BROCK_HNS", "TRAINER_MISTY_HNS", "TRAINER_LTSURGE_HNS",
    "TRAINER_ERIKA_HNS", "TRAINER_JANINE_HNS", "TRAINER_SABRINA_HNS",
    "TRAINER_BLAINE_HNS", "TRAINER_VIRIDIAN_GYM_GIOVANNI_HNS",
    "TRAINER_FALKNER_1_HNS", "TRAINER_BUGSY_1_HNS", "TRAINER_WHITNEY_1_HNS",
    "TRAINER_MORTY_1_HNS", "TRAINER_CHUCK_1_HNS", "TRAINER_JASMINE_1_HNS",
    "TRAINER_PRYCE_1_HNS", "TRAINER_CLAIR_1_HNS", "TRAINER_ROXANNE_1",
    "TRAINER_BRAWLY_1", "TRAINER_WATTSON_1", "TRAINER_FLANNERY_1",
    "TRAINER_NORMAN_1", "TRAINER_WINONA_1", "TRAINER_TATE_AND_LIZA_1",
    "TRAINER_JUAN_1",
}


# Pool authoring rules from the notable-trainer specification.
FRUSTRATION = {move: category for category, moves in {
    "sleep": ["Hypnosis", "Sleep Powder", "Spore", "Lovely Kiss", "Yawn", "Sing", "Grass Whistle", "Dark Void"],
    "evasion": ["Double Team", "Minimize", "Smokescreen", "Sand Attack", "Flash", "Kinesis", "Mud Slap"],
    "OHKO": ["Sheer Cold", "Fissure", "Horn Drill", "Guillotine"],
    "trapping": ["Bind", "Wrap", "Fire Spin", "Whirlpool", "Sand Tomb", "Clamp", "Infestation", "Magma Storm",
                 "Snap Trap", "Thunder Cage", "Mean Look", "Block", "Spider Web", "Jaw Lock", "Anchor Shot",
                 "Spirit Shackle", "Octolock", "Fairy Lock", "Thousand Waves"],
    "Perish Song": ["Perish Song"],
    "Destiny Bond": ["Destiny Bond"],
    "infatuation/confusion": ["Attract", "Swagger", "Flatter", "Confuse Ray", "Supersonic", "Sweet Kiss",
                              "Teeter Dance", "Dynamic Punch"],
}.items() for move in moves}
TOXIC_MOVES = ("Toxic", "Toxic Spikes")


# Voice bits (notable-haunt-voice-bits spec). The friendship talk flow plays the first six
# (notable-spots.md#talk-flow); haunts use the rest, and NOT_YET and NEWS are kept for later uses.
VOICE_BITS = ("meet", "heard", "again", "hello", "close", "bye",
              "notYet", "news", "ask", "yes", "no", "notReady", "praise", "gift", "quirk")
# A voice line is at most this many characters, with each slot counted at PLACEHOLDER_CHARS and, in GIFT, {ITEM} as
# the longest item name in the trainer's reward pool. The pixel check below is the real box limit.
VOICE_MAX_CHARS = 70
# Phone voice bits (notable-trainers.md#phone-contacts): the greeting by stage (Friend, Close) and the farewell of a
# call to a notable contact. Every trainer who can be a contact has them; Tate & Liza, who give no number, have none.
PHONE_BITS = ("hello", "close", "bye")
# A field message box holds two lines of this many pixels (the 27-tile standard text box, less a safety margin).
MESSAGE_LINE_PIXELS = 208
MESSAGE_BOX_LINES = 2
# The phone's call box is narrower: a 28-tile window whose text starts 32 pixels in (pokenav_match_call_gfx.c).
PHONE_LINE_PIXELS = 192
# Worst-case characters a placeholder prints: a player name, a species name, and an item name, each at its longest
# (an item counts as the longest reward-pool item name; GIFT is measured against the trainer's own pool).
PLACEHOLDER_CHARS = {"PLAYER": 7, "BUDDY": 10, "ACE": 10, "ITEM": 16}
# The string variables the talk code fills before a line prints: {BUDDY} is the buddy slot's current species, {ITEM}
# the reward item, and {ACE} the signature POKéMON's current species.
PLACEHOLDER_TOKEN = {"PLAYER": "{PLAYER}", "BUDDY": "{STR_VAR_1}", "ITEM": "{STR_VAR_2}", "ACE": "{STR_VAR_3}"}
# Slots each kind of line may use. {ITEM} is only in GIFT, which always names it. The talk flow prints the first six
# bits and fills only {BUDDY} (notable_talk.c), so {ACE} is for the haunt bits alone.
VOICE_SLOTS = {"PLAYER", "BUDDY", "ACE", "ITEM"}
TALK_FLOW_BITS = VOICE_BITS[:6]
TALK_FLOW_SLOTS = {"PLAYER", "BUDDY"}
PHONE_SLOTS = {"PLAYER", "BUDDY"}
PLACEHOLDER = re.compile(r"\{(\w+)\}")

# Phrases that assume the player left and came back, or that time passed since the badge battle.
PREVIOUS_VISIT = (
    # Allow idioms and a future visit ("when you come back").
    r"(?<!hold )(?<!when you come )(?<!got your )(?<!back-to-)\bback\b(?!-to-back\b| to training\b)",
    r"\breturn(s|ed|ing)?\b",
    r"\bsince\b",
    r"\blast (met|battled|time)\b",
    r"\bat last\b",
    r"\b(would|you'd|you would) come\b",
    r"\bcome a long way\b",
    r"\b(been|in) a while\b",
    r"\bbeen ages\b",
    r"\bmissed (you|ya)\b",
    r"\bwelcome home\b",
    r"\blong time\b",
    r"\b(have|I've|you've) (grown|become)\b",  # growth the leader watched happen
    r"\b(I've|I have) been\b",  # "I've been training (busy) …": time spent apart
)


def glyph_widths() -> dict[str, int]:
    """Pixel width of every single-byte charmap character in the normal message font."""
    table = re.search(r"gFontNormalLatinGlyphWidths\[\] = \{(.*?)\};", FONTS.read_text(), re.S)
    widths = [int(n) for n in re.findall(r"\d+", table.group(1))]
    result = {}
    for line in CHARMAP.read_text().splitlines():
        match = re.match(r"^'(\\'|.)'\s*=\s*([0-9A-F]{2})\s*$", line)
        if match:
            result[match.group(1).replace("\\'", "'")] = widths[int(match.group(2), 16)]
    return result


def text_pixels(text: str, widths: dict[str, int], slot_pixels: dict[str, int] | None = None) -> int:
    """Width of a line with each placeholder counted as that many of the widest letter, or as slot_pixels gives."""
    widest = max(widths[c] for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz")
    total = 0
    for index, part in enumerate(re.split(r"\{(\w+)\}", text)):
        if index % 2:
            total += (slot_pixels or {}).get(part, PLACEHOLDER_CHARS[part] * widest)
        else:
            total += sum(widths[c] for c in part)
    return total


def wrap_voice(text: str, widths: dict[str, int], line_pixels: int = MESSAGE_LINE_PIXELS,
               slot_pixels: dict[str, int] | None = None) -> list[list[str]]:
    """Break a voice line into message boxes of lines, without changing a word. Tate & Liza's halves break at LIZA."""
    if " LIZA: " in text:
        first, second = text.split(" LIZA: ", 1)
        halves = [first, "LIZA: " + second]
        if all(text_pixels(h, widths, slot_pixels) <= line_pixels for h in halves):
            return [halves]
    lines, current = [], ""
    for word in text.split(" "):
        candidate = word if not current else current + " " + word
        if text_pixels(candidate, widths, slot_pixels) <= line_pixels:
            current = candidate
        else:
            lines.append(current)
            current = word
    lines.append(current)
    return [lines[i:i + MESSAGE_BOX_LINES] for i in range(0, len(lines), MESSAGE_BOX_LINES)]


def item_names() -> dict[str, str]:
    """Display name of every item constant, as the Bag prints it."""
    source = (ROOT / "src/data/items.h").read_text()
    return dict(re.findall(r"\[(ITEM_\w+)\]\s*=\s*\{\s*\.name\s*=\s*ITEM_NAME\(\"([^\"]*)\"\)", source))


def gift_slot(trainer: dict, widths: dict[str, int], names: dict[str, str]) -> tuple[int, int]:
    """Characters and pixels {ITEM} takes in this trainer's GIFT: the longest item name in their reward pool."""
    pool = [names.get(e["item"]) for e in trainer["rewardPool"] if "item" in e]
    if None in pool:
        raise ValueError(f"{trainer['name']}: a reward item has no name in src/data/items.h")
    if not pool:
        widest = max(widths[c] for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz")
        return PLACEHOLDER_CHARS["ITEM"], PLACEHOLDER_CHARS["ITEM"] * widest
    return max(len(n) for n in pool), max(text_pixels(n, widths) for n in pool)


def voice_slot_pixels(trainer: dict, bit: str, widths: dict[str, int], names: dict[str, str]) -> dict[str, int] | None:
    return {"ITEM": gift_slot(trainer, widths, names)[1]} if bit == "gift" else None


def validate_voice(name: str, voice: dict, widths: dict[str, int], bits=VOICE_BITS, kind: str = "voice",
                   line_pixels: int = MESSAGE_LINE_PIXELS, item_slot: tuple[int, int] | None = None,
                   tate_liza: bool = False) -> None:
    """Check a trainer's voice (or phone) lines. item_slot is GIFT's {ITEM} width as (characters, pixels)."""
    if set(voice) != set(bits):
        raise ValueError(f"{name}: {kind} needs exactly {', '.join(bits)}")
    for bit, text in voice.items():
        slots = PHONE_SLOTS if kind != "voice" else TALK_FLOW_SLOTS if bit in TALK_FLOW_BITS else VOICE_SLOTS
        if not isinstance(text, str) or not text.strip() or text != text.strip() or "  " in text:
            raise ValueError(f"{name}: {kind} {bit} must be plain text with single spaces")
        used = PLACEHOLDER.findall(text)
        if set(used) - slots:
            raise ValueError(f"{name}: {kind} {bit} may use only " + ", ".join(f"{{{s}}}" for s in sorted(slots)))
        if kind == "voice" and bit == "heard" and "{PLAYER}" not in text:
            raise ValueError(f"{name}: voice heard must address {{PLAYER}}")
        if bit == "again" and any(re.search(phrase, text, re.I) for phrase in PREVIOUS_VISIT):
            raise ValueError(f"{name}: voice again must not assume a previous visit or time apart")
        if kind == "voice" and (bit == "gift") != ("ITEM" in used):
            raise ValueError(f"{name}: voice gift must name {{ITEM}}, and only gift may")
        if kind == "voice" and tate_liza and not (text.startswith("TATE: ") and " LIZA: " in text):
            raise ValueError(f"{name}: voice {bit} must alternate halves, TATE: ... LIZA: ...")
        for char in PLACEHOLDER.sub("", text):
            if char not in widths:
                raise ValueError(f"{name}: {kind} {bit} has {char!r}, which the game charmap cannot print")
        slot_pixels = {"ITEM": item_slot[1]} if bit == "gift" and item_slot else None
        if kind == "voice":
            chars = {**PLACEHOLDER_CHARS, **({"ITEM": item_slot[0]} if bit == "gift" and item_slot else {})}
            if len(PLACEHOLDER.sub(lambda m: "x" * chars[m.group(1)], text)) > VOICE_MAX_CHARS:
                raise ValueError(f"{name}: voice {bit} is longer than {VOICE_MAX_CHARS} characters")
        if len(wrap_voice(text, widths, line_pixels, slot_pixels)) != 1:
            raise ValueError(f"{name}: {kind} {bit} does not fit one message box")


def validate_reward_pool(name: str, trainer: dict, known_items: set[str], capacity: int) -> None:
    """The pool rules (notable-haunts.md#rewards-and-claims)."""
    pool = trainer.get("rewardPool")
    if not isinstance(pool, list) or not 1 <= len(pool) <= capacity:
        raise ValueError(f"{name}: reward pool must contain 1..{capacity} entries")
    previous = 0
    for entry in pool:
        gate = entry.get("fromProgress") if isinstance(entry, dict) else None
        if type(gate) is not int or not 0 <= gate <= 65535:
            raise ValueError(f"{name}: reward pool fromProgress must be a whole number from 0")
        if gate < previous:
            raise ValueError(f"{name}: reward pool gates never decrease")
        previous = gate
        if set(entry) == {"lesson", "fromProgress"} and entry["lesson"] is True:
            if not trainer["movePool"]:
                raise ValueError(f"{name}: a lesson needs a non-empty move pool")
        elif set(entry) == {"item", "fromProgress"}:
            if entry["item"] == "ITEM_NONE" or entry["item"] not in known_items:
                raise ValueError(f"{name}: unknown reward item {entry['item']}")
        else:
            raise ValueError(f"{name}: a reward pool entry is an item or a lesson: {entry}")


def symbol(prefix: str, name: str) -> str:
    return prefix + re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_")


def known_symbols(path: str, prefix: str) -> set[str]:
    return set(re.findall(r"\b" + prefix + r"[A-Z0-9_]+", (ROOT / path).read_text()))


def validate_frustration(name, pool):
    """At most one frustration category per pool (FRUSTRATION), and no evasion with Toxic or Toxic Spikes."""
    found = {}
    categories = {symbol("MOVE_", move): category for move, category in FRUSTRATION.items()}
    pool_moves = {symbol("MOVE_", entry["move"]) for entry in pool}
    for entry in pool:
        category = categories.get(symbol("MOVE_", entry["move"]))
        if category:
            found.setdefault(category, []).append(entry["move"])
    if len(found) > 1:
        listed = "; ".join(f"{category}: {', '.join(moves)}" for category, moves in found.items())
        raise ValueError(f"{name} move pool: at most one frustration category, found {listed}")
    toxic = [move for move in TOXIC_MOVES if symbol("MOVE_", move) in pool_moves]
    if "evasion" in found and toxic:
        raise ValueError(f"{name} move pool: evasion ({', '.join(found['evasion'])}) never pairs with"
                         f" {', '.join(toxic)}")


def validate(data: dict) -> None:
    trainers = data["trainers"]
    limit = re.search(r"^#define MAX_NOTABLE_MOVE_POOL (\d+)$",
                      (ROOT / "include/notable_moves.h").read_text(), re.M)
    if limit is None:
        raise ValueError("runtime move-pool capacity is missing")
    pool_capacity = int(limit.group(1))
    reward_limit = re.search(r"^#define MAX_NOTABLE_REWARD_POOL (\d+)$",
                             (ROOT / "include/notable_trainers.h").read_text(), re.M)
    if reward_limit is None:
        raise ValueError("runtime reward-pool capacity is missing")
    reward_capacity = int(reward_limit.group(1))
    if data["version"] != 1 or len(trainers) != 38:
        raise ValueError("v0 requires catalog version 1 and exactly 38 entries")
    known = {
        "SPECIES_": known_symbols("include/constants/species.h", "SPECIES_"),
        "MOVE_": known_symbols("include/constants/moves.h", "MOVE_"),
        "ITEM_": known_symbols("include/constants/items.h", "ITEM_"),
        "ABILITY_": known_symbols("include/constants/abilities.h", "ABILITY_"),
        # TrainerMon requires a concrete nature, not wild-encounter sentinels.
        "NATURE_": set(re.findall(r"^#define (NATURE_[A-Z0-9_]+)\s+\d+\b",
                                  (ROOT / "include/constants/pokemon.h").read_text(), re.M)),
        "OBJ_EVENT_GFX_": known_symbols("include/constants/event_objects.h", "OBJ_EVENT_GFX_"),
    }
    opponent_headers = list((ROOT / "include/constants").glob("opponents*.h"))
    opponent_headers += list((ROOT / "include/constants").glob("wayfarer_*trainers.h"))
    opponents = set().union(*(set(re.findall(r"^#define (TRAINER_[A-Z0-9_]+)", p.read_text(), re.M)) for p in opponent_headers))
    ids, aliases = set(), set()
    widths = glyph_widths()
    names = item_names()
    for trainer in trainers:
        name = trainer["name"]
        character_id = trainer["characterId"]
        if not isinstance(character_id, int) or character_id < 1 or character_id > 38 or character_id in ids:
            raise ValueError(f"{name}: invalid or duplicate characterId")
        ids.add(character_id)
        if trainer["archetype"] not in ("steady", "prodigy", "sleeper", "veteran", "rival", "legend", "star", "comeback", "burst"):
            raise ValueError(f"{name}: unknown archetype")
        if trainer["playStyle"] not in ("field_marshal", "gambler", "hexer", "brawler", "tactician", "sweeper", "turtle", "bomber"):
            raise ValueError(f"{name}: unknown play style")
        if trainer["homeRegion"] not in ("Kanto", "Johto", "Hoenn"):
            raise ValueError(f"{name}: unknown home region")
        if not all(type(trainer[k]) is bool for k in ("traveller", "aloof", "bossOmniscient", "doubleBattle")):
            raise ValueError(f"{name}: traits must be boolean")
        if not (0 <= trainer["startTR"] <= trainer["peakTR"] <= 65535):
            raise ValueError(f"{name}: invalid rating range")
        if trainer["archetype"] == "legend" and trainer["startTR"] != trainer["peakTR"]:
            raise ValueError(f"{name}: a Legend has constant rating")
        roster = trainer["roster"]
        if len(roster) != 6 or not roster[0]["isAce"] or roster[0]["levelOffset"] != 0:
            raise ValueError(f"{name}: invalid signature roster slot")
        if not 1 <= sum(bool(slot["isAce"]) for slot in roster) <= 3:
            raise ValueError(f"{name}: invalid ace count")
        for slot in roster:
            if not -6 <= slot["levelOffset"] <= 0:
                raise ValueError(f"{name}: invalid level offset")
            for prefix, field in (("SPECIES_", "species"), ("ITEM_", "item"), ("ABILITY_", "ability")):
                value = slot.get(field)
                if value and symbol(prefix, value) not in known[prefix]:
                    raise ValueError(f"{name}: unknown {field} {value}")
            nature = slot.get("nature")
            if nature is not None and (not isinstance(nature, str)
                                       or symbol("NATURE_", nature) not in known["NATURE_"]):
                raise ValueError(f"{name}: unknown nature {nature}")
        if not 1 <= len(trainer["movePool"]) <= pool_capacity:
            raise ValueError(f"{name}: move pool must contain 1..{pool_capacity} entries")
        for entry in trainer["movePool"]:
            move = symbol("MOVE_", entry["move"])
            if move == "MOVE_NONE" or move not in known["MOVE_"]:
                raise ValueError(f"{name}: invalid move pool entry {entry}")
            if "fromLevel" in entry and (type(entry["fromLevel"]) is not int
                                         or not 1 <= entry["fromLevel"] <= 100):
                raise ValueError(f"{name}: fromLevel must be an integer from 1 to 100")
        validate_frustration(name, trainer["movePool"])
        if type(trainer["buddySlot"]) is not int or not 1 <= trainer["buddySlot"] <= 6:
            raise ValueError(f"{name}: buddy must be a roster slot from 1 to 6")
        validate_reward_pool(name, trainer, known["ITEM_"], reward_capacity)
        validate_voice(name, trainer["voice"], widths, item_slot=gift_slot(trainer, widths, names),
                       tate_liza=trainer["slug"] == "tate-liza")
        # A contact is any trainer who gives a number: every league-eligible one (Tate & Liza give none).
        if trainer["league"]["enabled"]:
            if "phone" not in trainer:
                raise ValueError(f"{name}: a trainer who gives a number needs phone lines")
            validate_voice(name, trainer["phone"], widths, PHONE_BITS, "phone", PHONE_LINE_PIXELS)
        elif "phone" in trainer:
            raise ValueError(f"{name}: a trainer who gives no number has no phone lines")
        for alias in trainer["encounterIds"]:
            if alias not in opponents or alias in aliases:
                raise ValueError(f"{name}: unknown or duplicate encounter alias {alias}")
            aliases.add(alias)
        league = trainer["league"]
        if league["sourceTrainerId"] not in trainer["encounterIds"]:
            raise ValueError(f"{name}: league source must be the character's own encounter")
        # The first alias is the encounter a spar, the walk partner, a swap, and the haunt fallback's prize
        # money take the trainer's class, name, and picture from: their own league encounter, never a namesake.
        if trainer["encounterIds"][0] != league["sourceTrainerId"]:
            raise ValueError(f"{name}: the first encounter alias must be the league source")
        if league["presentationId"] != character_id:
            raise ValueError(f"{name}: league presentation must identify this character")
        if league["objectGraphicsId"] not in known["OBJ_EVENT_GFX_"]:
            raise ValueError(f"{name}: unknown league overworld graphic")
        if type(league["enabled"]) is not bool or league["enabled"] == trainer["doubleBattle"]:
            raise ValueError(f"{name}: singles-only league eligibility mismatch")
        if league["enabled"] and league.get("disabledReason"):
            raise ValueError(f"{name}: enabled trainer has a disabled reason")
        if not league["enabled"] and not league.get("disabledReason"):
            raise ValueError(f"{name}: disabled trainer needs an authored reason")
    if ids != set(range(1, 39)):
        raise ValueError("character IDs must cover 1..38")
    if "TRAINER_BLUE_HNS" in aliases or "TRAINER_LEADER_GIOVANNI" in aliases:
        raise ValueError("excluded or superseded Gym encounter enrolled")
    if not BADGE_ENCOUNTERS <= aliases:
        raise ValueError(f"Wayfarer badge coverage incomplete: {sorted(BADGE_ENCOUNTERS - aliases)}")


def voice_symbol(slug: str, bit: str) -> str:
    return symbol("sNotableVoice_", slug + "_" + re.sub(r"([A-Z])", r"_\1", bit))


def generate_voices(data: dict) -> str:
    widths = glyph_widths()
    names = item_names()
    trainers = sorted(data["trainers"], key=lambda t: t["characterId"])
    lines = ["// Generated from game/tools/notable_trainers/catalog.json. Do not edit by hand.", ""]
    for t in trainers:
        for bit in VOICE_BITS:
            (box,) = wrap_voice(t["voice"][bit], widths, slot_pixels=voice_slot_pixels(t, bit, widths, names))
            text = PLACEHOLDER.sub(lambda m: PLACEHOLDER_TOKEN[m.group(1)], "\\n".join(box))
            lines.append(f"static const u8 {voice_symbol(t['slug'], bit)}[] = _(\"{text}\");")
        for bit in PHONE_BITS if "phone" in t else ():
            (box,) = wrap_voice(t["phone"][bit], widths, PHONE_LINE_PIXELS)
            text = PLACEHOLDER.sub(lambda m: PLACEHOLDER_TOKEN[m.group(1)], "\\n".join(box))
            lines.append(f"static const u8 {symbol('sNotableVoice_', t['slug'] + '_call_' + bit)}[] = _(\"{text}\");")
        lines.append("")
    lines += ["const struct NotableVoice gNotableVoices[NOTABLE_TRAINER_COUNT] =", "{"]
    for t in trainers:
        lines.append(f"    [{symbol('NOTABLE_TRAINER_', t['slug'])} - 1] =")
        lines.append("    {")
        lines += [f"        .{bit} = {voice_symbol(t['slug'], bit)}," for bit in VOICE_BITS]
        lines += [f"        .call{bit.capitalize()} = {symbol('sNotableVoice_', t['slug'] + '_call_' + bit)},"
                  for bit in PHONE_BITS if "phone" in t]
        lines.append("    },")
    lines += ["};", ""]
    return "\n".join(lines)


def generate(data: dict) -> tuple[str, str, str]:
    trainers = sorted(data["trainers"], key=lambda t: t["characterId"])
    ids = ["#ifndef GUARD_CONSTANTS_NOTABLE_TRAINERS_H", "#define GUARD_CONSTANTS_NOTABLE_TRAINERS_H", "", "// Stable v0 character identities; encounter IDs are mapped separately.", "// Plain defines, so event scripts can name a character too.", "", "#define NOTABLE_TRAINER_NONE 0"]
    ids += [f"#define {symbol('NOTABLE_TRAINER_', t['slug'])} {t['characterId']}" for t in trainers]
    # The story beats' plain defines ride along, so event_scripts.s (which includes this header) sees them too.
    ids += ["", "#include \"constants/notable_story_beats.h\"", "#include \"constants/notable_interactions.h\"", "", "#endif // GUARD_CONSTANTS_NOTABLE_TRAINERS_H", ""]
    lines = ["// Generated from game/tools/notable_trainers/catalog.json. Do not edit by hand.", ""]
    for t in trainers:
        key = symbol("sNotableMovePool_", t["slug"])
        lines.append(f"static const struct NotableMovePoolEntry {key}[] =")
        lines.append("{")
        for entry in t["movePool"]:
            lines.append(f"    {{{symbol('MOVE_', entry['move'])}, {entry.get('fromLevel', 0)}}},")
        lines += ["};", ""]
        lines.append(f"static const struct NotableRewardEntry {symbol('sNotableRewardPool_', t['slug'])}[] =")
        lines.append("{")
        for entry in t["rewardPool"]:
            lines.append(f"    {{{entry.get('item', 'ITEM_NONE')}, {entry['fromProgress']}}},")
        lines += ["};", ""]
    lines += ["const struct NotableTrainer gNotableTrainers[NOTABLE_TRAINER_COUNT] =", "{"]
    for t in trainers:
        key = symbol("sNotableMovePool_", t["slug"])
        lines += ["    {", f"        .characterId = {symbol('NOTABLE_TRAINER_', t['slug'])},", f"        .startTR = {t['startTR']},", f"        .peakTR = {t['peakTR']},", f"        .archetype = {symbol('NOTABLE_ARCHETYPE_', t['archetype'])},", f"        .homeRegion = {symbol('NOTABLE_REGION_', t['homeRegion'])},", f"        .playStyle = {symbol('NOTABLE_STYLE_', t['playStyle'])},", f"        .traveller = {'TRUE' if t['traveller'] else 'FALSE'},", f"        .aloof = {'TRUE' if t['aloof'] else 'FALSE'},", f"        .bossOmniscient = {'TRUE' if t['bossOmniscient'] else 'FALSE'},", f"        .isDoubleBattle = {'TRUE' if t['doubleBattle'] else 'FALSE'},", "        .roster =", "        {"]
        for slot in t["roster"]:
            fields = [f".species = {symbol('SPECIES_', slot['species'])}"]
            if slot.get("item"):
                fields.append(f".heldItem = {symbol('ITEM_', slot['item'])}")
            if slot.get("ability"):
                fields.append(f".ability = {symbol('ABILITY_', slot['ability'])}")
            if slot.get("nature") is not None:
                fields.append(f".nature = {symbol('NATURE_', slot['nature'])}")
            # As trainerproc does for a mon with no Ball: POKEBALL_COUNT leaves the ball to the
            # trainer class. Left out, the field is 0, which is BALL_STRANGE.
            fields.append(".ball = POKEBALL_COUNT")
            lines.append("            {" + ", ".join(fields) + "},")
        lines += ["        },", "        .levelOffsets = {" + ", ".join(str(s["levelOffset"]) for s in t["roster"]) + "},", f"        .aceMask = {sum((1 << i) for i, s in enumerate(t['roster']) if s['isAce'])},", f"        .buddySlot = {t['buddySlot']},", f"        .movePool = {key},", f"        .movePoolCount = ARRAY_COUNT({key}),", f"        .rewardPool = {symbol('sNotableRewardPool_', t['slug'])},", f"        .rewardPoolCount = ARRAY_COUNT({symbol('sNotableRewardPool_', t['slug'])}),", "    },"]
    lines += ["};", "", "struct NotableEncounterAlias", "{", "    u16 trainerId;", "    u8 characterId;", "};", "", "static const struct NotableEncounterAlias sNotableEncounterAliases[] =", "{"]
    for t in trainers:
        for alias in t["encounterIds"]:
            lines.append(f"    {{{alias}, {symbol('NOTABLE_TRAINER_', t['slug'])}}},")
    lines += ["};", "", "static u8 GetNotableCharacterIdForEncounter(u16 trainerId)", "{", "    switch (trainerId)", "    {"]
    for t in trainers:
        for alias in t["encounterIds"]:
            lines.append(f"    case {alias}:")
        lines.append(f"        return {symbol('NOTABLE_TRAINER_', t['slug'])};")
    lines += ["    default:", "        return NOTABLE_TRAINER_NONE;", "    }", "}", ""]
    registry = ["// Generated from game/tools/notable_trainers/catalog.json. Do not edit by hand.", "",
                "const struct LeagueTrainer gLeagueTrainers[NOTABLE_TRAINER_COUNT] =", "{"]
    for t in trainers:
        league = t["league"]
        registry += ["    {",
                     f"        .characterId = {symbol('NOTABLE_TRAINER_', t['slug'])},",
                     f"        .sourceTrainerId = {league['sourceTrainerId']},",
                     f"        .presentationId = {league['presentationId']},",
                     f"        .objectGraphicsId = {league['objectGraphicsId']},",
                     f"        .enabled = {'TRUE' if league['enabled'] else 'FALSE'},",
                     "    },"]
    registry += ["};", ""]
    return "\n".join(ids), "\n".join(lines), "\n".join(registry)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="validate source and compare committed C output without writing")
    args = parser.parse_args()
    data = json.loads(CATALOG.read_text())
    validate(data)
    ids, table, registry = generate(data)
    voices = generate_voices(data)
    if args.check:
        if (IDS_OUTPUT.read_text() != ids or DATA_OUTPUT.read_text() != table or REGISTRY_OUTPUT.read_text() != registry
                or VOICE_OUTPUT.read_text() != voices):
            raise SystemExit("notable trainer generated data is stale; run tools/notable_trainers/generate.py")
    else:
        IDS_OUTPUT.write_text(ids)
        DATA_OUTPUT.write_text(table)
        REGISTRY_OUTPUT.write_text(registry)
        VOICE_OUTPUT.write_text(voices)
    print(f"{len(data['trainers'])} trainers, {sum(len(t['encounterIds']) for t in data['trainers'])} encounter aliases")


if __name__ == "__main__":
    main()
