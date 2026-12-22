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

Every television reports its own region's swarm of the day first: see [Televisions](televisions.md#a-broadcast).

### The lists

The lists are in `src/data/wild_swarms.json`.
`tools/wild_encounters/v2/swarms.py` writes `src/data/wild_swarms.h` from them, and the
build stops if an entry breaks a rule:

- the map belongs to the list's region and has a land table;
- the species' evolution line isn't in that table, day or night;
- it's a visitor or a local rarity (`check` in `swarms.py`):
  - a **visitor**'s line lives nowhere in the region, counting its Safari Zone and the
    Bug-Catching Contest. It isn't a [prowler](prowlers.md#prowlers), and it has at least
    10% (`VISITOR_HOME_SHARE`) of one grass table in another region, outside the Safari
    Zones and the Bug-Catching Contest. So a visitor is an ordinary Pokémon at home, never
    a prize or a reserve's;
  - a **local rarity**'s line has at most 5% (`RARITY_SHARE`) of every table in the
    region: grass, water, Rock Smash and Headbutt, and each rod on its own;
  - a share is the weight of the line's slots in one table, day or night, as the engine
    rolls them. Every rod rolls all ten fishing slots with its weights from
    `src/data/standard_rod_fishing.json`, where no slot is under 9% on the Super Rod, so a
    Pokémon you can fish for in a region is never rare there. A line counts its babies, so
    Mime Jr. counts for Mr. Mime;
- its [temperament](prowlers.md#prowlers) is allowed in the map's
  [reach](reach-assignments.md): Harmless on a Road, also Fierce in the Wilds, any in the
  Outlands. Species that aren't prowlers are allowed everywhere;
- a species reached by an item, trade or friendship, with no level evolution, is only in
  the Outlands;
- no swarm is in a dungeon or a Safari Zone, and no pair is listed twice.

Two things are checked by hand: the player can walk to the encounter tiles, and the
map's section names the place the news should give. Route 23 fails both, so it has no
swarm.

About two in three entries are visitors, and a test keeps their share between 60% and
75% (`tools/wild_encounters/tests/test_swarms.py`). A visitor saves a trip to another
region for a Pokémon that's common there. A local rarity is easier to find on its swarm
day than anywhere else in the region.

The species is the stage cap, so a low-level route shows an earlier stage. A visitor's
cap is the highest stage that tables outside the region have, or the stage before it where
the map's reach doesn't allow that evolution. The Kind column names a visitor's home: the region where its
line has its biggest share of a grass table.

#### Kanto

| Place | Reach | Species | Kind |
| --- | --- | --- | --- |
| Route 1 | Road | Linoone | Visitor from Hoenn |
| Route 3 | Road | Aggron | Visitor from Hoenn |
| Route 4 | Road | Copperajah | Visitor from Sevii |
| Route 5 | Road | Stoutland | Visitor from Hoenn |
| Route 8 | Road | Thievul | Visitor from Sevii |
| Route 9 | Wilds | Tauros | Rare here |
| Route 10 | Wilds | Manectric | Visitor from Hoenn |
| Route 11 | Road | Gumshoos | Visitor from Alola |
| Route 13 | Road | Altaria | Visitor from Hoenn |
| Route 14 | Wilds | Farfetch'd | Rare here |
| Route 15 | Wilds | Pinsir | Rare here |
| Route 21 North | Road | Eevee | Rare here |
| Route 22 | Road | Mightyena | Visitor from Hoenn |
| Route 25 | Wilds | Mr. Mime | Rare here |
| Viridian Forest | Road | Galvantula | Visitor from Hoenn |

#### Johto

| Place | Reach | Species | Kind |
| --- | --- | --- | --- |
| Route 26 | Outlands | Girafarig | Rare here |
| Route 27 | Wilds | Stantler | Rare here |
| Route 29 | Road | Greedent | Visitor from Sevii |
| Route 30 | Road | Toucannon | Visitor from Alola |
| Route 31 | Road | Lurantis | Visitor from Alola |
| Route 32 | Road | Lombre | Visitor from Hoenn |
| Route 33 | Road | Breloom | Visitor from Hoenn |
| Route 34 | Road | Plusle | Visitor from Hoenn |
| Route 35 | Road | Boltund | Visitor from Sevii |
| Route 36 | Road | Kadabra | Rare here |
| Route 37 | Road | Gothitelle | Visitor from Hoenn |
| Route 38 | Road | Dubwool | Visitor from Sevii |
| Route 39 | Road | Mudsdale | Visitor from Alola |
| Route 42 | Road | Gurdurr | Visitor from Hoenn |
| Route 43 | Road | Liepard | Visitor from Hoenn |
| Route 44 | Road | Abomasnow | Visitor from Sinjoh |
| Route 45 | Road | Rhydon | Rare here |
| Route 46 | Road | Boldore | Visitor from Hoenn |
| Route 47 | Wilds | Magcargo | Rare here |
| Route 48 | Road | Flygon | Visitor from Hoenn |
| Ilex Forest | Road | Shiinotic | Visitor from Alola |
| National Park | Wilds | Heracross | Rare here |
| Ruins of Alph Outside | Wilds | Claydol | Visitor from Hoenn |

#### Hoenn

| Place | Reach | Species | Kind |
| --- | --- | --- | --- |
| Route 101 | Road | Pidgeot | Visitor from Kanto |
| Route 102 | Road | Furret | Visitor from Johto |
| Route 103 | Road | Ampharos | Visitor from Johto |
| Route 104 | Road | Jumpluff | Visitor from Johto |
| Petalburg Woods | Road | Ariados | Visitor from Johto |
| Route 110 | Road | Magnezone | Visitor from Kanto |
| Route 111 | Road | Sandaconda | Visitor from Sevii |
| Route 112 | Road | Rapidash | Visitor from Johto |
| Route 113 | Road | Centiskorch | Visitor from Sevii |
| Route 114 | Wilds | Druddigon | Rare here |
| Route 115 | Road | Mienshao | Rare here |
| Route 116 | Road | Machamp | Visitor from Kanto |
| Route 117 | Road | Ledian | Visitor from Johto |
| Route 118 | Road | Emolga | Rare here |
| Route 119 | Road | Gloom | Visitor from Johto |
| Route 120 | Wilds | Audino | Rare here |
| Route 121 | Road | Persian | Visitor from Johto |
| Route 123 | Road | Ferrothorn | Rare here |
| Jagged Pass | Wilds | Zangoose | Rare here |

#### Sevii

| Place | Reach | Species | Kind |
| --- | --- | --- | --- |
| One Island Kindle Road | Road | Camerupt | Visitor from Hoenn |
| One Island Treasure Beach | Wilds | Ribombee | Rare here |
| Two Island Cape Brink | Wilds | Cramorant | Rare here |
| Three Island Port | Road | Unfezant | Visitor from Hoenn |
| Three Island Bond Bridge | Road | Grumpig | Visitor from Hoenn |
| Three Island Berry Forest | Wilds | Tsareena | Visitor from Alola |
| Five Island Meadow | Wilds | Indeedee | Rare here |
| Five Island Memorial Pillar | Outlands | Duraludon | Rare here |
| Six Island Water Path | Wilds | Toxicroak | Visitor from Sinjoh |
| Six Island Ruin Valley | Outlands | Beheeyem | Visitor from Hoenn |
| Six Island Pattern Bush | Outlands | Swadloon | Visitor from Hoenn |
| Seven Island Sevault Canyon Entrance | Wilds | Krookodile | Visitor from Hoenn |

#### Alola

| Place | Reach | Species | Kind |
| --- | --- | --- | --- |
| Melemele Isle | Road | Granbull | Visitor from Johto |
| Melemele Isle | Road | Swellow | Visitor from Hoenn |
| Akala Isle | Wilds | Spinda | Visitor from Hoenn |
| Akala Isle | Wilds | Komala | Rare here |
| Akala Forest | Wilds | Butterfree | Visitor from Kanto |
| Akala Forest | Wilds | Komala | Rare here |
| Ulaula Isle | Outlands | Dusknoir | Visitor from Hoenn |
| Ulaula Isle | Outlands | Hatterene | Visitor from Sevii |
| Poni Isle | Outlands | Minior | Rare here |
| Poni Isle | Outlands | Corviknight | Visitor from Sevii |

#### Sinjoh

| Place | Reach | Species | Kind |
| --- | --- | --- | --- |
| Route 49 | Wilds | Glalie | Rare here |
| Route 49 | Wilds | Coalossal | Visitor from Sevii |
| Sinjoh Ruins | Wilds | Reuniclus | Visitor from Hoenn |
| Route 50 | Outlands | Bisharp | Visitor from Hoenn |
