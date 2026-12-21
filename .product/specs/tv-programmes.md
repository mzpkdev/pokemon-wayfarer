# TV programmes

PRD: [Televisions](../prds/televisions.md)
Implemented: Yes

## Scope

This spec defines the programmes that can follow the news: which ones exist, what puts each
on the air, how one is picked, and what record mixing does to them. Where a programme sits
in a broadcast belongs to [Televisions](televisions.md). The programmes are the original
game's, with their original texts (`data/text/tv.inc`).

## Behavior

### Airing

After the news, a programme airs when `IsTVProgrammeNext` holds: none has aired on this map
visit, and Gabby and Ty are on the air or some show is active. Then:

1. Gabby and Ty's programme, when it's on the air, comes first.
2. Otherwise `GetRandomActiveShowIdx` picks one active show: it starts at a random filled
   slot and walks back, wrapping, to the first active one.

A programme airs once. When it ends, the show is switched off (`TVShowDone`); it keeps its
slot until a new show of the same kind replaces it. Gabby and Ty leave the air the same way
(`TakeGabbyAndTyOffTheAir`).

A show names the place it was made, and stores whether that place is in Hoenn
(`placeInHoenn`), so the name is right on a TV in any region (`CopyShowPlaceName`).

### Slots

The save holds 25 show slots (`TV_SHOWS_COUNT`): slots 0 to 4 for the player's own
programmes, 5 to 23 for record-mix shows, and the last as scratch space for an interview in
progress. A new show needs a free slot of its group, or an aired show of its kind to replace;
otherwise it isn't made. A show of a kind that hasn't aired yet blocks a new one of that kind.

### Programmes made by playing

These are on the air as soon as they're made, on every TV in every region.

| Programme | Made by |
| --- | --- |
| Gabby and Ty's interview | Beating Gabby and Ty on Route 111, 118 or 120 in Hoenn and giving them an interview. Declining means no programme. The place it names is always in Hoenn. |
| Pokémon Fan Club letter, Fan Club opinions | The reporter at the Pokémon Fan Club in Slateport. |
| Recent happenings | The reporter at the Oceanic Museum in Slateport. |
| The Name Rater show | Changing a nickname at the Name Rater in Slateport or Goldenrod. |
| Bravo Trainer (Pokémon profile) | The interview after a Contest in Lilycove. |
| Bravo Trainer (Battle Tower) | The reporter in the Battle Tower lobby. |
| Trainer Fan Club special | The interviewer at the Trainer Fan Club in Lilycove. |
| Contest lady | Giving Pokéblocks to the lady in Lilycove's Pokémon Center. |

Three programmes of this group come only from playing with another player: Contest live
updates (a link Contest), Three cheers for Pokéblocks (a link Berry Blender win) and Battle
update (a link battle).

### Record-mix shows

These shows are about something the player did. Their game makes the show switched off, and
it only airs in another player's game after mixing records. The player never sees their own.

| Show | Made by |
| --- | --- |
| Pokémon Today | Catching a wild Pokémon and nicknaming it. |
| Pokémon Today (it got away) | A wild battle that ends without a catch after throwing Poké Balls. |
| Today's Smart Shopper | Buying a lot in one shop. |
| Pokémon Angler | More than four bites in a row that all land, or all get away. |
| The World of Masters | Catching 20 or more Pokémon in one day. |
| Today's Rival Trainer | The player's progress, from time to time. |
| Dewford Trend-Watcher Network | Setting Dewford's trendy phrase. |
| Hoenn Treasure Investigators | Finding a hidden item. |
| Find That Gamer! | Playing the Game Corner's slots or roulette. |
| Breaking News TV | Meeting a shiny wild Pokémon. |
| Secret Base Visit | Decorating a secret base. |
| Pokémon Lottery Winner Flash Report | Winning the lottery in Lilycove or Goldenrod. |
| The Pokémon Battle Seminar | A link battle. |
| Trainer Fan Club | Talking to the Trainer Fan Club in Lilycove. |
| Spot the Cuties! | A Pokémon wearing ribbons. |
| Pokémon News: Battle Frontier | A Battle Frontier streak. |
| What's No. 1 in Hoenn Today? | Doing one thing a lot in a day. |
| Secret Base Secrets | Someone visiting a secret base. |
| Safari Fan Club | A visit to the Safari Zone. |

### Record mixing

Record mixing is at the Record Corner, upstairs in a Pokémon Center, as in the original game;
Wayfarer leaves the link code in place
([Legacy multiboot removal](wayfarer-legacy-multiboot-removal.md)). Mixing moves each show
to the other player's game and switches it on there (`ReceiveTvShowsData`). The sender's copy
is deleted, and a show never goes back to the player it's about. The player's own
programmes that were mixed air for the other player too.

A mass outbreak received by mixing is stored but never airs.

### Texts

The texts are the original game's. Some name Hoenn or a Hoenn place in their words, wherever
they air: the Trainer Fan Club special, Dewford Trend-Watcher Network, Hoenn Treasure
Investigators, the Lottery Winner Flash Report and What's No. 1 in Hoenn Today?.

## References

- `src/tv.c`, `data/scripts/tv.inc`, `data/scripts/interview.inc`,
  `data/scripts/gabby_and_ty.inc`, `src/record_mixing.c`.
