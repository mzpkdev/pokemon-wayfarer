# Sevii Masters

PRD: [Sevii Masters](../prds/sevii-masters.md)
Implemented: Yes

Not built yet: see [roadmap](../roadmap/specs/sevii-masters.md).

The Sevii Masters is an off-the-record club, one of the three
[Leagues](leagues.md). A player becomes a **Master** with lifetime wins at
both Indigo and Hoenn, and then accepts a Masters event at the house's lobby.
Its lineup has five seats, with guaranteed **Master seats** for notable
trainers who have reigned at both Indigo and Hoenn, and the aloof rule off.
A notable trainer's phone number comes when their
[friendship](notable-trainers.md#friendship) reaches Friend. The **Masters
Gallery** tallies every Masters winner.

## Scope

Own, for the Sevii Masters in `IS_WAYFARER`: its identity and presentation,
the Master rule, the Masters' changes to lineup selection (Master seats and
no aloof rule), the Masters' title rules, the Masters Gallery, the Masters'
saved state and load validation, its balance report, and its acceptance.

- [Leagues](leagues.md) owns the shared machinery this spec plugs into: the
  league registry (with the Masters as league 2, a neutral location) and
  eligibility, invitations (the qualification gate, the countdown, which
  league calls, accepting and declining), fatigue, the league score, the base
  selection steps and battle order, the halls and their conditions (the
  Masters' four halls and Champion's Room included), the event lineup, the
  reigning champion and the Indigo and Hoenn reign flags, the lifecycle,
  dispatch, battle construction, and the saved-state and load-validation
  framework. This spec states only where the Masters differs.
- [Notable trainers](notable-trainers.md) owns the trainers themselves:
  TR, teams, rosters, battle order, and the aloof trait. This spec reads a
  trainer's stored team and never restates how it is composed.

## Identity

The Masters is presented as an off-the-record club, not an official league:
a hidden basement under Seven Island's battle house (the Masters House
entrance), where champions find out who is actually best. An old caretaker,
the retired trainer who runs the house, keeps the door. Its title is the
Masters title, never a regional Champion title, and a win brings no Hall of
Fame registration or Ribbon. The final HNS ceremony room is the
[Masters Gallery](#masters-gallery).

### Master

A **Master** is anyone, the player or a notable trainer, who has been
champion at both Indigo and Hoenn at some point, whether or not they reign
anywhere now:

- A notable trainer is a Master, for good, once both
  [reign flags](leagues.md#reign-records) are set (has reigned at Indigo and
  has reigned at Hoenn).
- The player is a Master once they have lifetime wins at both Indigo and
  Hoenn (`indigoCleared` and `hoennCleared`), in either order; the saved
  first-league-win facts already record that, so the player has no reign
  flags.

A Masters title never counts ([it sets no reign
flag](leagues.md#reign-records)), and a lifetime win at only one of Indigo and
Hoenn, or a Masters win, never makes anyone a Master.
Being a Master changes only the Masters: a Master accepts its event from the
caretaker at the house (the Masters is not in the
[call rotation](leagues.md#which-league-calls)), and notable trainers who
are Masters get guaranteed seats. Winning the Masters adds a Gallery win and
gives no new status.

## Phone contacts

A notable trainer other than the Tate & Liza duo is a **contact** on the
phone ([phone calls](../../game/src/match_call.c)) when their
[friendship stage](notable-trainers.md#friendship) is Friend or above, and
the player then holds their phone number. The number is handed over when the
score first crosses the Friend threshold, by any route: the first committed
win against them (a Gym, rematch, story, or league battle) and finished haunt
quests each add to it, and a win alone never reaches it. Nothing else adds: a
loss, a draw, fleeing, a declined league event, and debug battles add no
friendship. Friendship never decreases, so a contact stays one. Tate & Liza
keep a score but give no number.

[Notable trainers](notable-trainers.md#phone-contacts) owns contacts on the
phone: the contact list, and a call (greeting, where they are, farewell).
[Notable haunts](../roadmap/specs/notable-haunts.md#talk-flow) read the friendship stage, not
the phone.

## Lineup

The Masters runs [Selection and order](leagues.md#selection-and-order) with
these changes:

1. **No aloof rule.** The Masters is elite by definition, so there is no base
   lineup, no base lineup level, and no aloof check: every eligible trainer
   stays eligible, however far above the others.
2. **Master seats.** Before the lineup is filled, rank the eligible notable
   trainers who are [Masters](#master) by league score, ties by ascending
   `characterId`, and seat the top five (all of them if fewer than five).
   Fatigue lowers a Master's league score but never removes the guarantee.
   The remaining seats go to the highest league scores among everyone else
   still eligible, as at any league. Being a Master gives no seat at Indigo
   or Hoenn.

Everything else, TR, willingness and fatigue (with the Masters as a neutral
location, home to everyone), the league score, battle order, and the
tie-breaks, is the shared rule. The same world progress, most recent
resolved lineup, reign records, and content always give the same five; the
reign records are the only history the Masters adds.

## Event lineup

An accepted Masters event's [event lineup](leagues.md#event-lineup) is the
shared one: the five in battle order. A declined Masters event saves the
five `characterId`s and composes no teams.

## Title

The Masters has a [reigning champion](leagues.md#reigning-champion) like any
league. A loss in any match or leaving before the end crowns the frozen
lineup's strongest, and a decline the strongest of the lineup computed at
decline, as at any league.

### Masters Gallery

The Masters Gallery, the final ceremony room on the basement wall, tallies
each Masters winner's wins, adding one for the winner of every resolved
Masters event: the player after a win, otherwise the reigning champion that
event crowned (after a decline, a loss, or leaving), so trainers who won
events the player declined appear too. It keeps a saved win count per
winner (one per notable trainer and one for the player), shown on the wall;
a count stops at its maximum rather than wrapping. The Gallery win is
committed in the same transaction as the title
([Lifecycle](leagues.md#lifecycle)).

Every Masters win, first or repeat, gives the player a Gallery win, the
prize money of its battles, and the title, and nothing else: no regional
awards, Hall of Fame registration, Ribbon, or new status
([First and repeat wins](leagues.md#first-and-repeat-wins)).

## Run

The run follows [Active run and dispatch](leagues.md#active-run-and-dispatch)
and [Battle construction](leagues.md#battle-construction): five singles
matches, each trainer fighting with their own stored team at their own TR,
the hall condition written as for any league match. Each hall (Will's, Koga's,
Bruno's and Karen's, then the Champion's Room) holds one opponent, and the
room script offers the battle at the opponent's door (the player may decline
and leave), starts one singles battle, records the victory and opens the
passage. Winning the fifth match ends the event in the Masters Gallery.

## Saved state

The Masters adds to the [league saved state](leagues.md#saved-state):

- no contact state of its own: a contact is read from
  [friendship](notable-trainers.md#friendship), which Notable trainers save;
  and
- the [Masters Gallery](#masters-gallery) win counts, one per notable
  trainer and one for the player.

New Game saves every Gallery count 0.

## Load validation

The Masters adds to [Load validation](leagues.md#load-validation):

- **Pruning.** Alongside the shared pruning, drop the Gallery counts of
  characters no longer in the registry (friendship scores prune under
  [Notable trainers](notable-trainers.md#friendship)), keeping the rest.
- **Checks.** Gallery counts exist only for known notable trainers (and the
  player's Gallery count). A trainer reigning at the Masters has a Gallery
  count of at least 1, and so does the player reigning there.

## Presentation

The caretaker offers the Masters event at the house, and names the Masters'
reigning champion there. The Masters Gallery shows every recorded winner
([Masters Gallery](#masters-gallery)). Dialogue cannot assume Lance ends the
Masters, and the Masters never calls its winner a regional Champion.

## Balance report

The [league balance report](leagues.md#balance-report) also shows, for each
invitation, the Master seats in the frozen lineup, and after the run the
notable Masters and the Masters Gallery; for a selected Masters event, each
trainer's Master status, the Master seats, and that the aloof rule is off.

## Acceptance

Alongside [Leagues acceptance](leagues.md#acceptance):

1. **Master.** A trainer who reigned at only one of Indigo and Hoenn is not a
   Master, and a Masters title never makes one; the second of the player's
   Indigo and Hoenn first wins makes them a Master.
2. **Lineup.** No base lineup, and every aloof trainer eligible however far
   above the others; a Master seated over a higher-scoring trainer who is
   not one, more than five Masters seated by league score with ties by
   `characterId`, a fatigued Master keeping the seat, and Master status
   ignored at Indigo and Hoenn; five seats with the five highest scores and
   ties at the last seat broken by `characterId`; the same five whether the
   player accepts or declines.
3. **Contacts.** A trainer is a contact exactly when their friendship stage
   is Friend or above; the number is handed over once, when the score first
   crosses the Friend threshold, from a first win together with finished
   haunt quests; a win alone never crosses it; talks, a loss, a decline, and
   debug battles add none; Tate & Liza give no number.
4. **Title and Gallery.** A decline adds the new champion's Gallery win and
   no reign flag; a loss or leaving crowns the lineup's strongest with a
   Gallery win; a Masters win adds the player's Gallery win and no status,
   and a repeat win gives prize money, the title, and the Gallery win only.
   A new game has every Gallery count 0. The Gallery shows the winners of
   declined Masters events too.
5. **Load validation.** Corrupt Gallery counts are rejected without
   regenerating or rewarding, and so is a trainer reigning at the Masters
   with a Gallery count of 0. A character removed by a content change
   that had a Gallery count is pruned, not rejected.

## References

- [Sevii Masters PRD](../prds/sevii-masters.md)
- [Leagues](leagues.md)
- [Notable trainers](notable-trainers.md)
- [Notable haunts](../roadmap/specs/notable-haunts.md)
- [Interregional League circuit](wayfarer-interregional-league-circuit.md)
