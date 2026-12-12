# Sevii Masters: partner and tag format

Implemented: No
Live doc: [Sevii Masters](../../specs/sevii-masters.md)
PRD: [Sevii Masters roadmap PRD](../prds/sevii-masters.md)

The Masters will play as a team game: the player and a partner they asked by
phone face four pairs from an eight-strong lineup in tag matches, then the
partner in a singles final. The live Masters has a five-seat singles lineup,
no partner, and no calls. Everything here builds on that and on
[Leagues](../../specs/leagues.md).

## Lineup changes

The Masters runs [Selection and order](../../specs/leagues.md#selection-and-order) with
the live Masters' rules plus these changes:

1. **Partner first.** Before anything else, resolve the [partner](#partner)
   and remove them from the eligible trainers for this event.
2. **Eight seats.** The lineup size becomes eight, and Master seats fill up
   to eight. A Master who is the partner was removed first and has no seat.
3. **Pairs.** After battle order, pair the eight in that order: the first
   and second are pair 1, the third and fourth pair 2, and so on, so the
   strongest two are pair 4. In each pair the first is **opponent A** and
   the second **opponent B**.
4. **Halls.** Match N is pair N's [tag match](#tag-matches), fought in the
   Masters' [hall](../../specs/leagues.md#halls) N, for N from 1 to 4; match 5 is the
   [final](#the-final) against the partner in the Champion's Room.
5. **Event lineup.** An accepted event's lineup holds the eight and the
   partner (`characterId`, TR, composed team); a declined event holds only
   the eight. The most recent resolved lineup holds the partner too after an
   accepted event.
6. **Title.** If the player loses the final, the reigning champion is the
   partner, who beat them. A loss in a hall or leaving before the final
   crowns the frozen lineup's strongest.
7. **Calls.** The Masters joins the call rotation. Its calls come from the
   caretaker, and the first says that Lorelei, who is from Four Island, spoke
   of the player.

## Partner

At the Masters the player fights beside a **partner**: the notable trainer
they last asked. The saved **partner choice** is none or one `characterId`.

- **Asking.** The player can ask any contact to be their partner once they
  are a Master (the Masters knows them), by phone only: from the phone's
  contact list whenever they can make a call (in the overworld, with no
  script, battle, or ceremony running). The contact exists from Friend, so
  any Friend or closer can be asked; there is no in-person ask at
  [haunts](../../specs/notable-haunts.md#talk-flow). The ask always succeeds: it
  saves that contact as the partner choice, replacing any earlier one, and
  does nothing else. Only a league-eligible contact can be asked (Tate & Liza
  give no number), and no trait, TR, or reign check applies: Friend or above
  is the only requirement.
- **Default.** With no partner choice (the player has never asked anyone),
  the partner is **Lorelei**, who spoke of the player to the caretaker. She
  needs no friendship.
- **Resolution.** The partner is resolved when the player accepts or
  declines a Masters invitation, before any other selection step: the
  partner choice, or Lorelei without one. An accepted event records that
  partner in its event lineup (see [Lineup changes](#lineup-changes)), so asking someone else while
  it waits changes only later Masters events. A declined event reads the
  partner only to keep them out of its lineup; they do not play in it.

The partner is never in the lineup, is a notable trainer like any other
(their own TR, team, and AI), and plays no part in Indigo or Hoenn events.
Battling as a partner needs a back pic, so league eligibility at every
league includes one ([Registry and
eligibility](../../specs/leagues.md#registry-and-eligibility)).

## Run

The run follows [Active run and dispatch](../../specs/leagues.md#active-run-and-dispatch),
with the partner and their team from the event lineup; a later partner
choice never mutates an event lineup.

### Party and heal

In a tag match each trainer brings three Pokémon, the engine's fixed
per-trainer share of a multi battle. The player's three come from their
current party, and their state carries from hall to hall:

1. **Choose three.** At each hall's door (matches 1-4), after the pair is
   introduced, the player picks three party members on the engine's
   existing choose-3 screen (`ChooseHalfPartyForBattle` in
   [script_pokemon_util.c](../../../game/src/script_pokemon_util.c)). The
   screen's own rules apply: it refuses fainted Pokémon, and it accepts one
   or two when the player chooses fewer, so a party with fewer than three
   able Pokémon can still fight. Cancelling returns to the door with nothing
   started, as Mossdeep's Steven battle does.
2. **Save and reduce.** Save the whole party as the backup
   (`SavePlayerParty`), record the chosen slots as the run's tag selection,
   then reduce the battle party to the three in the chosen order
   (`ReducePlayerPartyToSelectedMons`, which the `multi_2_vs_2` macro's
   `multi_do` runs); the partner's three fill `gPlayerParty[3..5]`.
3. **Restore.** When the battle ends, won or lost, write each of the three
   back to its original slot in the backup, then reload the whole party, as
   `CB2_EndDebugBattle` in
   [battle_setup.c](../../../game/src/battle_setup.c) does with
   `frontier.selectedPartyMons` and `LoadPlayerParty`, and clear the tag
   selection. The three keep their HP, PP, status, fainting, experience,
   levels, and consumed items; the rest of the party is untouched; the
   partner's Pokémon leave with the battle. The multi macro's own
   end-of-battle copy stays skipped (`MULTI_BATTLE_CHOOSE_MONS`), so this is
   the only restore. A tag match loss restores the party first, then blacks
   out as [Loss](../../specs/leagues.md#loss) describes.
4. **No heal between halls.** Damage carries over: nothing heals the party
   between matches 1-4 beyond what the player does themselves, as between
   any two league matches. The pair and the partner are built fresh from the
   event lineup for each match.
5. **Full heal before the final.** When match 4 is won and the party is
   restored, fully heal the player's whole party (HP, PP, and status), and
   the partner's team is built fresh for the final: both sides start it
   whole.

### Reset

No save point exists between the choice and the end of the restore: the
choose-3 screen, the battle, and the restore run in one script, so a reset
at any moment of a tag match reloads the last save, where the party is whole
and no tag selection is recorded. That is neither a win nor a loss: the run
resumes wherever that save was made, and the match is fought again, as after
a reset in any league match. A save routine that ever runs in that window
(such as a future autosave) must write the backup as the party, never the
reduced battle party; [load validation](#load-validation) recovers such a
save.

## Battle construction

Masters matches follow [Battle construction](../../specs/leagues.md#battle-construction):
each trainer fights with their own stored team at their own TR, with the
hall condition written as for any league match.

### Tag matches

Masters matches 1-4 are tag matches: the player and the partner against
pair N, in the engine's existing two-versus-two partner battle. Mossdeep's
Steven battle
([scripts](../../../game/data/maps/MossdeepCity_SpaceCenter_2F/scripts.inc))
is the reference flow: `SavePlayerParty`, then `ChooseHalfPartyForBattle`,
then the `multi_2_vs_2` macro
([battle_tower.inc](../../../game/asm/macros/battle_frontier/battle_tower.inc)),
which calls `SetMultiTrainerBattle`
([battle_setup.c](../../../game/src/battle_setup.c)) and starts
`SPECIAL_BATTLE_MULTI` in
[battle_special.c](../../../game/src/battle_special.c); that sets
`BATTLE_TYPE_TRAINER | DOUBLE | TWO_OPPONENTS | MULTI | INGAME_PARTNER` and
calls `FillPartnerParty`, and the script then reads `VAR_RESULT` and calls
`SetCB2WhiteOut` on a loss.

- **Three each.** The engine fixes three Pokémon per trainer: the player's
  in `gPlayerParty[0..2]`, the partner's in `gPlayerParty[3..5]`
  ([battle_partner.c](../../../game/src/battle_partner.c) caps them at 3), and
  each opponent's half of `gEnemyParty`, capped at `PARTY_SIZE / 2` in a
  two-opponent battle (`CreateNPCTrainerPartyInternal` in
  [battle_main.c](../../../game/src/battle_main.c)). Opponent A fills the first
  half and opponent B the second.
- **Best three, aces first.** Each notable trainer in a tag match brings
  the last three members of their stored team's
  [battle order](../../specs/notable-trainers.md#rosters) (all of it with fewer than
  three), in that order. Battle order sends fillers first and aces last,
  and a roster has one to three aces, so this takes every ace, then the
  filler slots closest to them in battle order (the lowest-numbered filler
  slots in the team); the signature Pokémon still comes out last. Every
  member keeps the species, level, moves, item, ability, nature, and IVs/EVs
  the stored team resolved for it (its moves resolved against the whole
  team), so a Pokémon is the same in a tag match as anywhere else. Brock's
  full team (Omastar, Kabutops, Crobat, Golem, Aerodactyl, Steelix) brings
  Golem, Aerodactyl, Steelix.
- **Notable team path.** Trainer scaling skips these battles: the scaling
  context excludes `BATTLE_TYPE_INGAME_PARTNER`
  (`IsTrainerScalingBattleContext` in
  [trainer_party_scaling.c](../../../game/src/trainer_party_scaling.c)), and
  league rosters are skipped under `BATTLE_TYPE_TWO_OPPONENTS` in
  battle_main.c. A Masters tag match must build both opponents and the
  partner from the event lineup's stored teams through a notable team path
  that those exclusions do not stop; every other partner or two-opponent
  battle keeps its construction.
- **Runtime partner slot.** Partners are the static `gBattlePartners`
  ([battle_partners.party](../../../game/src/data/battle_partners.party)).
  Reserve one runtime partner slot whose trainer struct (name, class,
  front pic, back pic, AI flags) and three-member party are filled for each
  battle from the partner's stored snapshot and presentation, and point
  `gPartnerTrainerId` at it; `FillPartnerParty` builds `gPlayerParty[3..5]`
  from that party. No other partner entry changes.
- **AI.** Opponent A, opponent B, and the partner each get their own AI
  flags from their own snapshot, as
  [Trainer AI](../../specs/trainer-ai.md#options-and-double-battles) maps them to
  battlers.
- **Money.** `Cmd_getmoneyreward` in
  [battle_script_commands.c](../../../game/src/battle_script_commands.c) adds
  both opponents' rewards, each from their authored party's last level. A
  tag match uses the snapshot level basis instead: each opponent's reward
  reads the level of the last member they bring (their signature Pokémon)
  with their class's rate, and the two are summed as the engine sums them.
- **Experience and whiteout.** The player's Pokémon gain experience as
  usual; the partner's gain none (the engine skips partner slots under
  `BATTLE_TYPE_INGAME_PARTNER`). With `B_MULTI_BATTLE_WHITEOUT` at
  `GEN_LATEST` ([config](../../../game/include/config/battle.h)), the match is
  lost only when the player's and the partner's Pokémon have all fainted.
- **Halls.** The [hall condition](../../specs/leagues.md#hall-condition) is written the
  same way. The player and partner share one side and the pair the other;
  each side's starting status covers both battlers on that side, and
  starting hazards hit all four leads, two per side, as Bruno's Hall's
  Stealth Rock does; a Sticky Web start would lower the Speed of each
  grounded lead the same way.
- **Rooms.** The Masters
  [room scripts](../../../game/data/scripts/wayfarer_masters_league.inc)
  (`wayfarer_masters_league.inc`) start one singles battle per room, and
  each HNS hall room map holds one opponent object. Each of the four tag
  halls needs a second opponent object for opponent B, and its script
  starts the tag match through the flow above.

### The final

Match 5 at the Masters is a singles battle in the neutral Champion's Room
against the partner, after the [full heal](#party-and-heal): the player's
whole party against the partner's whole stored team, in its battle order.
It is built like any league match: the partner's snapshot, AI flags from
[Trainer AI](../../specs/trainer-ai.md) at their TR, and prize money as in any league
singles match. Winning it wins the event; losing it crowns the partner
([Lineup changes](#lineup-changes)).

## Saved state

On top of the live Masters' saved state:

- the [partner choice](#partner): none or one `characterId`;
- in the active run, the **tag selection**: the party slots the player
  chose at the current door, present only between that choice and the end
  of its party restore; and
- the composed teams of the eight and the partner, which live in
  `PokemonStorage` with the league teams (the room comes from the
  [save layout](../../specs/notable-world-simulation.md#where-it-lives) decision to drop one PC box,
  14 to 13).

New Game saves no partner choice.

## Load validation

- **Mid-tag recovery.** On every load, first, a Masters run holding a tag
  selection was saved between a door's choice and its restore. Its saved
  party is the whole backup from the door, so keep that party as it is, clear
  the tag selection, and resume the run at that match's door with the match
  unfought; the reset is neither a win nor a loss. A tag selection that names
  slots outside the saved party is corrupt.
- **Pruning.** Clear a partner choice naming a character no longer in the
  registry (Lorelei steps in again), and, if a content version differs from
  the build's, one who is no longer an eligible character.
- **Checks.** An accepted Masters event holds eight distinct eligible
  characters and an eligible partner who is none of the eight. The most
  recent resolved lineup may hold eight or nine distinct known characters.
  The partner choice is none or a known eligible character at friendship
  stage Friend or above. A tag selection exists only in a Masters run at
  matches 1-4 and names one to three distinct party slots.

## Presentation

Accepting names the four pairs in order, which of the eight hold a Master's
seat, and the partner who will join the player. When the run starts, the
caretaker introduces the pairs in the lobby, and each hall's door names its
pair along with the hall and its condition. The player asks a partner with an
outgoing phone call to a contact ([phone calls](../../../game/src/match_call.c));
the contact agrees, and the call says they will join the player at the next
Masters event. The phone's contact list shows who can be asked and who is the
current partner. In the tag matches the partner appears beside the player with
their back pic, and in the final they are the opponent and the last opponent of
the event, with their own lines.

## Balance report

The league balance report will show the tag format: the partner, eight-seat
Masters lineups, the pairs, and each notable's three for a tag match.

## Acceptance

1. **Registry.** The build holds at least nine eligible trainers (the eight
   and a partner); Lorelei is eligible; every eligible trainer has a back
   pic for partnering.
2. **Lineup.** Eight seats with the eight highest scores and ties at the last
   seat broken by `characterId`; the partner never seated (a Master who is the
   partner gives up the seat and the next score moves in); the same eight
   whether the player accepts or declines with the same partner; pairs taken
   two by two in battle order.
3. **Partner.** With no ask, the partner is Lorelei, with or without her
   number; asking any contact always succeeds and sets the partner, the latest
   ask winning; a trainer below Friend and Tate & Liza cannot be asked, and no
   one can be asked before the player is a Master; an ask while an accepted
   Masters event waits leaves that event's partner and lineup unchanged and
   applies to the next. Accepting saves the partner with the lineup.
4. **Title.** A loss in the final crowns the partner, with a Gallery win.
5. **Tag matches.** Each tag match is a two-versus-two partner battle
   against its pair, opponent A the weaker, under its hall's condition,
   with starting hazards on all four leads. Each notable brings the last
   three of their stored battle order, with fixtures for teams of one, two,
   three, and six members and one, two, and three aces, each member matching
   its stored species, level, moves, and item. Both opponents and the
   partner come from the event lineup despite the scaling exclusions;
   the runtime partner slot shows the partner's name, class, pics, and AI,
   and no static partner changes. The AI of battlers 1, 2, and 3 is written.
   Prize money sums both opponents at their snapshot levels; the partner's
   Pokémon gain no experience; the match goes on while the partner can
   still fight. Mossdeep's Steven battle and every other partner or
   two-opponent battle are built as before.
6. **Party and heal.** At each door the player picks one to three able
   Pokémon, and cancelling starts nothing; after a win or a loss the fought
   Pokémon return to their own slots with their damage, experience, and
   evolutions, and the rest of the party is unchanged; a tag match loss
   restores the party before the blackout; damage carries from hall to hall;
   after hall 4 the whole party is fully healed, and the final uses the
   player's whole party against the partner's whole team. A reset at any
   moment of a tag match reloads a save with the whole party and no tag
   selection.
7. **Presentation.** The Masters' calls come from the caretaker, the first
   naming Lorelei; accepting names the pairs, the Master seats, and the
   partner; the partner shows their back pic beside the player.
8. **Load validation.** Corrupt partner choices and tag selections are
   rejected without regenerating or rewarding.

## Later

- The caretaker's later calls and lines, and what the Masters Gallery shows
  beyond each winner's count.
- Partnering as a source of friendship points
  ([Notable trainers](../../specs/notable-trainers.md#friendship)).
- Picky partners who can refuse, by a higher stage or by trait (such as
  aloof).
- Gifts and trades with contacts.
