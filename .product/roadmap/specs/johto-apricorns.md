# Johto Apricorns

PRD: [Johto Apricorns](../prds/johto-apricorns.md)
Implemented: No

## Scope

The twenty Johto berry trees becoming Apricorn trees, Kurt's ball shop taking
Apricorns, the Bug-Catching Contest's third prize, and the Johto lines that
describe Kurt's ingredients. Kanto and Hoenn berry trees, Kurt's GS Ball chain
and his availability are out of scope.

## Behavior

### Trees

The engine's Apricorn trees (`src/apricorn_tree.c`, `data/scripts/apricorn_tree.inc`,
`OBJ_EVENT_GFX_APRICORN_TREE`) replace the berry tree objects on Johto maps
(`"region": "REGION_JOHTO"`). Each keeps its map and tile. Each tree has its own
id in `include/constants/apricorn_tree.h` and its data in `src/data/apricorns.h`,
with a yield of exactly one (`minimum` = `maximum` = 1). Picked state lives in
`SaveBlock3` (one bit per tree, 20 bits) and clears at the daily reset
(`DailyResetApricornTrees`, `src/clock.c`).

| Map | Tile | Berry tree today | Apricorn |
| --- | --- | --- | --- |
| AzaleaTown_hns | 12,7 | `BERRY_TREE_PECHA_2` | Pink |
| VioletCity_hns | 18,49 | `BERRY_TREE_CHERI_2` | Green |
| Route26_hns | 19,9 | `BERRY_TREE_ROUTE_118_SITRUS_1` | Red |
| Route29_hns | 15,11 | `BERRY_TREE_ORAN_1` | Black |
| Route30_hns | 30,4 | `BERRY_TREE_ROUTE_102_ORAN` | Black |
| Route30_hns | 23,38 | `BERRY_TREE_ORAN_2` | Black |
| Route31_hns | 16,11 | `BERRY_TREE_CHERI_1` | Green |
| Route33_hns | 30,26 | `BERRY_TREE_PECHA_1` | Pink |
| Route35_hns | 11,25 | `BERRY_TREE_PERSIM_1` | Red |
| Route36_hns | 20,13 | `BERRY_TREE_PERSIM_2` | Red |
| Route37_hns | 33,24 | `BERRY_TREE_CHESTO_1` | Yellow |
| Route38_hns | 21,24 | `BERRY_TREE_RAWST_1` | Blue |
| Route39_hns | 12,27 | `BERRY_TREE_RAWST_2` | Blue |
| Route42_hns | 50,21 | `BERRY_TREE_CHESTO_2` | Yellow |
| Route43_hns | 3,27 | `BERRY_TREE_LEPPA_1` | Green |
| Route43_hns | 4,25 | `BERRY_TREE_LEPPA_2` | Pink |
| Route44_hns | 7,10 | `BERRY_TREE_ASPEAR_1` | White |
| Route45_hns | 24,87 | `BERRY_TREE_ASPEAR_2` | White |
| Route46_hns | 9,11 | `BERRY_TREE_LUM_1` | White |
| Route47_hns | 51,8 | `BERRY_TREE_SITRUS_1` | Blue |

A tree whose berry Kurt used to take gets that berry's Apricorn colour (Pecha
was Pink, Cheri Green, Oran Black, Persim Red, Chesto Yellow, Rawst Blue, Aspear
White). The five others are spread to even out the colours: three trees of each,
except Yellow with two.

Route 30 and Route 26 currently share berry tree ids with Hoenn's Route 102 and
Route 118 (and Fuchsia), so picking one empties the other. The Apricorn trees
have ids of their own, which ends the sharing on the Johto side.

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

The shop (`MART_TYPE_KURT`) is otherwise unchanged: it shows the matching
Apricorn's icon and the count held, charges one Apricorn per ball, and hands the
balls over at once. Its berry names (`sKurtCurrentBerry`, `WIN_BERRIES`,
`GetBerryFromBall`) are renamed for Apricorns. Kurt takes no berries.

### Bug-Catching Contest

`sThirdPlaceRewards` (`src/bug_contest.c`) becomes the seven Apricorns, one at
random, replacing the seven berries.

### Item spots

Johto's Regular tier keeps each Apricorn at weight 2
([world items](../../specs/world-items.md)).

### Lines

| Where | Today | After |
| --- | --- | --- |
| Kurt, `KurtsHouse_Text_KurtBallsFromApricorns` | "I make BALLS from BERRIES. Collect them from trees and bring 'em to me." | Apricorns, from the trees on Johto's routes. |
| Kurt, `KurtsHouse_Text_KurtAskYouHaveAnApricorn` | "You have BERRIES for me?" | "You have APRICORNS for me?" |
| Azalea Pokémon Center, `AzaleaPokecenter_Text_PokefanF` | Balls were first made from hollowed-out BERRIES. | APRICORNS. |
| Route 35, `Route35_Text_BirdKeeperBryanAfter` | "Whenever I find a ASPEAR BERRY, I take it to KURT." | "Whenever I find a WHITE APRICORN, I take it to KURT." |
| Violet Trainer School, `VioletCity_TrainerSchool_Text_GameboyKid2` | "BERRIES in the JOHTO region are good for healing and making BALLS. BERRIES in KANTO are good for reducing a POKéMON's stats." | APRICORNS in JOHTO make BALLS; BERRIES in KANTO reduce stats. |
| Radio Tower 1F quiz, question 3 | "KURT… uses apricorns as ingredients?" answered NO | Answered YES. |
| Whitney, `RadioTower1F_Text_Whitney2` | "I thought the answer to the third question was surely apricorns! Oops!" | She thought Kurt used berries. |

## Validation

- A mechanics test: every Johto map has no berry tree and every Apricorn tree
  id is used by exactly one object; Kurt's mapping pairs the seven balls with
  the seven Apricorns; the contest's third prizes are the seven Apricorns.
- A script test: the Radio Tower quiz accepts YES to question 3.
- An E2E check: picking a Johto Apricorn tree gives one Apricorn, the tree is
  empty until the next day, and Kurt turns it into the matching ball.
