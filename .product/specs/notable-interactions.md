# Notable interactions

PRD: [Notable interactions](../prds/notable-interactions.md)
Implemented: Yes

What a notable trainer does when the player talks to them at a spot or out
walking: the greeting beat, then at most one offer. Item lists and lines are
placeholders for review.

## Scope

Own, in `IS_WAYFARER`: the greeting beat, the offer rule and its inputs, the
four offers (heal, walk with me, gift, spar), the notable partner in battle,
and the gift's saved bits.

- [Notable spots](notable-spots.md#talk-flow) owns the talk flow this extends:
  the greeting, the activity line and the farewell.
- [Notable trainers](notable-trainers.md) owns friendship, the stage gates
  read here, and the battle snapshot the spar and the partner use.
- [Notable world simulation](notable-world-simulation.md) owns the world
  record and the Away: partner state a walk puts a trainer in.
- [Notable ambience](notable-ambience.md) owns the ace companion list the
  greeting beat takes its Pokémon from.

## Behavior

### Talk flow

Talking to a walker (`NotableTalk_EventScript_WalkerTalk`) runs:

1. **The greeting beat** (below), the first talk with this trainer on this
   visit, when there is room for it.
2. **Greeting**, by friendship stage, as before.
3. **Activity line**, as before.
4. **The offer**, if one fits (below), and its outcome.
5. **Farewell** (`BYE`), except after the player accepts a walk.

Talking adds no friendship, and no offer adds any either.

### The greeting beat

The talked-to walker's ace comes out on a tile beside them: the first free
one of the walker's left, right, and back (relative to the way they face
after turning to the player), never the player's tile. The tile must be one
the walker could step onto and inside the engine's object view. The ace is
the first entry of the trainer's ambience companion list that isn't a big
(64x64) sprite. The beat needs:

- no ambience companion out on the map;
- one more free object slot than the walkers' spawn rule keeps free;
- two free sprite palettes (the ace's and the bubble's).

Without any of these there is no beat, and the talk goes on as usual. Once
the ace has come out, that trainer's beat doesn't play again until the
player's map changes (a warp, a seamless edge, or a reload): a per-slot bit
in EWRAM, not saved, cleared with the walkers' other per-visit state.

| Beat | When | Sequence |
| --- | --- | --- |
| Pokémon meet | The player's following Pokémon is active and visible. | The ace and the follower turn to face each other; the ace cries and shows a bubble; then the follower shows one. Heart when the two species share a type, music note otherwise. |
| Ace says hi | Otherwise. | The ace faces the player, cries and shows a music note. |

The ace is removed when the beat ends, before the greeting text.

### The offer

`NotableInteractions_PickOffer` reads, when the greeting is done:

| Input | Value |
| --- | --- |
| Stage | The trainer's friendship stage. |
| Place | Walking: the walker is not standing at its spot (on the road, or on the way to the spot). At a spot: shop for Poké Mart and department store spots and named spots doing `shop`; train for tall grass spots and named spots doing `train`; any other spot otherwise. |
| Party hurt | A party Pokémon (not an egg) has HP below half its max HP, fainted included. |
| Gift given today | The trainer's daily gift bit. |
| Can walk | No NPC follower, a party Pokémon able to battle, and neither a Nuzlocke nor a One-Type run (a partner's team would break their rules). |
| No spar | A Nuzlocke run, either mode (`IsNuzlockeActive` or `IsNuzlockeEasyActive`): a lost spar faints Pokémon the run would delete, and a lost spar with the whole team fainted would leave the player with no party. |

The first row that fits wins:

| Offer | Rule |
| --- | --- |
| `NOTABLE_OFFER_HEAL` | At a spot (any place but walking), Friend or Close, party hurt. |
| `NOTABLE_OFFER_WALK` | Walking, Friend or Close, can walk. |
| `NOTABLE_OFFER_GIFT` | Shop spot, Friend or Close, no gift given today. |
| `NOTABLE_OFFER_SPAR` | Train spot, Met or above, not a Nuzlocke run, and the trainer is not a double-battle duo. |
| `NOTABLE_OFFER_NONE` | Otherwise. |

### Heal

"Your team looks worn out. Want me to patch them up?" Yes: the heal fanfare
(`MUS_HEAL`), then `HealPlayerParty`, then "There you go. All better!"

### Walk with me

"Heading somewhere? Mind if I tag along for a while?" Yes:

1. "Great! Lead the way." The player's following Pokémon is hidden
   (`hidefollower`).
2. Pending world jobs are flushed, then the trainer's world record goes to
   **Away: partner** (arrival none, crossing 0, not waited), and the walker's
   actor is removed at once.
3. The engine's NPC follower is created on the player's tile with the
   walker's sprite, follower flags land and water (bike, Fly, Teleport and
   Escape Rope, Surf, Waterfall, Dive; not cleared on whiteout), battle
   partner `PARTNER_NOTABLE`, and the partner talk script. The following
   Pokémon is then removed (`UpdateFollowingPokemon`), since the engine
   doesn't spawn it while an NPC follower exists.

While the follower exists with `PARTNER_NOTABLE`, the partner is the world
trainer whose sprite the follower wears (every world trainer has their own;
a unit test checks it). `WayfarerWorld_BuildContext` marks that slot Away:
partner (after Away: league), so the heartbeat leaves the record alone. If
the follower is gone some other way, the next heartbeat returns the trainer
home, as any return from Away: partner does. If an accepted league event's
lineup includes the partner, they are Away: league until the event ends and
still follow the player; they sit out league battles anyway.

Talking to the follower always runs this build's partner talk script, not
the pointer saved in the follower record, so a save made mid-walk survives a
ROM update.

**Surf passenger** (`src/surf_passenger.c`). While the player surfs and the
follower is the notable partner on its surf sprite index, the follower's
object keeps following one tile behind but is drawn nowhere: its sprite, its
own surf mount, its reflection and its ripples are hidden. A separate sprite
of the partner's normal graphics sits on the player's mount, one subpriority
behind the player, at the player's bob and in the player's facing: offset
(0, −5) facing south, (±6, −2) facing west or east (behind the player), and
(6, 1) facing north, leaning out to the side so the player doesn't cover
them whole. It hides when the player's sprite or the follower is invisible.
It's created and placed from the player's mount callback, after the mount
bobs the player, and destroys itself (freeing its palette if unused) once
the player stops surfing. Boarding: the partner stands on the shore until the
player's next step, then jumps on and is seated at once. Landing: while the
player is ashore and the follower still waits on water on its surf sprite
index, it stays hidden (its own mount too, also after a field reload); it
shows again as it jumps ashore, which switches it to its normal sprite
index.

**Partner talk.** Talking to the follower: "Want to go our separate ways for
now?" No: "Let's keep going, then!" Yes: the farewell (`BYE`), the follower
is destroyed (the following Pokémon comes back), and on a map with a
walker-graph node the record becomes: node = the player's map's first node,
Dwelling, no destination, dwell 0, routine step = last (the next advance
takes step 0). An actor spawns on the follower's last tile (one step behind
the player if the follower stood on the player's tile), facing the way the
follower faced, and queues a routine advance and a plan, as when a stay
ends. On a map outside the walker graph the record stays Away: partner until
the next heartbeat brings the trainer home.

A [haunt walk](../roadmap/specs/notable-haunts.md#walk-with-me) uses the same
follower, also `PARTNER_NOTABLE`. While one is in progress,
`NotableInteractions_PartnerSlot` names no partner, so the trainer stays
Pinned at their haunt and not Away: partner; the battle partner still reads
the follower, so they fight beside the player as here.

### Battles beside the partner

With the partner following:

- **Trainer battles:** one approaching trainer is `MULTI | INGAME_PARTNER |
  DOUBLE` with no second opponent (two on one; the opponent sends two
  Pokémon if they have two); two approaching trainers are a full multi
  battle. The party preview shows both teams before the battle.
- **The partner sits out** a battle whose opponent (or second opponent) is a
  notable trainer encounter, any league event battle, and a spar. Those keep
  their usual battle type, so notable teams resolve as always.
- **Wild battles:** always against two wild Pokémon, with the partner. Roamer,
  ghost and Battle Pike battles stay single and without the partner, and the
  party is restored after a wild battle only when the partner fought in it.
- **Teams:** the player brings their first three Pokémon able to battle (the
  rest come back after the battle). The partner brings the members of their
  [battle snapshot](notable-trainers.md#battle-snapshot) at the current world
  progress whose roster slot is 1, 2 or 3, in battle order (fillers before
  aces). Before world progress gives them three members, they bring fewer.
- **Name, class and picture** come from the trainer's first encounter alias.
  Lance and Steven use their back pictures; every other partner is drawn with
  the front picture, as Battle Frontier partners are.

### Gift

"I picked up a little extra. Here, this is for you." Then the standard
obtain-item message for one item:

| Stage | Items, index (character id + day) mod 6 |
| --- | --- |
| Friend | POTION, POKé BALL, ANTIDOTE, PARALYZE HEAL, ORAN BERRY, ESCAPE ROPE |
| Close | SUPER POTION, GREAT BALL, FULL HEAL, REVIVE, SITRUS BERRY, ETHER |

The day is `VAR_DAYS`. The daily bit is set only once the item is in the
Bag; with a full Bag the obtain message says so and the offer comes back.

### Spar

"Up for a practice battle? No stakes, just for fun." Yes: a single battle
against the trainer's first encounter alias, so the
[battle snapshot](notable-trainers.md#battle-snapshot) resolves their current
team, with the defeat line "Good match! That was fun." During a spar:

- `FLAG_NO_WHITEOUT` and `FLAG_DISABLE_EXP_GAIN` are set (both engine flags,
  not saved);
- a win pays no money (the win script skips the reward);
- a win doesn't register a rematch number, set the trainer's beaten flag, or
  count the first win;
- the partner sits out.

After it: a win says "You've gotten strong!"; a loss says "That was fun.
Let's go again sometime.". Won or lost, each fainted party Pokémon is set to
1 HP, since recoil or a Life Orb can faint one on a win.
Either way the following Pokémon is refreshed for the party as it now
stands. In a Nuzlocke run no spar is offered, and the spar's set-up
refuses as a guard.

### Lines

Shared by every trainer, placeholders for review:

| Line | Text |
| --- | --- |
| Heal offer | "Your team looks worn out. Want me to patch them up?" |
| Healed | "There you go. All better!" |
| Walk offer | "Heading somewhere? Mind if I tag along for a while?" |
| Walk accepted | "Great! Lead the way." |
| Gift | "I picked up a little extra. Here, this is for you." |
| Spar offer | "Up for a practice battle? No stakes, just for fun." |
| Spar won | "You've gotten strong!" |
| Spar lost | "That was fun. Let's go again sometime." |
| Part offer | "Want to go our separate ways for now?" |
| Keep walking | "Let's keep going, then!" |

### Saved state

- **Gift bits:** Emerald's unused daily flags 0x93A to 0x952, mapped into the
  Hoenn flag bank (`FLAG_WAYFARER_NOTABLE_GIFT_FIRST` + world slot), one per
  world-simulation slot (25). The daily reset clears them with the other
  daily flags.
- **Walk:** the trainer's world record state, Away: partner, and the engine's
  NPC follower record in SaveBlock 3 (`FNPC_ENABLE_NPC_FOLLOWERS`), which
  holds the sprite, the follower flags and the partner id.

## Engine notes

- `src/notable_interactions.c` holds the rule, the specials and the partner's
  trainer data; `data/scripts/wayfarer_notable_talk.inc` the scripts.
- `TRAINER_PARTNER(PARTNER_NOTABLE)` resolves through `GetTrainerStructFromId`
  to a trainer built from the partner's encounter alias, so the battle code
  reads its name, class and pictures as for any partner. `FillPartnerParty`
  fills it from the snapshot first.
- The end of a trainer or wild battle restores the player's party only when
  the battle had the in-game partner.
- `src/wayfarer_walkers.c` exports the at-spot test, the removal and the
  resumed spawn of a slot's actor, and the greeting beat's ace.

## Validation

- Unit tests: the offer rule for every gate, the gift lists, and an encounter
  alias for every notable trainer.
- SkyEmu, checked by hand with Blue for this change: a Friend at the pond
  heals a fainted party; a Friend at a Mart shelf gives one item, and nothing
  more that day; a Met trainer in Route 2's grass spars, a win pays no money
  and no experience, and a loss leaves the lead at 1 HP on the same map; a
  Friend walking through Viridian asks to walk, then follows; a wild battle
  beside them is a double with the partner, and a trainer battle is two on
  one; saying goodbye brings the following Pokémon back and the trainer walks
  off; the ace says hi, and meets the following Pokémon.

## References

- [Notable spots](notable-spots.md)
- [Notable trainers](notable-trainers.md)
- [Notable world simulation](notable-world-simulation.md)
- [Notable ambience](notable-ambience.md)
