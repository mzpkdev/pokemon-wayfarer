# Fast battles, full-speed music

PRD: [Quality of life](../roadmap/prds/quality-of-life.md)
Implemented: Yes

## Scope

This spec makes the PRD's [fast battles](../roadmap/prds/quality-of-life.md#fast-battles-full-speed-music)
precise. It covers the BATTLE SPEED option, the retired FAST BATTLES option,
what runs faster, which battles it applies to, how ball-open particles share
the sprite table, and how it is tested. The PRD's
other conveniences are not part of it.

## Behavior

### The option

- **BATTLE SPEED** is the second row of the BATTLE OPTIONS tab, after FAST
  INTRO (`src/option_menu.c`).
- Choices: `1×`, `2×`, `3×`. A new game starts at **2×**.
- Descriptions:
  - 1×: "Battles run at normal speed."
  - 2× and 3×: "Battles run faster. Music and\nsound keep their normal speed."
- Stored as `battleSpeed:2` in `struct ChallengeSettings` (`include/global.h`),
  in the two spare bits after `surfMusic`. The struct stays 32 bytes
  (`ChallengeSettingsLayoutPinned`). A stored 3 (no such choice) runs at 1×.
- Saved and loaded with the other battle rows. The default is set in
  `SetDefaultChallengeSettings`, and the new-game restore in
  `src/oak_speech_hns.c` keeps a change made before a new game.
- A change applies from the next battle.
- There is no hold-a-button-for-1× shortcut.

### FAST BATTLES is retired

- The FAST BATTLES row is gone from the options menu. BATTLE SPEED takes its
  place.
- Its behavior is always on. `Cmd_pause` and `Cmd_waitmessage`
  (`src/battle_script_commands.c`) skip their fixed pauses in every battle,
  whatever an old save stored.
- Its saved bit stays in place, renamed `unusedFastBattle`, so the save layout
  doesn't change. Nothing reads it.
- This is what the default (On) already did, so link, recorded and tutorial
  battles behave as before.

### How a faster battle runs

At speed N, each frame of the main battle runs up to N **ticks** instead of 1.

- One tick is one pass of `BattleMainCB1` (`gBattleMainFunc` and every battler
  controller) plus `BattleMainCB2`'s per-frame work: `AnimateSprites`,
  `RunTextPrinters`, `UpdatePaletteFade` and `RunTasks` (`src/battle_main.c`).
- At 1× the frame runs as before. Faster, `BuildOamBuffer` runs once, after the
  frame's last tick. Building it every tick drops frames at 3×.
  `VBlankCB_Battle` and the hardware transfers still run once per frame.
- Extra ticks run only while the main callbacks are `BattleMainCB1` and
  `BattleMainCB2`. If a tick hands over to a new main callback, that callback
  runs in the same frame, as `CallCallbacks` would run it, and the frame stops.
- **Extra ticks stop** for the rest of the frame while any of these holds
  (`CanRunExtraBattleTick` in `src/battle_speed.c`, checked before every extra
  tick):
  - the player is choosing an action, move, target or Pokémon, or answering the
    switch prompt (`IsPlayerControllerChoosing`, `IsSafariControllerChoosing`);
  - a palette fade is running or waiting for its VBlank transfer
    (`IsPaletteFadeOrTransferPending`);
  - a caught Pokémon's ball is clicking shut, sparkling or fading out
    (`IsBallCaptureSuccessAnimActive`), or the battle outcome is "caught". This
    starts after the last shake, where a failed throw starts its release, so the
    speed never gives away a catch early.
- There is no ceiling rule. A heavy frame at 3× can take two VBlanks. The
  battle then runs slower, but its ticks and outcomes don't change.

### Same outcomes at every speed

The same seed and the same choices give the same battle at 1×, 2× and 3×: the
same moves, damage, critical hits, catches and RNG state.

- Cries and sound effects play in real time, so a faster battle runs more ticks
  while one plays. Advancing the RNG once per tick would therefore still change
  rolls with the speed.
- So while the battle's main callbacks run, the time-based RNG advance happens
  only on ticks where the player is choosing (`AdvanceBattleRngAfterTick`).
  Those ticks always run one per frame. `VBlankIntr` and `VBlankCB_Battle` skip
  their advance during `BattleMainCB2`.
- Waiting at a menu still changes later rolls, as before. Frames on other
  screens during a battle (Bag, party, battle start) still advance the RNG each
  VBlank, as before.
- Link, Frontier and recorded battles still never advance the RNG with time.

### What speeds up

Everything driven by battle ticks: move, status and stat-change animations,
sprite animations (send-out, faint, switch, intro slides), battle text
printing, and HP and Exp. bar movement.

### What does not speed up

- **Music.** It runs from the interrupts (`m4aSoundMain` in `VBlankIntr`), so
  tempo and pitch stay normal.
- **Sound effects and cries.** They play at normal speed and are never cut
  short. The waits that stop a long sound effect count drawn frames, not ticks:
  `Cmd_end` and `Cmd_waitsound` (`src/battle_anim.c`, 90 frames) and
  `IsBattleSEPlaying` (`src/battle_gfx_sfx_util.c`, 30 frames). They read
  `gMain.battleExtraTick`. Cry and fanfare waits already wait until the sound
  ends.
- **Palette fades and the capture-success animation** run at 1×, as above.
- **Play time and the in-game clock.** `PlayTimeCounter_Update` runs once per
  pass of `AgbMainLoop` ([In-game clock](in-game-clock.md)).
- **Input.** New presses reach the frame's first tick only. Held keys stay held.
  One press is one action at any speed.
- **The overworld** and the battle transition run at normal speed.

### Which battles it applies to

| Battle | Speed |
| --- | --- |
| Wild, trainer, double, partner, Safari, roamer and legendary battles, Frontier, Trainer Tower, scripted story battles | The option |
| Link battles (`BATTLE_TYPE_LINK`) | Always 1× |
| Recorded battles (`BATTLE_TYPE_RECORDED`, `BATTLE_TYPE_RECORDED_LINK`) | Always 1× |
| Catch tutorials (`BATTLE_TYPE_CATCH_TUTORIAL`) and `BATTLE_TYPE_POKEDUDE` | Always 1× |
| Mechanics-test build (`TESTING`) | Always 1×, unless a test sets the speed |

- `GetBattleSpeedTicksFor` (`src/battle_speed.c`) holds the rule.
- Link battles keep both consoles in step, and the option keeps its value with
  no message. Recorded battles replay inputs frame by frame. Catch tutorials are
  cutscenes with authored pacing.
- In the mechanics-test build, `BATTLE_SPEED_TICKS(n)` (`include/test/battle.h`)
  sets the speed for a test. Battle tests run as recorded link battles, so the
  override skips the battle-type rule.
- The E2E build (`make e2e`) is a normal playable ROM, and the option works
  there as in a release.

### Ball-open particles share the sprite table

A battle has 64 sprite slots (`MAX_SPRITES`), at every speed. In a double,
about 32 are in use when the send-out's balls open. Each ball's open burst
takes up to 16 particle sprites for up to 51 frames, so four balls' particles
could fill the table. The send-out's own sprites (each POKéMON, its ball and its
controller sprite) need `CreateSprite`, which can't fail without halting the
game or, in a release build, softlocking it.

- In battle, particles use only the room above 16 free slots
  (`BALL_PARTICLE_RESERVED_SPRITES`, `include/battle_anim.h`). The send-out and
  the ability pop-ups that follow it need at most 6 new sprites within a
  particle lifetime; shiny stars wait until every particle is gone.
- In a double, each burst takes at most half of the room it finds when its
  ball opens (`GetBallParticleBudget`, `src/battle_anim_throw.c`), so the
  partner's ball, opening alongside or just after, still gets particles. A
  single battle's ball gets the whole room.
- A busy double shows fewer particles: Tate & Liza's send-outs peak at about 50
  of 64 slots. Outside battle, particles are unlimited, as before.
- The particle graphics are freed once no particle is left and no burst is
  running, whether the last particle died or the last burst ended with none.
- Tests: `game/test/battle_ball_particles.c`, and the E2E journey
  `wayfarer-hoenn-twins-double`, which plays Tate & Liza's double through the
  send-out and a full turn.

### RAM and save

- No new EWRAM or IWRAM. The option uses ChallengeSettings' spare bits, the
  extra-tick flag is a spare bit of `gMain` (`battleExtraTick`), and the tick
  counter is a local. `make check` and the release build pass
  `game/tools/ram_report/ram_budget.json` with no ceiling raised.
- Prerelease saves need no migration. An old save reads the spare bits as 0,
  which is 1×.

### Testing

**Mechanics tests (`game/test/battle_speed.c`, run by `make check`):**

- the option's speed for wild, trainer, double, Safari, roamer and Frontier
  battles, and 1× for link, recorded, recorded link, catch-tutorial and
  Pokédude battles;
- 1× in the `TESTING` build unless a test sets the speed;
- 1× while the player chooses (including a double battle's second battler),
  during a palette fade, and once a Pokémon is caught;
- a new game defaults to 2×, and the option fits ChallengeSettings' 32 bytes;
- BATTLE SPEED is the second BATTLE OPTIONS row, and no FAST BATTLES row exists;
- a wild battle with a fixed seed, with move animations on, ends with the same
  damage, outcome and RNG state at 1×, 2× and 3×.

**E2E (`e2e/src/journeys/wayfarer-battle-speed.e2e.ts`):**

- `arrange` takes `determinism.battleSpeed` (1–3). Without it, the arranged
  game has the new game's 2×.
- An arranged game starts at 2×.
- One Tackle turn against a wild Geodude from a fixed seed gives the same RNG
  state, at the first menu and after the turn, and the same HP at 1×, 2× and 3×.
- The turn takes fewer frames at 2× and fewer again at 3×, under 0.7 and 0.55
  of 1×. Measured: 263, 159 and 126 frames.
- `gMPlayInfo_BGM.clock` advances by the same amount (±1) over 40 frames of
  the turn at every speed.
- A save with the retired FAST BATTLES bit set to Off plays the turn in the
  same frames as one without it.
- At 3×, one A press on FIGHT opens the move menu and doesn't choose a move.
- 3× survives `saveAndReload`.
- E2E can't run link battles. The mechanics tests cover the battle-type rule.

**By hand:** at 3× on hardware or an accurate emulator, play a double battle
with heavy animations (Earthquake, Surf, weather). Check for no corrupted
sprites, no one-frame sprite flicker, and no cut-off cries.

## Decisions

- Default 2× for a new game; top speed 3× with no ceiling rule; no hold-L-for-1×
  (owner, 2026-12-03).
- FAST BATTLES hidden; pause-skip always on (owner, 2026-12-03).
- The RNG advances only on choosing ticks, not once per tick, so rolls never
  depend on the speed.

## References

- Engine paths: `src/battle_speed.c`, `src/battle_main.c` (`BattleMainCB2`,
  `VBlankCB_Battle`), `src/main.c` (`VBlankIntr`), `src/battle_anim.c`,
  `src/battle_gfx_sfx_util.c`, `src/battle_anim_throw.c`,
  `src/battle_controller_player.c`, `src/battle_script_commands.c`,
  `src/option_menu.c`
- [In-game clock](in-game-clock.md)
- Prior art: [SoulGold](https://github.com/Eemeliri/soulgold) and Pokabbie's
  [Emerald Rogue](https://github.com/Pokabbie/pokeemerald-rogue) ship the same
  tick loop. Neither has a license. Wayfarer's code is its own, and Pokabbie is
  credited in `game/CREDITS.md`.
