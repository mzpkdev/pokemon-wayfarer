# Regular trainer and Gym member scaling

Implemented: Yes
Specification: [Regular trainer and Gym member scaling](../specs/trainer-party-scaling.md)

Classification, reach levels (the generated
[map table](../../game/src/data/trainer_scaling/trainer_places.h) and its
[report](../../game/src/data/trainer_scaling/reach_report.md)), the Gym-member
curve and final-stage rosters are live in Wayfarer. The TR design (badge scale,
uncapped TR, scalers, and notable trainers' separate TR) is in
[Player Trainer Rating](player-trainer-rating.md).

Giovanni's separate five-slot projection and other existing Gym and
double-battle policies keep their own behavior. A generated roster or an
experimental catalog does not by itself enroll a Gym encounter.

## Intent

Let players explore Wayfarer's regions in different orders while regular trainer
battles remain useful and reasonably approachable. Preserve some difference
between easy routes and dangerous places without requiring authors to create a
progression ladder for every Trainer.

## Design

Regular trainers and Gym members scale from the player's permanent Trainer
Rating (TR) when battle begins. Regular trainers take their strength from the
place they stand, the same way [wild Pokémon](wild-encounters-v2.md#reach) do:
roads are easy, remote places are hard. Gym members follow a TR curve instead,
because Gyms are not on the danger map.

Player party levels, party composition, starting region, and recent wins or
losses do not affect this calculation. Training and preparation can give the
player a lasting advantage.

The system retains each selected authored roster's size, order, and species
families. Rosters are authored at each line's final stage and lowered through
the evolution stages when the scaled level cannot support them, (see
[Final-stage rosters](#final-stage-rosters)).

Regular trainers' moves are generated from the resulting species and level.
The default for covered Trainers is to use level-up moves; bespoke tactics may
be retained through a small, explicit exception list.

Gym members' existing type-themed rosters supply their identity. Gym
membership does not increase party size, improve IVs or EVs, or introduce
stronger AI automatically.

Final levels cannot exceed 100. The player's level cap is not a limit on enemy
levels. Some early Gym members can exceed the player's cap.

### Levels

- **Reach level.** A regular trainer fights at their map's reach level, using
  the same Road, Wilds, Outlands and dungeon floor levels as
  [wild level scaling](../specs/wild-level-scaling.md#reach-levels), plus a
  small trainer bonus of 3 levels. A map with no reach of its own,
  such as a building, resolves one with the
  [places without wild encounters](../specs/reach-assignments.md#places-without-wild-encounters)
  rules, resolved when the game is built: every map that hosts a regular
  trainer has an entry, and a trainer on a map with none stops the build.
- **What that means.** Road trainers start close to your level and fall behind
  as you earn badges, so routes stop being a threat and the late challenge
  comes from [notable trainers](notable-trainers.md). Wilds trainers stay a
  step up, Outlands trainers meet you near your level cap all game, and
  dungeon trainers follow their floor.
- **Authored levels** do not nudge a Pokémon's level; the place sets it.
- **Gym members** stand inside Gyms, which have no place on the danger map.
  They follow their own level curve with a two-level bonus. The exact
  anchors are in the
  [technical specification](../specs/trainer-party-scaling.md#gym-members).
- **Wandering trainers** under [daily world slots](daily-world-slots.md) take
  the level of the spot they stand in that day.

#### Final-stage rosters

Regular trainers' Pokémon evolve as their level rises. Every covered regular
roster, rematch teams included, lists each Pokémon at the final stage of its
line. A branching line, such as Poliwag's, names one final form per trainer.
The step-back rule then picks the stage the trainer's level supports: level
evolutions step back at their evolution level, and trade, stone and friendship
evolutions each step back through one shared authored level
([evolution stages](../specs/player-trainer-rating.md#evolution-stages)).

A Youngster's Rattata on an early road becomes a Raticate on a late one.

A short reviewed list keeps an earlier stage as the highest stage for trainers
whose identity is that stage, such as a Tuber's baby Pokémon. Their Pokémon
step back as usual but never go past that stage.

## Coverage and exclusions

Cover regular opposing trainers throughout the content compiled into Wayfarer,
including Gym members, regular villain grunts, and regular trainer rematches.
Select the existing rematch roster first, then scale it normally. Defeated
Trainers remain defeated under existing rules; this feature adds no rematch
availability or repeatable farming system. [Daily world
slots](daily-world-slots.md) separately lets regular trainer spots rotate
daily, and its trainers scale under this design.

Gym Leaders remain outside this automatic system. Their enrolled initial badge
battles follow the separate
[Gym battle design](notable-trainers.md#gym-battles); the regular trainer scaler
continues to exclude them. Leader rematches follow the notable model through the
[every-battle rule](../specs/notable-trainers.md#trainer-rating). Rivals, villain bosses and admins, Elite Four members, Champions, other
authored story bosses, tutorials, and battle facilities also remain outside the
automatic system. Player-controlled rental parties, battle partners, link
battles, recorded battles, and imported or externally supplied parties also
remain outside it. Boss variants and rematches retain their exclusion.

Classification must be inspectable and validated. Names and Trainer classes
alone are insufficient to distinguish regular trainers from story bosses. A
regular grunt remains eligible even when a script starts its battle.

## Authoring and interactions

Runtime scaling handles progression. Authors keep the existing roster source
and review a generated report of classification, custom moves, and problematic
species or item combinations. AI-assisted batch edits may propose corrections,
but the accepted source records and validation remain deterministic and
reviewable. No AI model runs in the game or is required to build it.

Keep existing items, AI, IVs, EVs, rewards, and encounter triggers unless a
reviewed exception identifies a concrete incompatibility. Changes in battle
levels naturally affect battle experience; prize-money formulas remain under
their existing rules. The audit must identify any difference between scaled
experience rewards and authored-level money rewards.

Trainer randomization retains its existing species mapping and receives the
original authored inputs. Levels still scale for eligible Trainers; automatic
predecessor resolution is bypassed while Trainer species randomization is
active. Moves must be valid for the resulting randomized species and level.

Gym Leader badge battles are owned by the separate
[Gym battle design](notable-trainers.md#gym-battles). League rosters stay
authored, with lineups owned by [Leagues](leagues.md). Player TR advancement
belongs to the interregional circuit; this feature has no substitute
local-badge or NPC-personal progression.

## Behavior contract

Every covered Trainer has a valid, usable party at every TR. Levels never
decrease as TR rises. The same source party, battle context, TR, and existing
random inputs produce the same result. No eligible Pokémon receives an ability
that belongs only to its authored evolution, and generated moves give it at
least one usable move. Covered cases include party pools, aliases, rematches,
two-opponent battles, custom moves, step-back, randomizer mode, and excluded
boss variants. The generated inventory and balance report is in
[the audit](../../game/src/data/trainer_scaling/audit.md).

## References

- [Technical specification](../specs/trainer-party-scaling.md)
- [Trainer Rating and party progression](trainer-rating-party-progression.md)
- [Interregional League circuit](wayfarer-interregional-league-circuit.md)
