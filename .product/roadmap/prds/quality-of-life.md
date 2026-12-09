# Quality of life

Specifications: [Fast battles, full-speed music](../../specs/battle-speed.md),
[Reusable TMs](../../specs/reusable-tms.md),
[Dowsing Machine](../../specs/dowsing-machine.md),
[DexNav](../../specs/dexnav.md)

Implemented: Partial

Fast battles, reusable TMs, the Dowsing Machine and the DexNav are built. The other conveniences list what the
game already has; each change to them waits on an [open question](#open-questions).

## Intent

ROM hack players expect a set of modern conveniences. The loudest request by far
is faster battles with the music at normal speed. Wayfarer already has several of
the others from pokeemerald-expansion and Heart and Soul. This PRD says which
conveniences Wayfarer has, which it adds, and which are the owner's call.

## Design

| Convenience | State |
| --- | --- |
| [Fast battles, full-speed music](#fast-battles-full-speed-music) | Built. BATTLE SPEED 1×–3×, default 2× |
| [Reusable TMs](#reusable-tms) | Built. TMs are never consumed |
| [Dowsing Machine](#dowsing-machine) | Built. ORAS dowsing replaces the Itemfinder |
| [DexNav](#dexnav) | Built. In the Start menu from the start |
| [Best ball button](#best-ball-button) | Already present |
| [Natures from the party menu](#natures-from-the-party-menu) | Missing. Mints do the job from the bag |
| [Party-menu move relearner](#party-menu-move-relearner) | In the engine, switched off |
| [Exp. All toggle](#exp-all-toggle) | Already present |
| [Type effectiveness in battle](#type-effectiveness-in-battle) | Already present |
| [Passing time](#passing-time) | Ruled out by the in-game clock |

### Fast battles, full-speed music

Built, as specified in
[Fast battles, full-speed music](../../specs/battle-speed.md).

- The **BATTLE SPEED** option makes battles run 1×, 2× or 3× as fast. A new
  game starts at 2×.
- Animations, text, and HP and Exp. bars all speed up.
- Music and sound effects play at normal speed and pitch.
- Only battles speed up. The overworld always runs at normal speed.
- A battle plays out the same at every speed: same rolls, same result.
- Link, recorded and catch-tutorial battles always run at 1×.

The Heart and Soul **FAST BATTLES** option, which only skipped the scripted
pauses after battle messages, is hidden. Pause skipping is always on, including
for saves that stored Off. BATTLE SPEED takes its place in the menu.

### Reusable TMs

Built, as specified in
[Reusable TMs](../../specs/reusable-tms.md).

- Teaching a TM never uses it up. The Bag shows a TM without a quantity and
  does not let it be sold or held.
- The FRLG move tutors can be used any number of times.
- A shop will not sell a TM the player already owns.
- A second copy from the world or a giver still lands in the Bag. See the
  [open questions](#open-questions).

### Dowsing Machine

Built, as specified in [Dowsing Machine](../../specs/dowsing-machine.md).

- The Dowsing Machine works as in Omega Ruby and Alpha Sapphire: the player
  takes the dowsing pose, and the machine changes colour and sounds a tone when
  the player faces a hidden item nearby.
- It finds the same items the Itemfinder did.

### DexNav

Built, as specified in [DexNav](../../specs/dexnav.md).

- Every new game, whatever the origin, has DEXNAV in the Start menu from the
  start.
- The screen lists the map's species. A searches for one, R registers it,
  and R in the field (off a bike) searches for it. Search levels stay off.
- [Researcher Rating](researcher-rating.md#the-dexnav) plans to replace the
  Start menu entry with a Pokégear app and unlock tiers.

### Best ball button

Already present. In a wild battle, R at the action menu throws the
last ball used. Hold R and press the D-Pad to pick another ball. The **BALL
PROMPT** option turns the button off, and it is on by default.

- Engine: `B_LAST_USED_BALL` and `B_LAST_USED_BALL_CYCLE` in
  `include/config/battle.h`, `CanThrowLastUsedBall` in `battle_interface.c`.
- No change proposed.

### Natures from the party menu

No party-menu action changes a nature. Mints do it: you use
a mint from the bag, then pick a Pokémon from the party. The MINTS mode on the
new-game challenge screen is on by default.

- Mints are sold only at the Goldenrod Flower Shop, after the third badge,
  and one Modest Mint lies on Route 42. Johto is the only place to get them.
- A player who starts in Kanto or Hoenn has no mints until they reach Goldenrod.

### Party-menu move relearner

In the engine, switched off. The party menu can offer a MOVES action
that relearns moves, but `P_PARTY_MOVE_RELEARNER` is `FALSE`
(`include/config/summary_screen.h`). The summary-screen relearner and egg, TM
and tutor relearning are also off.

- The relearners are NPCs in Fallarbor Town and Blackthorn City.
- Turning it on is a config change, with no new design work.

### Exp. All toggle

Already present. Every new game gets the Gen 6 Exp. Share key item
(the Heart and Soul new-game script). Using it from the bag turns it on or off
for the whole party.

- It starts off. Only Elm's lab scene turns it on, so only Johto-origin
  players start with it on (`FLAG_EXP_SHARE_ENABLED`).

### Type effectiveness in battle

Already present. When you choose a move, the PP line shows how
effective it is against the target (`B_SHOW_EFFECTIVENESS` is
`SHOW_EFFECTIVENESS_ALWAYS`). Type icons beside the HP bars are off
(`B_SHOW_TYPES`).

- No change proposed.

### Passing time

Ruled out by the in-game clock. Players ask to sleep or wait until a chosen time
of day, so evening players can see daylight. The [in-game clock](../../prds/in-game-clock.md)
rules out setting or skipping time in v0. The only exception is sleeping
through a ferry voyage. This PRD does not overturn that rule. See the
[open questions](#open-questions).

## Decisions

- Battle speed: default 2× for a new game; top speed 3× with no ceiling rule;
  no hold-L-for-1× (owner, 2026-12-03).
- FAST BATTLES hidden; pause-skip always on (owner, 2026-12-03).
- TMs are reusable (owner, 2026-12-09).
- DexNav is a Start menu entry from the start of every new game, with no
  unlock (owner, 2026-12-09).
- Dowsing Machine: the ORAS dowsing machine replaces the Itemfinder's behavior
  (owner, 2026-12-09).
- Duplicate TM finds stay as they are: world slots, givers and prize pools can
  hand out a TM the player owns, with no re-roll (owner, 2026-12-09).
- The REUSABLE TMS challenge row is removed; TMs are always reusable (owner,
  2026-12-09).

## Boundaries

- No overworld speed-up. Developers in the request threads warn that it causes
  bugs, and it rushes past the hand-made maps.
- DexNav belongs to [Researcher Rating](researcher-rating.md).
- Difficulty modes and level caps are out of scope.
- No change to the clock rules owned by [In-game clock](../../prds/in-game-clock.md).

## Constraints

- RAM: the release build's EWRAM is 587 bytes under its ceiling, and the
  mechanics-test build is within 32 bytes of the 256 KB hardware limit. Battle
  speed adds no EWRAM. Any later item must follow the repository's RAM rules.
- Save: new options go in the existing option bits.

## Playtesting

- Does 2× feel like the speed most players settle on? Is 3× ever too fast to read?
- Do overlapping sound effects at 3× sound broken or acceptable?
- Do players miss the pauses that FAST BATTLES used to keep when Off?
- Do Kanto and Hoenn players miss mints and the Exp. Share before Johto?

## Open questions

1. **Natures.** Add a party-menu nature changer, or keep mints?
   *Recommendation:* keep mints. Sell them in one shop per region, after the
   same badge count as Goldenrod's, so every origin can get them. A free
   changer adds a menu for something mints already do.
2. **Party-menu relearner.** Switch it on?
   *Recommendation:* yes, for level-up moves only and at no cost. It is a
   config change. The NPCs keep their role for players who never open the menu.
3. **Exp. Share at the start.** Should it start on for every origin?
   *Recommendation:* yes. A player's origin should not decide a convenience
   setting. The bag toggle stays.
4. **Passing time.** Should a player be able to pass time to a chosen time of
   day? It conflicts with the in-game clock's v0 rule.
   *Recommendation:* not in v0. Playtest the 20-minute morning, evening and
   night first. If evening players still miss daylight, allow sleeping in your
   own bed until the next morning. Time would only move forward, as with the
   ferry cabins.

## References

- Hacks with a battle speed-up: SoulGold, Emerald Rogue, R.O.W.E., Pink
  Recharged, Yellow Recharged, Dreamstone Mysteries and Zennpachii's Emerald QoL
  hack.
- [In-game clock](../../prds/in-game-clock.md)
- [Researcher Rating](researcher-rating.md)
