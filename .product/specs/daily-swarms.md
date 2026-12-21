# Daily swarms

PRD: [Daily swarms](../prds/daily-swarms.md)
Implemented: Yes

## Scope

This spec defines when and where swarms happen, what a swarm encounter is, and the
species lists. How televisions report them belongs to [Televisions](televisions.md). The level and stage rules it uses belong to
[Wild level scaling](wild-level-scaling.md), and the draws to
[Daily world slots](daily-world-slots.md#deterministic-draws).

## Behavior

### The day's swarms

The code is `src/wayfarer_swarms.c`. There are six regions: Kanto, Johto, Hoenn, Sevii,
Alola and Sinjoh. For each one, two draws decide the day:

1. `roll(DAILY_ROLL_SWARM, region, 0) % 100` under `WILD_SWARM_REGION_CHANCE` (50): the
   region has a swarm today.
2. `roll(DAILY_ROLL_SWARM_PICK, region, 0)` modulo the length of the region's list: which
   entry.

Each entry is equally likely, whatever happened the day before. The draws depend on the
save and its stamped day only, so nothing is saved, and a swarm changes at the first map
load of a new day, like every daily slot. The first day of a new game can have swarms.

### Encounters

On the swarm's map, each land encounter, whether from walking or Sweet Scent, has a 50% chance
(`WILD_SWARM_ENCOUNTER_CHANCE`) to be the swarm. The encounter rate doesn't change.

A swarm rolls like a slot of the map's own table whose stage cap is the listed species:
the place's level with the ordinary spread, the prowler minimum, the young-level limit and
the stage mix. It has its ordinary moves and is always a single battle.

When Repel or Keen Eye turns the swarm away, the map's own table rolls instead. Roaming
Pokémon are still checked first. The wild randomizer doesn't change the species.

### TV news

Every television reports the day's swarms first: see [Televisions](televisions.md#a-broadcast).

### The lists

The lists are in `src/data/wild_swarms.json`.
`tools/wild_encounters/v2/swarms.py` writes `src/data/wild_swarms.h` from them, and the
build stops if an entry breaks a rule:

- the map belongs to the list's region and has a land table;
- the species' evolution line isn't in that table, day or night;
- its [temperament](prowlers.md#prowlers) is allowed in the map's
  [reach](reach-assignments.md): Harmless on a Road, also Fierce in the Wilds, any in the
  Outlands. Species that aren't prowlers are allowed everywhere;
- a species reached by an item, trade or friendship, with no level evolution, is only in
  the Outlands;
- no swarm is in a dungeon or a Safari Zone, and no pair is listed twice.

Two things are checked by hand: the player can walk to the encounter tiles, and the
map's section names the place the news should give. Route 23 fails both, so it has no
swarm.

The species is the stage cap, so a low-level route shows an earlier stage.

#### Kanto

| Place | Reach | Species |
| --- | --- | --- |
| Route 1 | Road | Dodrio |
| Route 3 | Road | Marowak |
| Route 4 | Road | Parasect |
| Route 5 | Road | Rapidash |
| Route 8 | Road | Weezing |
| Route 9 | Wilds | Magmar |
| Route 10 | Wilds | Muk |
| Route 11 | Road | Electrode |
| Route 13 | Road | Slowbro |
| Route 14 | Wilds | Farfetch'd |
| Route 15 | Wilds | Exeggcute |
| Route 21 North | Road | Lickitung |
| Route 22 | Road | Poliwhirl |
| Route 25 | Wilds | Mr. Mime |
| Viridian Forest | Road | Tangela |

#### Johto

| Place | Reach | Species |
| --- | --- | --- |
| Route 26 | Outlands | Girafarig |
| Route 27 | Wilds | Skarmory |
| Route 29 | Road | Ampharos |
| Route 30 | Road | Donphan |
| Route 31 | Road | Xatu |
| Route 32 | Road | Dunsparce |
| Route 33 | Road | Aipom |
| Route 34 | Road | Azumarill |
| Route 35 | Road | Vulpix |
| Route 36 | Road | Smeargle |
| Route 37 | Road | Forretress |
| Route 38 | Road | Lickitung |
| Route 39 | Road | Dodrio |
| Route 42 | Road | Sandslash |
| Route 43 | Road | Murkrow |
| Route 44 | Road | Quagsire |
| Route 45 | Road | Rhydon |
| Route 46 | Road | Marowak |
| Route 47 | Wilds | Gligar |
| Route 48 | Road | Rapidash |
| Ilex Forest | Road | Exeggcute |
| National Park | Wilds | Heracross |
| Ruins of Alph Outside | Wilds | Ditto |

#### Hoenn

| Place | Reach | Species |
| --- | --- | --- |
| Route 101 | Road | Exploud |
| Route 102 | Road | Roselia |
| Route 103 | Road | Manectric |
| Route 104 | Road | Swadloon |
| Petalburg Woods | Road | Ninjask |
| Route 110 | Road | Galvantula |
| Route 111 | Road | Camerupt |
| Route 112 | Road | Lairon |
| Route 113 | Road | Boldore |
| Route 114 | Wilds | Druddigon |
| Route 115 | Road | Medicham |
| Route 116 | Road | Hariyama |
| Route 117 | Road | Masquerain |
| Route 118 | Road | Emolga |
| Route 119 | Road | Amoonguss |
| Route 120 | Wilds | Audino |
| Route 121 | Road | Beheeyem |
| Route 123 | Road | Ferrothorn |
| Jagged Pass | Wilds | Heatmor |

#### Sevii

| Place | Reach | Species |
| --- | --- | --- |
| One Island Kindle Road | Road | Sandaconda |
| One Island Treasure Beach | Wilds | Falinks |
| Two Island Cape Brink | Wilds | Applin |
| Three Island Port | Road | Drednaw |
| Three Island Bond Bridge | Road | Morpeko |
| Three Island Berry Forest | Wilds | Galarian Farfetch'd |
| Five Island Meadow | Wilds | Indeedee |
| Five Island Memorial Pillar | Outlands | Galarian Rapidash |
| Six Island Water Path | Wilds | Cursola |
| Six Island Ruin Valley | Outlands | Wobbuffet |
| Six Island Pattern Bush | Outlands | Heracross |
| Seven Island Sevault Canyon Entrance | Wilds | Galarian Stunfisk |

#### Alola

| Place | Reach | Species |
| --- | --- | --- |
| Melemele Isle | Road | Mudsdale |
| Melemele Isle | Road | Bewear |
| Akala Isle | Wilds | Togedemaru |
| Akala Isle | Wilds | Komala |
| Akala Forest | Wilds | Araquanid |
| Akala Forest | Wilds | Komala |
| Ulaula Isle | Outlands | Mimikyu |
| Ulaula Isle | Outlands | Palossand |
| Poni Isle | Outlands | Minior |
| Poni Isle | Outlands | Drampa |

#### Sinjoh

| Place | Reach | Species |
| --- | --- | --- |
| Route 49 | Wilds | Glalie |
| Route 49 | Wilds | Jynx |
| Sinjoh Ruins | Wilds | Xatu |
| Route 50 | Outlands | Absol |
