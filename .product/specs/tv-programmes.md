# TV programmes

PRD: [Televisions](../prds/televisions.md)
Implemented: Yes

## Scope

This spec defines the programmes that can follow the news: which ones exist, what puts each
on the air and how one is picked. It also defines that the original game's record-mix shows
are gone. Where a programme sits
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

Gabby and Ty's programme names the Hoenn route they were met on, with Hoenn's name for it on
a TV in any region (`CopyShowPlaceName`). The other programmes name no place.

### Slots

The save holds 25 show slots (`TV_SHOWS_COUNT`): slots 0 to 4 for the player's own
programmes, 5 to 23 for the original game's record-mix shows, which Wayfarer doesn't make,
and the last as scratch space for an interview in progress. A new programme needs a free slot,
or an aired programme of its kind to replace; otherwise it isn't made. A programme of a kind
that hasn't aired yet blocks a new one of that kind.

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
| Contest lady | Giving Pokéblocks to the lady in Lilycove's Pokémon Center, on a day she's the Contest lady. |

Three programmes of this group come only from playing with another player: Contest live
updates (a link Contest), Three cheers for Pokéblocks (a link Berry Blender) and Battle
update (a link battle).

### Record mixing

Wayfarer has no record-mix shows. The original game makes a show switched off whenever the
player does something notable, for another player's game to air after mixing records:
Pokémon Today, Today's Smart Shopper, Pokémon Angler, The World of Masters, Today's Rival
Trainer, Dewford Trend-Watcher Network, Hoenn Treasure Investigators, Find That Gamer!,
Breaking News TV, Secret Base Visit, the Lottery Winner Flash Report, The Pokémon Battle
Seminar, Trainer Fan Club, Spot the Cuties!, Pokémon News: Battle Frontier, What's No. 1 in
Hoenn Today?, Secret Base Secrets and Safari Fan Club. In Wayfarer none is made: there is
never a free slot for one (`FindFirstEmptyRecordMixTVShowSlot`), so slots 5 to 23 stay
empty in a new save.

Mixing records still swaps its other records, but leaves TV alone: the player's programmes
aren't switched off (`PrepareExchangePacket`). The packet still carries the TV data, but a
Wayfarer game keeps none of the shows or news it receives (`ReceiveTvShowsData`,
`ReceivePokeNewsData`).

### Texts

The texts are the original game's. The Trainer Fan Club special says "all over HOENN"
wherever it airs.

## References

- `src/tv.c`, `data/scripts/tv.inc`, `data/scripts/interview.inc`,
  `data/scripts/gabby_and_ty.inc`, `src/record_mixing.c`.
