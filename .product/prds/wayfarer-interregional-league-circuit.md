# Wayfarer interregional League circuit

Implemented: Yes
Specification: [Technical specification](../specs/wayfarer-interregional-league-circuit.md)

The circuit is the three leagues of Wayfarer's open world: the Indigo League,
the Sevii Masters, and the Hoenn League. When and how each league calls, who
fields each lineup, and how events are won and lost are the
[Leagues](leagues.md). This document owns the circuit around them: the stage
identity, the league rooms and the Seven Island entrance, the first-league-win
ceremonies and Hall of Fame handling, Red's unlock, and the Trainer Card league
page.

## Intent

Give Wayfarer's open world a long-term career without requiring the player
to finish one region before exploring another. Badges earned in Kanto, Johto,
and Hoenn advance the same career. Three league destinations turn that career
into a journey while the player remains free to choose their regions, available
Gyms, party, and timing.

Wayfarer is a [sandbox and a forever save](wayfarer.md) and has no ending. No league win, story finale, or
battle ends the game or rolls credits: each milestone is celebrated and the
player walks straight back into the world. The circuit gives the career its
goals, not a finish line.

## Circuit

| Stage | Location | Called by |
| --- | --- | --- |
| Indigo League | Shared Kanto-Johto Indigo Plateau | A Kanto or Johto badge and TR 80 |
| Sevii Masters | Seven Island's battle house, into the HNS rooms | The player being a [Master](sevii-masters.md) |
| Hoenn League | Emerald's League rooms | A Hoenn badge and TR 80 |

Any sanctioned Gym Badge from Kanto, Johto, or Hoenn counts toward the global
total of twenty-four. Badge origin does not change its value. Badges are never
spent or reset, and league participation never gates earning another badge. A
player may collect all twenty-four badges before attempting any league.

New games can start in Johto (New Bark), Hoenn (Littleroot) or Kanto (Pallet).
None of the openings changes the circuit.

### Indigo League

Indigo Plateau is the single League authority shared by Kanto and Johto. It
uses the FRLG room chain (Lorelei's, Bruno's, Agatha's and Lance's halls, then
the Champion's Room) with the lineup [Leagues](leagues.md) selects.

Winning Indigo for the first time grants the one Champion title recognized by
both Kanto and Johto. The win performs one Hall of Fame registration and one
first-league-win ceremony; it is not two league wins merely because two regions
recognize the title.

Blue's Saffron Dojo battle after the first committed Indigo victory is
retired with the Dojo rematch room ([Viridian finale
specification](../specs/frlg-kanto-viridian-finale.md#blue-at-the-saffron-dojo)).

### Sevii Masters

The Masters is an invitational club rather than another regional League. It
uses Seven Island's two-room battle house as the public entrance. The elderly
former Trainer who runs the house reveals its hidden basement to a Master. The
basement leads into the HNS room chain: Will's, Koga's, Bruno's and Karen's
halls, then the Champion's Room. Its identity, lineup, and Gallery are
[Sevii Masters](sevii-masters.md).

The HNS Hall of Fame room is the Masters Gallery. Winning the Masters records a
Masters result and its first-league-win ceremony. It does not grant a regional
Champion title, set a regional game-clear result, award a Champion Ribbon, or
perform Hall of Fame registration.

Sevii travel and local adventures remain independent. The Masters does not
require Celio's repair, Lorelei's Icefall adventure, Trainer Tower, the Rainbow
Pass, a local quest, or another Sevii completion fact.

### Hoenn League and Red

The Hoenn League keeps its Emerald rooms, Hall of Fame, regional Champion
state, and cleanup. Its first league win is a league win like Indigo's: the
Hall of Fame returns the player to Ever Grande City, outside the Pokémon League,
with no credits. The circuit is complete once all three leagues are won, in any order.

Red stays at the Mt. Silver summit. Red becomes available after the player has
won Indigo, the Masters, and Hoenn. Red is the hardest fight in the world, not
its last one, and not a fourth league. Beating him keeps his Hall of Fame and
returns the player to Mt. Silver, outside its Pokémon Center, with no credits.

## State and titles

Circuit stages are not regions. The three first-league-win facts are stored and
dispatched as Indigo, Masters, and Hoenn identities. The Masters is not
`REGION_JOHTO` merely because it uses HNS rooms and opponents; its maps are
Sevii/Kanto for ordinary map, Pokédex, healing, blackout, and story systems.

The Indigo win is the shared source of Kanto and Johto Champion recognition.
Qualification and rewards read one canonical Indigo win, so the result cannot
count twice. The Masters has dedicated state and no Champion meaning. Hoenn
keeps its isolated regional Champion and game-clear state.

All first-league-win writes are atomic with their ceremony and reward handoff.
Repeated completion callbacks cannot duplicate rewards, change another regional
state, or advance the circuit twice.

A replayed league (a win after the first) grants no Hall of Fame registration,
Champion Ribbon, or first-league-win effect. Ordinary battle rewards
are unchanged. Wins add no Trainer Rating; TR follows the badge scale in
[Player Trainer Rating](player-trainer-rating.md).

## Travel and discovery

All twenty-four badges are obtainable before any league win. Regional stories
may have coherent local prerequisites, but an initial Gym challenge never
requires a League or Masters win.

The S.S. ferries ([S.S. ferries](ss-ferries.md)) provide the route into the
interregional transport network. Numbered Sevii islands are independently
available from Vermilion.

The Trainer Card is the complete circuit overview. It shows the badge total out
of twenty-four and every league's state (Locked, Available, Accepted or
Cleared) with its requirement, and "Circuit complete" once all three are won.
The game does not interrupt play with qualification announcements. The Seven
Island caretaker may state the immediate Masters requirement, and each league
may state its own unmet requirement, but NPCs do not repeat the entire
itinerary.

A loss or voluntary exit from the Masters returns the player to the battle
house; a successful ceremony returns the player with access to Seven Island's
harbor and the wider travel network.

## Presentation

Wayfarer never runs the completion credits. Indigo uses its FRLG Hall of Fame
and Champion presentation, and Hoenn its Emerald Hall of Fame; each then
returns the player to the world at its league with no credits. The Masters Gallery
recognizes the winner without calling them a regional Champion. The completed
circuit shows on the Trainer Card.

Challenge names shown to the player are `Indigo League`, `Sevii Masters`, and
`Hoenn League`. The Seven Island building may be called `Masters House`; its
underground space is the `Masters Hall`.

## Constraints

- Kanto, Johto, and Hoenn badge identity and storage are kept. The global badge
  count is a derived total from the twenty-four regional badges.
- Sevii's independent ferry access, stories, regular trainers, encounters,
  services, and Trainer Tower are unchanged.
- The registered Seven Island battle house and HNS League rooms are reused; the
  excluded `SevenIsland_UnusedHouse` is not added.
- Standalone Emerald, FireRed, LeafGreen, and HNS behavior is unchanged.
- The ROM fits the standard 32 MiB and the active reserve policy.

## Playtesting

- Beat Indigo for the first time: one Hall of Fame registration, shared
  Kanto/Johto Champion recognition, wider-world return, and no credits.
- Reach Seven Island before the player is a Master and verify that the island,
  battle house, harbor, local stories, and Trainer Tower remain available while
  the basement stays closed.
- As a Master, traverse the battle house into every HNS room, beat the lineup,
  and verify the Masters Gallery, the dedicated league win, and absence of
  Champion/Hall of Fame side effects.
- Win Hoenn: the Hall of Fame returns the player to Ever Grande City, outside
  the Pokémon League, with no credits, before or after the other two leagues.
- With all three leagues won, beat Red: his Hall of Fame returns the player to
  Mt. Silver, outside its Pokémon Center, with no credits, and blacking out
  afterwards recovers at Mt. Silver, as after a visit to its Pokémon Center.
- Exercise save/load in every room, losses at every opponent, voluntary exits,
  invalid run recovery, repeated ceremony callbacks, and replays of all three
  leagues.
- Confirm no opening, badge award, Hall of Fame return, or unrelated Sevii
  interaction produces an automatic circuit announcement.

## References

- [Technical specification](../specs/wayfarer-interregional-league-circuit.md)
- [Leagues](leagues.md)
- [Runtime foundation](../specs/wayfarer-runtime-foundation.md)
- [Sevii exploration](sevii-exploration-port.md)
- [Sevii Trainer Tower](sevii-trainer-tower.md)
- [FRLG Kanto story port](frlg-kanto-story-on-hns-maps.md)
