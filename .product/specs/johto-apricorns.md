# Johto Apricorns

PRD: [Johto Apricorns](../prds/johto-apricorns.md)
Implemented: Yes

## Scope

The twenty Johto berry trees becoming Apricorn trees, Kurt's ball shop taking
Apricorns, the Bug-Catching Contest's third prize, and the Johto lines that
describe Kurt's ingredients. Kanto and Hoenn berry trees, Kurt's GS Ball chain
and his availability are out of scope.

## Behavior

### Trees

The engine's Apricorn trees (`src/apricorn_tree.c`, `data/scripts/apricorn_tree.inc`,
`OBJ_EVENT_GFX_APRICORN_TREE`) replace the berry tree objects on Johto maps
(`"region": "REGION_JOHTO"`), each on the tile its berry tree had. Each draws
its Apricorn over the map's fruit tree, hidden while picked; see
[Berry and Apricorn tree looks](regional-tree-looks.md). Each tree has its own
id in `include/constants/apricorn_tree.h` and its data in `src/data/apricorns.h`,
with a yield of exactly one (`minimum` = `maximum` = 1). Picked state lives in
the last field of `SaveBlock3` (one bit per id, 3 bytes), so the fields before
it keep their offsets, and clears at the daily reset (`DailyResetApricornTrees`,
`src/clock.c`). `IsApricornTreePicked` and `SetApricornTreePicked` reject an id
at or past `APRICORN_TREE_COUNT`. The tree says so when it is empty: "There are no APRICORNS… A
new one will grow by tomorrow."

| Map | Tile | Id (`APRICORN_TREE_*`) | Berry tree it replaced | Apricorn |
| --- | --- | --- | --- | --- |
| AzaleaTown_hns | 12,7 | `AZALEA_TOWN` | `BERRY_TREE_PECHA_2` | Pink |
| VioletCity_hns | 18,49 | `VIOLET_CITY` | `BERRY_TREE_CHERI_2` | Green |
| Route26_hns | 19,9 | `ROUTE_26` | `BERRY_TREE_ROUTE_118_SITRUS_1` | Red |
| Route29_hns | 15,11 | `ROUTE_29` | `BERRY_TREE_ORAN_1` | Black |
| Route30_hns | 30,4 | `ROUTE_30_NORTH` | `BERRY_TREE_ROUTE_102_ORAN` | Black |
| Route30_hns | 23,38 | `ROUTE_30_SOUTH` | `BERRY_TREE_ORAN_2` | Black |
| Route31_hns | 16,11 | `ROUTE_31` | `BERRY_TREE_CHERI_1` | Green |
| Route33_hns | 30,26 | `ROUTE_33` | `BERRY_TREE_PECHA_1` | Pink |
| Route35_hns | 11,25 | `ROUTE_35` | `BERRY_TREE_PERSIM_1` | Red |
| Route36_hns | 20,13 | `ROUTE_36` | `BERRY_TREE_PERSIM_2` | Red |
| Route37_hns | 33,24 | `ROUTE_37` | `BERRY_TREE_CHESTO_1` | Yellow |
| Route38_hns | 21,24 | `ROUTE_38` | `BERRY_TREE_RAWST_1` | Blue |
| Route39_hns | 12,27 | `ROUTE_39` | `BERRY_TREE_RAWST_2` | Blue |
| Route42_hns | 50,21 | `ROUTE_42` | `BERRY_TREE_CHESTO_2` | Yellow |
| Route43_hns | 3,27 | `ROUTE_43_SOUTH` | `BERRY_TREE_LEPPA_1` | Green |
| Route43_hns | 4,25 | `ROUTE_43_NORTH` | `BERRY_TREE_LEPPA_2` | Pink |
| Route44_hns | 7,10 | `ROUTE_44` | `BERRY_TREE_ASPEAR_1` | White |
| Route45_hns | 24,87 | `ROUTE_45` | `BERRY_TREE_ASPEAR_2` | White |
| Route46_hns | 9,11 | `ROUTE_46` | `BERRY_TREE_LUM_1` | White |
| Route47_hns | 51,8 | `ROUTE_47` | `BERRY_TREE_SITRUS_1` | Blue |

A tree whose berry Kurt used to take gets that berry's Apricorn colour (Pecha
was Pink, Cheri Green, Oran Black, Persim Red, Chesto Yellow, Rawst Blue, Aspear
White). The five others are spread to even out the colours: three trees of each,
except Yellow with two.

Route 30 and Route 26 used to share berry tree ids with Hoenn's Route 102 and
Route 118 (and Fuchsia), so picking one emptied the other. The Apricorn trees
have ids of their own, so no Johto tree shares its state.

### Kurt

`sKurtBallMappings` (`src/shop.c`) pairs each ball with its Apricorn instead of
a berry:

| Ball | Apricorn |
| --- | --- |
| `ITEM_LEVEL_BALL` | `ITEM_RED_APRICORN` |
| `ITEM_MOON_BALL` | `ITEM_YELLOW_APRICORN` |
| `ITEM_LURE_BALL` | `ITEM_BLUE_APRICORN` |
| `ITEM_FRIEND_BALL` | `ITEM_GREEN_APRICORN` |
| `ITEM_LOVE_BALL` | `ITEM_PINK_APRICORN` |
| `ITEM_FAST_BALL` | `ITEM_WHITE_APRICORN` |
| `ITEM_HEAVY_BALL` | `ITEM_BLACK_APRICORN` |

The shop (`MART_TYPE_KURT`) shows the matching Apricorn's icon and the count
held, prices each ball by its colour ("RED x1"), charges one Apricorn per ball,
and hands the balls over at once. Without one it says "You don't have any RED
APRICORNS."; the confirm line reads "That takes 3 RED APRICORNS.". Kurt takes no
berries.

### Bug-Catching Contest

`sThirdPlaceRewards` (`src/bug_contest.c`) becomes the seven Apricorns, one at
random, replacing the seven berries.

### Item spots

Johto's Regular tier keeps each Apricorn at weight 2
([world items](world-items.md)).

### Lines

| Where | Before | Now |
| --- | --- | --- |
| Kurt, `KurtsHouse_Text_KurtBallsFromApricorns` | "I make BALLS from BERRIES. Collect them from trees and bring 'em to me." | "I make BALLS from APRICORNS. They grow on trees along JOHTO's routes. Bring 'em to me." |
| Kurt, `KurtsHouse_Text_KurtAskYouHaveAnApricorn` | "You have BERRIES for me?" | "You have APRICORNS for me?" |
| Azalea Pokémon Center, `AzaleaPokecenter_Text_PokefanF` | Balls were first made from hollowed-out BERRIES. | The same, with APRICORNS. |
| Route 35, `Route35_Text_BirdKeeperBryanAfter` | "Whenever I find a ASPEAR BERRY, I take it to KURT." | "Whenever I find a WHITE APRICORN, I take it to KURT." |
| Violet Trainer School, `VioletCity_TrainerSchool_Text_GameboyKid2` | "BERRIES in the JOHTO region are good for healing and making BALLS. BERRIES in KANTO are good for reducing a POKéMON's stats." | "APRICORNS grow in JOHTO, and KURT makes BALLS out of them. BERRIES in KANTO are good for reducing a POKéMON's stats." |
| Radio Tower 1F quiz, question 3 | "KURT… uses apricorns as ingredients?" answered NO | "KURT… uses APRICORNS as ingredients?" answered YES. |
| Whitney, `RadioTower1F_Text_Whitney2` | "I thought the answer to the third question was surely apricorns! Oops!" | "I thought KURT made his BALLS out of BERRIES! Oops!" |

## Validation

- `JohtoApricorns` in `tools/johto_story/test_scripts.py`: Johto has no berry
  tree and Kanto keeps its 15; the twenty Apricorn trees have distinct ids 1-20,
  a yield of one, and every colour; Kurt's table pairs the seven balls with the
  seven Apricorns; the contest's third prizes are the seven Apricorns; Kurt and
  Bryan name Apricorns; the Radio Tower quiz is passed with YES to question 3
  and failed with NO.
- `e2e/src/journeys/wayfarer-johto-apricorns.e2e.ts`: the north Route 30 tree
  gives one Black Apricorn, is empty when asked again, and bears again the next
  day; Kurt turns a Pink Apricorn into a Love Ball.
