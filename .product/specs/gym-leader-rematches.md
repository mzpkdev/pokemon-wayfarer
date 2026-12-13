# Gym Leader rematches

PRD: [Notable trainers](../prds/notable-trainers.md)
Implemented: Partial

Not built yet: see [roadmap](../roadmap/specs/gym-leader-rematches.md).

## Scope

After their badge, each Gym Leader offers one rematch a day at their own Gym,
from the Gym's own leader object. This spec owns when the offer is made, the
battle's encounter, its outcome, the daily state, and the leaders' rematch
lines. `IS_WAYFARER` only.

- [Gym Leader scaling](gym-leader-scaling.md) builds the battle, as for every
  notable battle; the rematch encounters are the leaders' catalog aliases, so
  each resolves from the leader's own TR and roster at the current world
  progress ([every-battle rule](notable-trainers.md#trainer-rating)).
- [Notable world simulation](notable-world-simulation.md#interactions) owns the
  own-Gym talk this offer sits in, and when a leader is at home in their Gym.
- [Notable trainers](notable-trainers.md#friendship) owns friendship: the
  first win over a leader always counts, whatever the battle, and repeat
  rematch wins add nothing.

Built: the fourteen Kanto and Johto Gyms on HNS maps. Hoenn's eight Gyms,
Blaine at Cinnabar, and Blue at Viridian are on the roadmap.

## Behavior

### Seats

One **seat** per rematch, each with its own rematch encounter and daily bit:

| Region | Leader | Gym | Rematch encounter |
| --- | --- | --- | --- |
| Kanto | Brock | `PewterCity_Gym_hns` | `TRAINER_BROCK_DOJO_HNS` |
| Kanto | Misty | `CeruleanCity_Gym_hns` | `TRAINER_MISTY_DOJO_HNS` |
| Kanto | Lt. Surge | `VermilionCity_Gym_hns` | `TRAINER_LTSURGE_DOJO_HNS` |
| Kanto | Erika | `CeladonCity_Gym_hns` | `TRAINER_ERIKA_DOJO_HNS` |
| Kanto | Janine | `FuchsiaCity_Gym_hns` | `TRAINER_JANINE_DOJO_HNS` |
| Kanto | Sabrina | `SaffronCity_Gym_hns` | `TRAINER_SABRINA_DOJO_HNS` |
| Johto | Falkner | `VioletCity_Gym_hns` | `TRAINER_FALKNER_2_HNS` |
| Johto | Bugsy | `AzaleaTown_Gym_hns` | `TRAINER_BUGSY_2_HNS` |
| Johto | Whitney | `GoldenrodCity_Gym_hns` | `TRAINER_WHITNEY_2_HNS` |
| Johto | Morty | `EcruteakCity_Gym_hns` | `TRAINER_MORTY_2_HNS` |
| Johto | Chuck | `CianwoodGym_hns` | `TRAINER_CHUCK_2_HNS` |
| Johto | Jasmine | `OlivineCity_Gym_hns` | `TRAINER_JASMINE_2_HNS` |
| Johto | Pryce | `MahoganyTown_Gym_hns` | `TRAINER_PRYCE_2_HNS` |
| Johto | Clair | `BlackthornCity_Gym_hns` | `TRAINER_CLAIR_2_HNS` |

Kanto's encounters are the retired Dojo room's, Johto's the HNS second
battles. Each is an alias of the leader's catalog character, never their badge
encounter. Giovanni has no seat: his departure from the Viridian Gym is
permanent ([Viridian finale](frlg-kanto-viridian-finale.md#victory-reward-and-departure)).
The seats of Blaine, Blue, and the Hoenn leaders hold their daily bits but no
encounter yet, so they offer nothing.

### When it's offered

Talking to a leader's own Gym object after their badge plays their greeting by
[friendship](notable-trainers.md#friendship), then offers the rematch when
all of these hold:

1. The player holds the leader's badge.
2. The leader is **really at home** in their Gym: home-locked, or a walker
   dwelling at home there; a face-only leader whose Gym object is shown. This
   is the test the [Courier](notable-haunts.md#the-recipient) uses.
3. The leader is not placed at a haunt today.
4. The leader is not in the accepted league event's lineup.
5. The leader hasn't been beaten in a rematch today (their seat's daily bit is
   clear).

No gate reads how far the leader's TR is above the player's world progress:
the player has beaten them once already, and the offer can be turned down.

A Gym's other business comes first. A parcel to deliver plays first, as the
[Courier](notable-haunts.md#courier) says. Brock and Jasmine offer their trade
before the rematch; turning the trade down (NO, a cancelled pick, or Brock's
answer to a pick of the wrong species) goes on to the rematch offer when one
applies. Once Jasmine has traded RUSTY, her line
asking after him takes her post-battle line's place, after the offer. When no offer applies, the talk is the
ordinary own-Gym talk: the greeting, the Gym's post-battle line, and `BYE`.

### The offer and the battle

The leader says their rematch line, then YES/NO.

- **NO** plays the leader's `NO` voice bit and `BYE`. The offer stands.
  Brock, Janine, Falkner and Bugsy, whose `NO` bit answers a request for
  help, turn the rematch down in a line of their own.
- **YES** starts a single battle at the seat's rematch encounter, with the
  leader's rematch defeat line. A player with no Pokémon able to battle gets
  `BYE` instead, with nothing changed.

The battle is an ordinary trainer battle:

- **A win** pays the encounter's prize money, sets the seat's daily bit, and
  ends with `BYE`.
- **A loss** blacks out as any trainer battle does. The bit stays clear, so the
  player may try again the same day.
- **No other reward:** no Battle Points, badge, TM, gift, or reward-pool
  item; no TR. The encounter's beaten flag gates nothing. Friendship
  follows its own rule: the first win always counts, and repeat rematch wins
  add nothing.

### Challenge modes

Nuzlocke (both modes), One-Type, and the randomizers apply as they do to any
trainer battle. A Nuzlocke run is offered rematches: the battle is the
player's choice and has real stakes, unlike a
[spar](notable-interactions.md#spar). `GYM_REMATCH_OFFERED_IN_NUZLOCKE` in
`include/gym_rematch.h` is the one switch for this.

### Lines

Each leader has an offer line ("Want to have a rematch with me?") and a
rematch defeat line, in their Gym's script. The HNS lines that assumed the
player was Champion read true after one badge; Brock and Janine have new ones.
`NOT_YET` stays reserved: it means the first fight is still ahead, which is
never true here.

### Saved state

One daily bit per seat, 24 in all, in the Hoenn bank's daily range
(`0x920-0x95F`), which the daily reset clears at the day change. They take
bits Emerald leaves unused, outside the notable gifts' `0x93A-0x952`:
`0x953-0x95F` (Brock to Chuck), `0x923-0x929` (Jasmine to Flannery), and
`0x935-0x938` (Norman to Juan). `0x920`, `0x933`, and `0x939` stay free. New
Game clears them with the bank. No other save state; the save layout doesn't
change.

## References

- [Notable trainers](notable-trainers.md)
- [Gym Leader scaling](gym-leader-scaling.md)
- [Notable world simulation](notable-world-simulation.md)
- [Notable haunts](notable-haunts.md)
- [Rematch seats and helper](../../game/src/gym_rematch.c) and
  [shared script](../../game/data/scripts/wayfarer_gym_rematch.inc)
