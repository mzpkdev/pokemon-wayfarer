# Gym Leader rematches

PRD: [Notable trainers](../prds/notable-trainers.md)
Implemented: Yes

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

Built: every seat. The fourteen Kanto and Johto Gyms on HNS maps, Blaine's FRLG
Cinnabar Gym, Blue's at the FRLG Viridian Gym once he succeeds Giovanni, and
Hoenn's eight Gyms, Tate & Liza's double at Mossdeep included.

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
| Kanto | Blaine | `CinnabarIsland_Gym_Frlg` | `TRAINER_BLAINE_DOJO_HNS` |
| Kanto | Blue | `ViridianCity_Gym_Frlg` | `TRAINER_BLUE_DOJO_HNS` |
| Johto | Falkner | `VioletCity_Gym_hns` | `TRAINER_FALKNER_2_HNS` |
| Johto | Bugsy | `AzaleaTown_Gym_hns` | `TRAINER_BUGSY_2_HNS` |
| Johto | Whitney | `GoldenrodCity_Gym_hns` | `TRAINER_WHITNEY_2_HNS` |
| Johto | Morty | `EcruteakCity_Gym_hns` | `TRAINER_MORTY_2_HNS` |
| Johto | Chuck | `CianwoodGym_hns` | `TRAINER_CHUCK_2_HNS` |
| Johto | Jasmine | `OlivineCity_Gym_hns` | `TRAINER_JASMINE_2_HNS` |
| Johto | Pryce | `MahoganyTown_Gym_hns` | `TRAINER_PRYCE_2_HNS` |
| Johto | Clair | `BlackthornCity_Gym_hns` | `TRAINER_CLAIR_2_HNS` |
| Hoenn | Roxanne | `RustboroCity_Gym` | `TRAINER_ROXANNE_2` |
| Hoenn | Brawly | `DewfordTown_Gym` | `TRAINER_BRAWLY_2` |
| Hoenn | Wattson | `MauvilleCity_Gym` | `TRAINER_WATTSON_2` |
| Hoenn | Flannery | `LavaridgeTown_Gym_1F` | `TRAINER_FLANNERY_2` |
| Hoenn | Norman | `PetalburgCity_Gym` | `TRAINER_NORMAN_2` |
| Hoenn | Winona | `FortreeCity_Gym` | `TRAINER_WINONA_2` |
| Hoenn | Tate & Liza | `MossdeepCity_Gym` | `TRAINER_TATE_AND_LIZA_2` (double) |
| Hoenn | Juan | `SootopolisCity_Gym_1F` | `TRAINER_JUAN_2` |

Kanto's encounters are the retired Dojo room's, Johto's the HNS second
battles, Hoenn's Emerald's second battles. Each is an alias of the leader's
catalog character, never their badge encounter. Every rematch is a single
battle but Tate & Liza's double: Emerald made the Hoenn second battles doubles,
and Wayfarer makes the seven single leaders' singles, since nothing else
fights them. Wattson offers only from his Gym object, never from his Mauville
City one. Giovanni has no seat: his departure from the Viridian Gym is
permanent ([Viridian finale](frlg-kanto-viridian-finale.md#victory-reward-and-departure)).
Blue's seat is Viridian's once he
[succeeds Giovanni](frlg-kanto-viridian-finale.md#blue-succeeds-giovanni);
his object stands on the dais beside Giovanni's old post.

### When it's offered

Talking to a leader's own Gym object after their badge plays their greeting by
[friendship](notable-trainers.md#friendship), then offers the rematch when
all of these hold:

1. The player holds the leader's badge. Blue awards none: his gate is that
   he holds the Viridian Gym, once Giovanni has departed and the first Indigo
   win is committed.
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
- **YES** starts the battle at the seat's rematch encounter, with the
  leader's rematch defeat line. A player with no Pokémon able to battle gets
  `BYE` instead, with nothing changed.
- **Tate & Liza's double** needs two Pokémon able to battle; a fainted
  Pokémon or an Egg doesn't count. With fewer, the twins say the party has
  only one Pokémon that can battle and ask for two, then `BYE`, with no
  YES/NO. The E2E journey `wayfarer-gym-rematches-hoenn` plays both: the call
  for two, then the double fought to a real win with ordinary moves, through
  each replacement the twins send out, and its exact prize.

**Norman** in the native Hoenn household is the player's father: his offer is
his father's line, with no greeting before it and no `BYE` after, as his Gym
talk is. As a visitor he offers as any leader does.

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
rematch defeat line, in their Gym's script. The offer may come right after
the badge battle or days later, so every offer reads true in both: none
assumes the player left and came back, or that time has passed since the
badge ("back again", "I sensed your return", "since our battle", "at last",
"it's been a while", "you've grown"). A second battle is always true, so
"again" in that sense stays in Clair's, Winona's and Tate & Liza's lines.
`tools/notable_trainers/test_rematch_offers.py` holds every wired offer to
this and to the message box's 208 pixels, along with the lines shown in an
offer's place: the father's line and Tate & Liza's need-two line. It reads
each text as the build shows it, and fails on one it can't read whole.

The HNS lines that assumed the player was Champion read true after one
badge; Brock and Janine have new ones. Blaine's HNS offer hails the Kanto
Champion, so his opens with "Hah! A battle only stokes my fire POKéMON!"
instead, true whether or not his badge battle just ended; his defeat line is
HNS's. Blue's is new: he holds the Gym only after the player's Indigo win, so
it may say so. The Hoenn offers are Emerald's pre-rematch lines, ending in a
question, reworded where they assumed a return: Roxanne, Brawly, Wattson,
Norman (both lines) and Juan. Winona's no longer calls the player Champion.
`NOT_YET` stays reserved: it means the first fight is still ahead, which is
never true here.

### Emerald's leader rematches

Emerald's Match Call rematches stay off: Wayfarer's rematch table
(`gRematchTable`, from HNS) has no leader rows, and notable contacts have no
rematches ([phone contacts](notable-trainers.md#phone-contacts)). Compiled
out of Wayfarer as well:

- the Hoenn Gyms' `ShouldTryRematchBattle` branches;
- Norman's readiness check, and his state-8 rematch stance: the check that
  keeps him at the back of his Gym, the write that sets it, and the rematch
  it starts. After game clear he always moves to the front;
- every call of `UpdateGymLeaderRematch`, from the wild, trainer and Battle
  Frontier battle counts.

So the daily offer is the only leader rematch.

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
