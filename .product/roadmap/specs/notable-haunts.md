# Notable haunts (roadmap)

PRD: [Notable haunts](../prds/notable-haunts.md)
Implemented: No

Live doc: [Notable haunts](../../specs/notable-haunts.md). What follows is not in the ROM yet.

## Tuning

Placement's weights, the elite gates, the momentum values, the Handicap
margin, and the [reward pools](../../specs/notable-haunt-reward-pools.md) and
their gates are placeholders. They are tuned in playtesting, with the
[balance report](#balance-report) once it exists.

## Masters partner

Placement's [qualifier 1](../../specs/notable-haunts.md#candidates) leaves out
the resolved Masters partner. No partner is resolved yet, so the qualifier
excludes nobody until [Sevii Masters](../../specs/sevii-masters.md) resolves one.

## Other regions

The catalog in ROM holds the Kanto haunts only, numbered 1 to 22
([Kanto haunts](../../specs/notable-haunts.md#kanto-haunts)). The Johto, Hoenn,
Sevii, and Alola lists below are drafts: none has standing tiles, lost spots
or walk exits worked out yet. Their numbers follow the League plaza, Kanto's
haunt 22. Until they join the catalog, only the
travellers among Johto's and Hoenn's trainers are placed.

### Open haunts in the drafts

With the drafts in the catalog, each region would open one in six of its
active haunts ([open haunts](../../specs/notable-haunts.md#open-haunts)): 3 of
Johto's 18 below TR 120, and 4 of 19 from 120; 3 of Hoenn's 16 below TR 80,
and 3 of 18 from 80; 2 of the islands' 8.

### Next door in Johto and Hoenn

[Qualifier 5](../../specs/notable-haunts.md#candidates) keeps an unbeaten
leader away from the draft haunts next door to their Gym.
In Johto: Falkner is kept from the Trainer School, Sprout Tower, and Union
Cave (off Route 32), Bugsy from Union Cave (off Route 33), Whitney from the
Route 34 Day-Care and the Game Corner, Morty from the Burned Tower and Mt.
Mortar (off Route 42), Pryce from Mt. Mortar, Chuck from the Cianwood shore,
and Jasmine from Moomoo Farm, the Olivine harbour, and the Olivine Café,
each until their badge. Ilex Forest is entered from a gate building in
Azalea, not from a map next to it, so Bugsy may be placed there; the Ruins
of Alph and the Lake of Rage are two edges from Violet and Mahogany, and
Oldale Town two from Petalburg, so they are not next door either. In Hoenn:
Roxanne is kept from the Pokémon School and Petalburg Woods (off Route 104,
which meets both Rustboro and Petalburg), Norman from Petalburg Woods,
Brawly from Granite Cave (off Route 106), Wattson from the Game Corner, the
Route 117 Day-Care, and Trainer Hill (off Route 111), Flannery from the hot
springs and Fiery Path (off Route 112), and Winona from Fortree City, each
until their badge.

### Johto haunts

The Johto list, in catalog order after Kanto's. It is a draft, as Kanto's
was: the tags, quests, and species are content for review, and no Johto
haunt is worked through yet, so standing tiles, exits, and lost spots are
chosen when each one is. Every map exists under `game/data/maps/`. Every
haunt has capacity 1.

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 23 | Cherrygrove City | `CherrygroveCity_hns` | – | – | – | sightsee, relax | public | Courier |
| 24 | Violet Trainer School | `VioletCity_TrainerSchool_hns` | – | – | Violet | study | public | Quiz |
| 25 | Sprout Tower | `SproutTower_1F_hns`, `SproutTower_2F_hns`, `SproutTower_3F_hns` | Grass, Flying | – | – | train | public | Handicap |
| 26 | Ruins of Alph | `RuinsOfAlph_Outside_hns` | Psychic, Rock | – | – | study, sightsee | remote | Catch me one: Smeargle |
| 27 | Union Cave | `UnionCave_1F_hns` | Rock, Ground, Water | – | – | train | remote | Walk with me: from the Route 32 entrance to the Route 33 exit |
| 28 | Ilex Forest | `IlexForest_hns` | Grass, Bug | – | – | sightsee, lie low | remote | Catch me one: Paras |
| 29 | Route 34 Day-Care | `Route34_DayCare_hns` | – | – | – | relax, sightsee | public | Egg sitting |
| 30 | Goldenrod Game Corner | `GoldenrodCity_GameCorner_hns` | – | – | Goldenrod | gamble, sightsee | public | Swap battle |
| 31 | National Park | `NationalPark_Normal_hns`, `NationalPark_BugContest_hns` | Bug, Normal | – | – | relax, sightsee | public | Wanted |
| 32 | Burned Tower | `BurnedTower_1F_hns`, `BurnedTower_B1F_hns` | Ghost, Fire | – | – | lie low, sightsee | remote | Lost something |
| 33 | Moomoo Farm | `Route39_Barn_hns` | Normal | – | – | relax | public | Bring me: a berry |
| 34 | Olivine harbour | `OlivineCity_PortOutside_hns`, `OlivineCity_PortInside_hns` | Water | – | Olivine | sightsee | public | Walk with me, by sea |
| 35 | Olivine Café | `OlivineCity_Cafe_hns` | Water | – | Olivine | relax, sightsee | public | Trade |
| 36 | Cianwood shore | `CianwoodCity_hns` | Fighting | – | Cianwood | train | public | Bring me: a healing item |
| 37 | Johto Safari Zone | `SafariZone_Low_Left_hns` | Normal, Ground | – | – | sightsee | public | Catch me one: Dedenne |
| 38 | Mt. Mortar | `MtMortar_1F_South_hns`, `MtMortar_1F_North_hns`, `MtMortar_2F_hns`, `MtMortar_B1F_hns` | Fighting, Rock | – | – | train | remote | Catch me one: Tyrogue |
| 39 | Lake of Rage | `LakeOfRage_hns` | Water, Dragon | – | – | sightsee, relax | remote | Lost something |
| 40 | Tohjo Falls | `TohjoFalls_Cavern_hns` | Water, Rock | – | – | train, sightsee | remote | One on one |
| 41 | Mt. Silver | `MtSilver_Outside_hns` | Ice, Rock, Dragon | TR 120 | – | train | remote | One on one |

**Who's likely.** On its open days, from the simulator over the live
catalog over days 2 to 1500, filling Kanto, then Johto, Hoenn, and the
islands, with a Johto-start badge order (Falkner, Bugsy, Whitney, Morty,
Chuck, Jasmine, Pryce, Clair). A badge count stands for that many badges in
each region's order at once, an approximation for a player who has
travelled. A range from 0% means the trainer is out of
reach, or kept from the haunt, at first.

| Haunt | Open | Before 8 badges | From 8 badges |
| --- | ---: | --- | --- |
| Cherrygrove City | 16–21% | Whitney 13–48%, Jasmine 10–37%, Falkner 13–26% | Pryce 11–34%, Falkner 13–33%, Whitney 12–25% |
| Violet Trainer School | 17–21% | Falkner 0–72%, Blue 15–59%, Brock 5–15% | Falkner 52–65%, Blue 12–22%, Will 7–12% |
| Sprout Tower | 17–23% | Drake 47–50%, Koga 23%, Will 19–24% at 0 and 1 badges; empty after | empty |
| Ruins of Alph | 17–21% | Blue 18–32%, Giovanni 16–22%, Misty 13–27% | Misty 19–22%, Will 16–23%, Blue 13–23% |
| Union Cave | 17–21% | Chuck 0–35%, Jasmine 12–43%, Giovanni 15–29% | Chuck 20–25%, Jasmine 14–18%, Giovanni 12–21% |
| Ilex Forest | 17–22% | Bugsy 36–63%, Morty 11–31%, Falkner 10–18% | Bugsy 27–49%, Falkner 11–25%, Koga 8–18% |
| Route 34 Day-Care | 16–21% | Jasmine 14–43%, Falkner 12–35%, Pryce 0–34% | Pryce 13–39%, Falkner 9–24%, Whitney 9–25% |
| Goldenrod Game Corner | 16–20% | Falkner 16–59%, Whitney 0–59%, Misty 8–18% | Whitney 40–49%, Falkner 16–32%, Will 8–15% |
| National Park | 17–22% | Whitney 30–48%, Falkner 21–33%, Bugsy 12–23% | Whitney 29–37%, Falkner 28–36%, Bugsy 10–21% |
| Burned Tower | 16–20% | Morty 0–78%, Blue 4–43%, Falkner 6–36% | Morty 58–69%, Koga 8–13%, Falkner 4–14% |
| Moomoo Farm | 16–21% | Whitney 50–73%, Falkner 19–32%, Giovanni 5–8% | Whitney 46–54%, Falkner 19–33%, Pryce 6–16% |
| Olivine harbour | 15–19% | Chuck 0–63%, Misty 15–28%, Falkner 4–45% | Chuck 25–37%, Misty 19–26%, Jasmine 13–21% |
| Olivine Café | 17–21% | Chuck 0–45%, Misty 14–34%, Whitney 5–34% | Jasmine 23–34%, Chuck 15–25%, Misty 13–20% |
| Cianwood shore | 17–21% | Brawly 21–54%, Bugsy 8–43%, Chuck 0–44% | Chuck 43–49%, Brawly 18–23%, Bruno 17–22% |
| Johto Safari Zone | 17–21% | Falkner 21–37%, Whitney 12–23%, Jasmine 9–22% | Falkner 25–30%, Pryce 11–21%, Whitney 11–18% |
| Mt. Mortar | 17–21% | Chuck 0–38%, Brawly 19–42%, Giovanni 12–24% | Chuck 19–28%, Bruno 17–28%, Brawly 18–26% |
| Lake of Rage | 18–22% | Chuck 0–43%, Misty 14–23%, Whitney 4–28% | Drake 15–29%, Chuck 15–25%, Misty 15–22% |
| Tohjo Falls | 16–21% | Chuck 0–47%, Misty 8–26%, Brock 5–16% | Chuck 30–36%, Misty 14–20%, Brock 9–14% |
| Mt. Silver | 20% | – | Clair 27–31%, Drake 13–16%, Giovanni 10–16% |

- **Names.** Two exceed 20 characters and shorten: Violet Trainer School
  to "TRAINER SCHOOL", and Goldenrod Game Corner to "GAME CORNER".
- **Regulars.** Falkner holds the Trainer School, Morty the Burned Tower,
  and Whitney Moomoo Farm and its MILTANK on about half to three quarters of
  their open days once they can, as Erika holds the Celadon rooftop: each
  is still a draw, with others most days ([design rule 4](../../specs/notable-haunts.md#design-rules)).
- **Handicap at Sprout Tower.** The sages' tower is a training ground, and
  "Your whole team against my {ACE}" is a strong trainer's test of a
  beginner ([design rule 1](../../specs/notable-haunts.md#design-rules)). Its pool holds only trainers
  who pass the gate ([fill](../../specs/notable-haunts.md#fill)): at 0 and 1 badges, Drake, Will, Koga,
  and Bruno, who stand 40 to 45 TR ahead; Pryce passes at 0 badges but
  scores nothing here. From 2 badges nobody within reach is far enough
  ahead, and the tower is empty on its open days.
- **Wanted at the National Park** reads the park's land tables, day and
  night pooled. On Bug-Catching Contest days the park loads its contest
  map; recheck that map's tables when the haunt is worked.
- **Catch species** come from the
  [Johto tables](../../specs/johto-encounter-tables.md): Smeargle outside
  the Ruins of Alph (slots 2 and 9 by day, 8 by night), Paras in Ilex
  Forest (by day and night), and Tyrogue on every Mt. Mortar floor (4% to
  5%).
- **Johto Safari Zone** holds Kalos species, so its catch, Dedenne, comes
  from the [Johto Safari tables](../../specs/safari-encounter-tables.md#johto-safari-low-left):
  slot 5 by day and 7 by night in the low-left area, and its trees and
  rocks. It is reached from Cianwood through the Cliff Edge Gate and Routes
  47 and 48, not by an edge, so Chuck may be placed there.
- **Tohjo Falls** is the cave on the old road between the regions. Its
  two Route 27 entrances, (37, 23) and (68, 23), open onto small ledges
  with water between them, so its quest is One on one, which needs no
  Surf ([design rule 5](../../specs/notable-haunts.md#design-rules)). Giovanni is never placed there:
  his last scene stands in the room behind the falls
  ([qualifier 4](../../specs/notable-haunts.md#candidates)).
- **Lake of Rage** has no land table, only Surf, fishing, and trees and
  rocks, so its quest is Lost something, which needs no wild POKéMON
  ([design rule 5](../../specs/notable-haunts.md#design-rules)).
- **Story.** Lance at the Lake of Rage is aloof and never placed there;
  his story copy stands on the Lake while the Mahogany adventure runs.
  Jasmine tends AMPHY at the Lighthouse until the medicine is delivered,
  with her Gym object hidden, so qualifier 4 keeps her out of Olivine's
  haunts and Moomoo Farm meanwhile, and qualifier 5 from then until her
  badge. No haunt stands in the Radio Tower,
  whose takeover the story owns. The Burned Tower's lines never speak of
  the beasts or Eusine ([design rule 2](../../specs/notable-haunts.md#design-rules)).
- **Reach.** Cianwood needs Surf or Fly, and Mt. Silver its own approach;
  before that a trainer drawn there is out of the player's reach, as at
  the Seafoam Islands. Union Cave's walk stays on 1F, from the Route 32
  warp at (32, 7) to the Route 33 warp at (32, 45); recheck it, and Mt.
  Mortar's floors from Route 42, for field moves when they are worked.
- **Cameos.** The HNS Johto leader cameos are retired with the Kanto ones
  ([cameos](../../specs/notable-haunts.md#cameos-and-the-dojo)), ahead of the Johto haunts.

### Hoenn haunts

The Hoenn list, in catalog order after Johto's. It is a draft, like
Johto's: the tags, quests, and species are content for review, and no
Hoenn haunt is worked through yet. Every map exists under
`game/data/maps/`. Every haunt has capacity 1.

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 42 | Oldale Town | `OldaleTown` | – | – | – | sightsee, train | public | Courier |
| 43 | Petalburg Woods | `PetalburgWoods` | Bug, Grass | – | – | sightsee, relax | remote | Catch me one: Shroomish |
| 44 | Rustboro Pokémon School | `RustboroCity_PokemonSchool` | – | – | Rustboro | study, sightsee | public | Quiz |
| 45 | Granite Cave | `GraniteCave_1F` | Rock, Steel, Fighting | – | – | train | remote | Catch me one: Aron |
| 46 | Seashore House | `Route109_SeashoreHouse` | – | – | – | relax, train | public | Swap battle |
| 47 | Slateport market | `SlateportCity` | – | – | – | sightsee, gamble | public | Trade |
| 48 | Mauville Game Corner | `MauvilleCity_GameCorner` | – | – | Mauville | gamble | public | Lost something |
| 49 | Route 117 Day-Care | `Route117_PokemonDayCare` | – | – | – | study, relax | public | Egg sitting |
| 50 | Trainer Hill | `TrainerHill_Entrance` | – | – | – | train | public | Handicap |
| 51 | Fiery Path | `FieryPath` | Fire, Ground | – | – | train | remote | Walk with me: from the south Route 112 entrance to the north one |
| 52 | Lavaridge hot springs | `LavaridgeTown` | Fire, Ground | – | – | relax, sightsee | public | Bring me: a drink |
| 53 | Fortree City | `FortreeCity` | Flying, Bug | – | Fortree | sightsee, relax | public | Bring me: a berry |
| 54 | Mt. Pyre | `MtPyre_1F` | Ghost, Psychic | – | – | lie low, sightsee | remote | Lost something |
| 55 | Hoenn Safari Zone | `SafariZone_South` | Normal, Flying | – | – | sightsee | public | Wanted |
| 56 | Lilycove harbour | `LilycoveCity_Harbor` | Water, Flying | – | – | sightsee, relax | public | Walk with me, by sea |
| 57 | Shoal Cave | `ShoalCave_LowTideEntranceRoom`, `ShoalCave_HighTideEntranceRoom` | Ice, Water | – | – | train | remote | One on one |
| 58 | Hoenn Victory Road | `VictoryRoad_1F` | Rock, Fighting, Dragon, Steel | TR 80 | – | train | remote | One on one |
| 59 | Battle Frontier | `BattleFrontier_OutsideWest` | – | TR 80 | – | train, study | public | Swap battle |

**Who's likely.** On its open days, from the simulator over the live
catalog over days 2 to 1500, filling Kanto, then Johto, Hoenn, and the
islands, with a Hoenn-start badge
order (Roxanne, Brawly, Wattson, Flannery, Norman, Winona, Tate & Liza,
Juan) and a player not from Norman's household. A range from 0% means the
trainer is out of reach, or kept from the haunt, at first.

| Haunt | Open | Before 8 badges | From 8 badges |
| --- | ---: | --- | --- |
| Oldale Town | 16–17% | Norman 14–45%, Brawly 10–22%, Bugsy 9–22% | Sidney 15–23%, Norman 12–20%, Bruno 9–14% |
| Petalburg Woods | 15–16% | Bugsy 33–53%, Roxanne 0–48%, Brock 5–8% | Bugsy 44–53%, Roxanne 25–35%, Will 5–11% |
| Rustboro Pokémon School | 17–19% | Roxanne 0–55%, Wattson 0–34%, Blue 14–53% | Roxanne 36–47%, Wattson 23–35%, Blue 10–15% |
| Granite Cave | 16–19% | Roxanne 11–34%, Bugsy 11–26%, Brawly 0–20% | Bruno 13–20%, Brawly 11–25%, Bugsy 12–19% |
| Seashore House | 17–20% | Roxanne 11–33%, Norman 17–28%, Brawly 12–17% | Sidney 14–21%, Norman 12–20%, Roxanne 12–19% |
| Slateport market | 18–19% | Flannery 34–63%, Winona 30–42%, Brock 3–11% | Flannery 33–52%, Winona 22–35%, Will 8–16% |
| Mauville Game Corner | 18–20% | Flannery 22–59%, Winona 25–49%, Wattson 0–52% | Wattson 50–54%, Winona 25–27%, Flannery 21–25% |
| Route 117 Day-Care | 15–17% | Roxanne 27–66%, Blue 18–36%, Wattson 0–34% | Wattson 31–53%, Roxanne 17–23%, Blue 9–21% |
| Trainer Hill | 18–21% | Bruno 35%, Sidney 35%, Drake 30% at 0 badges; Bruno 55% and Drake 45% at 1; empty after | empty |
| Fiery Path | 16–18% | Giovanni 16–27%, Norman 7–29%, Blue 6–21% | Flannery 16–27%, Giovanni 12–21%, Drake 8–19% |
| Lavaridge hot springs | 17–19% | Roxanne 5–48%, Giovanni 18–25%, Flannery 0–48% | Flannery 29–46%, Giovanni 11–20%, Brock 12–18% |
| Fortree City | 16–18% | Bugsy 10–43%, Roxanne 4–48%, Winona 0–48% | Winona 46–57%, Drake 10–20%, Bugsy 6–13% |
| Mt. Pyre | 17–19% | Phoebe 0–76%, Juan 4–47%, Brawly 6–31% | Phoebe 57–67%, Will 7–16%, Misty 8–12% |
| Hoenn Safari Zone | 17–19% | Norman 22–46%, Winona 17–47%, Giovanni 5–11% | Norman 22–29%, Winona 18–27%, Drake 17–24% |
| Lilycove harbour | 16–18% | Winona 18–43%, Juan 21–42%, Roxanne 4–19% | Juan 16–26%, Winona 15–26%, Drake 12–25% |
| Shoal Cave | 15–18% | Juan 26–64%, Norman 9–24%, Sidney 0–26% | Juan 27–42%, Sidney 17–32%, Norman 8–13% |
| Hoenn Victory Road | 18% | – | Bruno 7–15%, Brawly 8–16%, Juan 8–15% |
| Battle Frontier | 16% | – | Norman 13–26%, Blue 7–17%, Sidney 6–19% |

- **Names.** Two exceed 20 characters and shorten: Rustboro Pokémon
  School to "POKéMON SCHOOL", and Lavaridge hot springs to "HOT SPRINGS".
  "MAUVILLE GAME CORNER" fits at exactly 20. Two take the region's name,
  since Kanto has a place of the same name and Courier names the haunt:
  "HOENN SAFARI ZONE" and "HOENN VICTORY ROAD".
- **Regulars.** Phoebe holds Mt. Pyre, where she trained, on 51% to 76%
  of its open days once she is in reach, and Wattson the Game Corner and
  Winona Fortree on about half, as Morty holds the Burned
  Tower; each is still a draw ([design rule 4](../../specs/notable-haunts.md#design-rules)).
- **Retags for rule 4.** The first draft had Flannery at the hot springs
  and Phoebe at Mt. Pyre on 82% to 87% of open days, Juan on every Water
  haunt, and Roxanne holding Oldale and the Day-Care: the hot springs
  dropped Lavaridge as hometown and gained Ground and sightsee, Mt. Pyre
  gained Psychic and sightsee, the Seashore House and Slateport market
  lost Water, Oldale traded relax for train, and the Day-Care relax and
  sightsee for study and relax.
- **Handicap at Trainer Hill.** A training tower is where "Your whole team
  against my {ACE}" belongs ([design rule 1](../../specs/notable-haunts.md#design-rules)). As at
  Sprout Tower, its pool holds only trainers who pass the gate: Bruno,
  Sidney, and Drake at 0 badges, Drake and Bruno at 1, and nobody after.
- **Swap battle at the Battle Frontier.** The Battle Factory's rental
  battles are the Frontier's own game, so the trainer's twist, the two
  trading POKéMON, is the place's. It is elite (TR 80), as the Frontier
  opens to league-level players, and public, so no aloof trainer goes
  there.
- **Wanted at the Hoenn Safari Zone** reads the
  [Hoenn Safari tables](../../specs/safari-encounter-tables.md#hoenn-safari-south),
  which hold Kalos species, so the trainer's pick is worked out from them,
  day and night pooled.
- **Catch species** come from the
  [Hoenn tables](../../specs/hoenn-encounter-tables.md): Shroomish in
  Petalburg Woods (slot 2 by day and night, and 6 by day) and Aron on Granite
  Cave 1F (slot 6 by day, 7 by night). Shoal Cave's land and surf tables
  exist only at low tide, so its quest is One on one, which needs no wild
  POKéMON ([design rule 5](../../specs/notable-haunts.md#design-rules)).
- **Story.** No haunt stands in Sootopolis, whose weather crisis the
  story owns, or in Meteor Falls, whose first room holds the Team Magma
  scene; Mt. Pyre's haunt is 1F, below the summit where the orbs are
  taken. Steven's rooms in Granite Cave and Meteor Falls and his Space
  Center scene are his story's. He, Wallace, and Glacia are aloof, so in
  Hoenn only the Hoenn Victory Road can draw them: Steven on 4% to 10% of its open
  days at 11 to 15 and 18 to 23 badges, when his TR is in reach. Wallace
  and Glacia never, since no ace of theirs fits its themes. Tate & Liza
  are not placed at haunts.
- **Reach.** Mt. Pyre and Shoal Cave need Surf, and the Hoenn Victory
  Road Waterfall; before that a trainer drawn there is out of
  the player's reach. Fiery Path's walk runs between its two Route 112
  warps, (26, 36) and (26, 4); recheck it for Strength boulders when it is
  worked.
- **Empty early.** At 0 badges Petalburg Woods is empty on 38% of its open
  days and the Pokémon School on 35%: Roxanne and Norman are kept away
  until their badges, and few others are in reach yet.
- **Hoenn Victory Road's themes.** Its draft has four theme types, one over
  the zero-to-three rule; one goes when Hoenn is worked through.

### Sevii and Alola haunts

The islands' list, in catalog order after Hoenn's: six Sevii haunts, then
two in Alola. It is a draft, like Johto's and Hoenn's. Every map exists
under `game/data/maps/`; Sevii uses the FRLG port's maps. Every haunt has
capacity 1.

Nobody's home region is Sevii or Alola. Sevii's haunts draw Kanto's
trainers as well as travellers, since the islands are Kanto's
([qualifier 2](../../specs/notable-haunts.md#candidates)); Alola's draw travellers only, on holiday at
the S.S. Anne's secret stop ([S.S. ferries](../../prds/ss-ferries.md)).
Both are reached by ship, and they open as one group
([open haunts](../../specs/notable-haunts.md#open-haunts)).

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | Ember Spa | `OneIsland_KindleRoad_EmberSpa_Frlg` | Fire, Rock | – | – | relax, sightsee | public | Egg sitting |
| 61 | Treasure Beach | `OneIsland_TreasureBeach_Frlg` | Water, Ground | – | – | sightsee, relax | remote | Lost something |
| 62 | Cape Brink | `TwoIsland_CapeBrink_Frlg` | Normal, Grass, Electric | – | – | sightsee, relax | remote | Catch me one: Wooloo |
| 63 | Resort Gorgeous | `FiveIsland_ResortGorgeous_Frlg` | Water | – | – | gamble, sightsee | public | Trade |
| 64 | Trainer Tower | `SevenIsland_TrainerTower_Frlg` | – | – | – | train | public | Courier |
| 65 | Tanoby Ruins | `SevenIsland_TanobyRuins_Frlg` | Rock, Psychic | – | – | study | remote | Quiz |
| 66 | Melemele beach | `MelemeleIsle_hns` | Water, Normal | – | – | relax, train | public | Bring me: a drink |
| 67 | Akala Forest | `Akala_Forest_hns` | Grass, Bug | – | – | sightsee, train | remote | Catch me one: Fomantis |

**Who's likely.** On its open days, from the same simulator run as
Johto's and Hoenn's, with a Kanto-start badge order.

| Haunt | Open | Before 8 badges | From 8 badges |
| --- | ---: | --- | --- |
| Ember Spa | 25% | Blaine 0–75%, Blue 10–45%, Giovanni 7–21% | Blaine 48–57%, Giovanni 14–21%, Blue 11–16% |
| Treasure Beach | 24% | Giovanni 15–28%, Lorelei 0–53%, Brock 5–16% | Lorelei 36–50%, Drake 7–18%, Giovanni 9–17% |
| Cape Brink | 26% | Erika 37–49%, Lt. Surge 39–47%, Giovanni 5–11% | Lt. Surge 43–51%, Erika 27–35%, Giovanni 6–11% |
| Resort Gorgeous | 23% | Lt. Surge 9–68%, Blaine 0–54%, Lorelei 0–45% | Lorelei 41–52%, Blaine 11–26%, Lt. Surge 11–21% |
| Trainer Tower | 26% | Brawly 12–29%, Bugsy 16–24%, Bruno 0–34% | Lorelei 18–28%, Brawly 14–24%, Bruno 12–25% |
| Tanoby Ruins | 26% | Blue 32–52%, Brawly 12–22%, Giovanni 9–20% | Blue 36–44%, Giovanni 9–19%, Brawly 9–14% |
| Melemele beach | 24% | Brawly 17–26%, Bugsy 13–22%, Giovanni 11–25% | Bruno 16–25%, Giovanni 13–20%, Brawly 11–20% |
| Akala Forest | 25% | Bugsy 16–31%, Brawly 14–24%, Bruno 0–21% | Bugsy 28–34%, Bruno 12–19%, Brawly 12–20% |

- **Names.** All fit in 20 characters: "EMBER SPA", "TREASURE BEACH",
  "CAPE BRINK", "RESORT GORGEOUS", "TRAINER TOWER", "TANOBY RUINS",
  "MELEMELE BEACH", and "AKALA FOREST".
- **Open more often.** The islands open 2 of their 8 haunts a day, so each
  is open on about a quarter of days, more than a mainland haunt; a ship
  ride away, they are still seldom where the player is.
- **Regulars.** Blaine holds the Ember Spa on 48% to 75% of its open days
  once he is in reach, Lorelei Treasure Beach and Resort Gorgeous on 36% to
  53%, and Lt. Surge and Erika share Cape Brink; each is still a draw
  ([design rule 4](../../specs/notable-haunts.md#design-rules)). The first draft, with Fire alone at the
  spa, Grass and Normal at the cape, and relax at the resort, had Blaine,
  Erika, and Lorelei on 70% to 85%.
- **Alola early.** Before 4 badges the two Alola haunts are empty on 37%
  to 49% of their open days, since only travellers can be drawn there and
  few are in reach; at 4 badges on 12% to 14%, and from 5 on 5% or less.
- **Catch species.** Cape Brink's Wooloo is slot 1 by day and 2 by night
  in its [Sevii table](../../specs/sevii-encounter-tables.md#cape-brink),
  which holds Galar species, and Akala Forest's Fomantis slot 2 by day
  and night in the
  [Alola tables](../../specs/alola-encounter-tables.md#akala-forest).
  Tanoby Ruins has only Surf and fishing tables, so its quest is a Quiz
  ([design rule 5](../../specs/notable-haunts.md#design-rules)).
- **Story.** No haunt stands on Four or Six Island, where Blue's rival
  scene plays; in Icefall Cave, Lorelei's rescue; on Mt. Ember, Moltres's;
  in Berry Forest, where Lostelle is lost; in Lost Cave, Selphy's; or on
  Five Isle Meadow, where Rockets stand outside the Warehouse until it is
  cleared. Resort Gorgeous's Trade is the
  trainer's own; Selphy's requests stay hers. Trainer Tower's haunt is the
  island outside it, not the Masters club under the battle house, where
  partners never appear at a haunt.
- **Reach.** Vermilion's sailor sails to the Sevii Islands with no
  ticket, and Alola is reached on the S.S. Anne, with the Ticket, or by
  the Route 13 boat. Resort Gorgeous is past the Water Labyrinth and needs
  Surf; Treasure Beach, Cape Brink, and Tanoby Ruins are reached on foot
  from their islands' docks.
- **Courier at Trainer Tower.** Sevii counts as Kanto, so a Kanto trainer
  at a Sevii haunt is at home for [Courier](../../specs/notable-haunts.md#courier) and sends the parcel
  to a Kanto trainer placed right now. The tower draws Brawly, Bugsy,
  Drake, and Will, travellers from Johto and Hoenn, on 43% to 53% of its
  open days at every badge count, and they are away from home: with the
  S.S. Ticket, the parcel can go to a Gym Leader in their region, so the
  islands send the player abroad too. Sevii needs no Ticket, so without it
  the parcel stays in Kanto. The Ember Spa drew Johto and Hoenn
  travellers on 5% or less, so it holds Egg sitting instead: a hot spring
  is a fair place to be handed an egg to keep warm, though the proposal,
  as everywhere, names no place.

## Balance report

Informational. The
[explorer](../../../devtools/ui/README.md#trainer-balance-explorer) is to show,
for a chosen world progress, day, accepted lineup, and partner: each
trainer's momentum and candidate haunts (with the reach band), each haunt's
score table and draw weights, the open haunts and fill order, and the
placement, plus a sweep over world progress 0-160 and days 1-3000 showing
how often each haunt is open and, on its open days, how often each trainer
holds it. For each
Wanted haunt it also shows every candidate's wanted species and offer, and
flags pairs with [no fair offer](../../specs/notable-haunts.md#no-fair-offer). It asserts no target.
It is not built yet ([Later](#later)).

**Handicap margin.** For each world progress the report shows which
trainers pass the Handicap [gate](../../specs/notable-haunts.md#the-gate), and for each the ace's level
against the player's level cap, so the margin is tuned with numbers toward
"humbling but fair and beatable". The ace's level is `teamLevel` at the
trainer's TR, and the cap is the
[v0 level cap curve](../../specs/trainer-rating-party-progression.md#level-cap-curve)
at the player's. At the gate itself (trainer TR exactly the player's plus
the margin), the placeholder anchors give:

| Player TR | Level cap | Margin 30 | Margin 40 | Margin 50 |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 15 | Lv 19 (+4) | Lv 25 (+10) | Lv 28 (+13) |
| 20 | 20 | Lv 28 (+8) | Lv 30 (+10) | Lv 33 (+13) |
| 40 | 25 | Lv 33 (+8) | Lv 35 (+10) | Lv 39 (+14) |
| 60 | 30 | Lv 39 (+9) | Lv 43 (+13) | Lv 46 (+16) |
| 80 | 35 | Lv 46 (+11) | Lv 50 (+15) | Lv 56 (+21) |
| 100 | 43 | Lv 56 (+13) | Lv 63 (+20) | Lv 69 (+26) |
| 120 | 50 | Lv 69 (+19) | Lv 75 (+25) | Lv 75 (+25) |
| 140 | 63 | Lv 75 (+12) | Lv 75 (+12) | Lv 75 (+12) |
| 160 | 75 | Lv 75 (0) | Lv 75 (0) | Lv 75 (0) |

The anchors are the code's: the level cap
(`sTrainerRatingSoftLevelCapsV0` in
[trainer_rating.c](../../../game/src/trainer_rating.c)) and `teamLevel`
(`sTeamLevel` in [notable_trainers.c](../../../game/src/notable_trainers.c)),
which tops out at Lv 75 from TR 160. At margin 40 the ace sits 10 to 25
levels above the cap through most of the journey, before its +1 aura;
past TR 120 the Lv 75 ceiling shrinks the gap, so the aura and the smartest AI carry the handicap at the end.
The gate is only a floor, and the Handicap haunt's widened
[reach band](../../specs/notable-haunts.md#candidates) is the ceiling: a placed trainer is at most 70 TR
ahead. Agatha (TR 95) can't be placed at one before world progress 30, nor
Lance (TR 200) before 130, so neither faces a new save.

## Open questions

- Whether a trainer whose received filler the player no longer has should
  ever offer something else: today every Trade or Wanted haunt they stand
  at answers `NOT_READY` ([trade-back](../../specs/notable-haunts.md#trade-back)).
- Whether placement should steer a trainer with
  [no fair offer](../../specs/notable-haunts.md#no-fair-offer) away from a Wanted haunt, as Drake on
  Route 1 would be, instead of leaving its quest unavailable.
- Whether a later stage of the wanted species' line should count at a
  Wanted haunt: Misty at the Cerulean Cape wants HORSEA, so a fished
  SEADRA doesn't ([Wanted examples](../../specs/notable-haunts.md#wanted-examples)).
- Whether sixteen traded-slot records are enough, or the pool should hold
  one per placeable trainer ([saved state](../../specs/notable-haunts.md#saved-state)).
- Whether a follower NPC turns regular trainer battles on the way into
  partner battles; the design assumes it doesn't.

## Later

- **Situations:** "The coach" (a trainer training the player's POKéMON),
  two trainers in one haunt, "Show me" (the player shows a POKéMON rather
  than handing it over), services, and challenge battles with conditions.
- **Item swaps** at haunts.
- **Trade value overrides**, only if playtest shows abuse: per-species line
  values for outliers such as Shuckle, whose base stat total outruns its
  use.
- **Access:** haunts gated by a key item, an HM, or a story beat, beyond
  the elite gate.
- **Gifts from the roster:** a friend giving the player a POKéMON of their
  own line.
- **More friendship sources:** gifts, tag battles beside a trainer, and
  partnering ([friendship](../../specs/notable-trainers.md#friendship)).
- **Gym Leader rematches at their own Gym.** Retiring the Dojo rematch room
  leaves Kanto and Johto leaders with no rematch. The planned home is the
  leader's own Gym: after the badge, once a day, the leader offers a
  rematch on the spot at their rematch encounter, resolved from their TR,
  and pays prize money, not Battle Points. Most HNS Gym scripts already
  carry an unused rematch line. A leader far above the player answers
  `NOT_YET`, or is gated on the reach band. Giovanni's Gym is shut after his
  finale and Blaine's is FRLG Cinnabar's, so both need their own handling.
  That handling would bring Blue's post-Indigo battle back as Viridian's
  rematch, which changes the Viridian finale's rules: today Blue is absent
  from the Viridian Gym, and no Blue successor or Gym rematch follows
  Giovanni ([Viridian finale](../../specs/frlg-kanto-viridian-finale.md)).
  Rematches at haunts or at other rematch spots stay open too, where
  `NOT_YET` could gate a trainer whose first fight is still ahead.
- **Gossip at haunts:** a friend telling the player where another trainer
  is, led in by `NEWS`.
- **Other regions:** worked Johto, Hoenn, Sevii, and Alola haunts, and
  Tate &
  Liza at haunts.
- **Explorer support** for the [balance report](#balance-report).
- **Favourite species for Wanted:** a per-trainer override of the derived
  wanted species for canon moments, such as Brock's existing Rhyhorn trade.
- **A worked Wanted haunt**, and its place in the
  [Kanto list](../../specs/notable-haunts.md#kanto-haunts). Johto's draft has a place for it, the
  National Park ([Johto haunts](#johto-haunts)), and Hoenn's the Safari
  Zone ([Hoenn haunts](#hoenn-haunts)). Wanted needs an outdoor haunt with
  wild tables. Kanto's Handicap haunt is the
  [League plaza](../../specs/notable-haunts.md#worked-example-league-plaza).
- **Lesson learnability through every predecessor:** a lesson follows the
  move pool's predecessor table, which leaves out some baby links (Pichu
  before Pikachu) and some forms, so a move only a missing predecessor
  learns doesn't count yet.
- **"Show me a hatchling":** a cheap variant of
  [Egg sitting](../../specs/notable-haunts.md#egg-sitting) with no egg handed over: the player shows any
  POKéMON of the trainer's type that they hatched (met level 0, the
  player's OT ID), as Catch me one's showing works.
- **Eggs as reward-pool entries:** a third entry type beside items and
  lessons, such as a Close friend's egg of their buddy's line: a Dratini
  egg from Lance, after HGSS's Dratini gift.
- **More Courier hint sources:** phone calls to the sender, gossip at
  haunts, a Gym guide's "out at {PLACE}", and routines the player can
  learn. Once real travel exists, `{PLACE}` can become "heading toward
  {PLACE}" while the recipient is on the move ([Courier](../../specs/notable-haunts.md#courier)).
- **Travel between haunts:** trainers walking to their haunts instead of
  being placed, following routines with a per-place cap of two or three,
  built on the world simulation's two-layer model.
- **More item kinds** for Bring me, and a Bag screen that lists only the
  kind's items instead of refusing the rest in place.
- **Two-on-one Handicap:** a variant format in which two of the player's
  POKéMON battle the lone ace at once, as a double battle against a
  one-POKéMON team. The engine appears to support it but it is untested
  ([Handicap engine](../../specs/notable-haunts.md#handicap-engine)).
- **Last stand:** the reverse of [Handicap](../../specs/notable-haunts.md#handicap): one of the
  player's POKéMON against the trainer's full team.
- **Gossip about handicap wins:** other trainers, phone calls, and the
  trainer card reading the [handicap beaten](../../specs/notable-haunts.md#saved-state) bit.
- **Short OT names:** an optional per-trainer OT name for the few names
  longer than the OT field's seven characters (GIOVANNI, LT.SURGE,
  FLANNERY), which a [Trade](../../specs/notable-haunts.md#trade)'s POKéMON
  keeps for good and a [Swap battle](../../specs/notable-haunts.md#swap-battle-engine)'s
  ace, living only in battle, barely shows. Today the name is cut.
