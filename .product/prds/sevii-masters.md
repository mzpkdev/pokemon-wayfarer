# Sevii Masters

Implemented: Yes
Specification: [Sevii Masters specification](../specs/sevii-masters.md)

Not built yet: see [roadmap](../roadmap/prds/sevii-masters.md).

The Sevii Masters is an off-the-record club for champions, one of the three
[Leagues](leagues.md). A player who has won both Indigo and Hoenn is a Master
and can enter it. Notable trainers who are Masters have guaranteed seats. A
notable trainer gives the player their phone number once they become a
Friend, which the first win over them does. The Masters Gallery tallies every
winner. Balance is informational for now. Terms follow the
[glossary](player-trainer-rating.md#glossary).

## Intent

Indigo and Hoenn crown regional champions; the Sevii Masters is where those
champions find out who is actually best. It is a secret reward for having
conquered both regions: a hidden club with its own rules, where the best
trainers in the world turn up. It shares the [Leagues](leagues.md) machinery
(invitations, league scores, halls, and titles) and changes only what makes
it the Masters.

## Design

**The club.** The Masters isn't an official league. It lives in a hidden
basement under Seven Island's battle house: an off-the-record club where
champions find out who is actually best. An old caretaker, the retired
trainer who runs the house, keeps the door. It gives no regional title,
Hall of Fame, or Ribbon.

**Masters.** A **Master** is anyone, the player or a notable trainer, who
has been champion at both Indigo and Hoenn at some point, whether or not
they reign there now. A Masters title never counts toward it. The game
remembers, for each notable trainer, whether they have ever reigned at
Indigo and at Hoenn ([Leagues](leagues.md#design)); once both are true,
they are a Master for good. The player's first wins at both Indigo and
Hoenn, in either order, make them a Master.

**When the Masters knows you.** Once the player is a Master, the caretaker
offers them a Masters event at the house. Until then the house does not
offer one.

**The lineup.** The Masters is elite by definition, the company aloof
trainers seek, so the aloof rule doesn't apply there: there is no base
lineup, and everyone may come. Its lineup has five opponents. Notable
trainers who are Masters get guaranteed seats; if more than five are
Masters, the five with the highest league scores sit. The remaining seats go
to the highest league scores, as anywhere. Fatigue still lowers everyone's
league score, a Master's included, and everyone is at home there. Being a
Master gives no seat at Indigo or Hoenn. The player fights them in battle
order, weakest first, in the Masters' themed halls and the Champion's Room.

**Phone numbers.** When a notable trainer becomes a Friend
([friendship](notable-trainers.md#friendship)), they give the player their
phone number and join the phone's contacts for good. A first win over them,
in any battle, gets halfway; finished quests at haunts do the rest. Tate and
Liza, a duo, give none. [Notable haunts](../roadmap/prds/notable-haunts.md) read the same
friendship for their greetings.

**The title.** A loss in a hall, or leaving before the end, crowns the
lineup's strongest, as at any league. A Masters title never makes anyone a
Master.

**Winning.** Winning the Masters brings a Gallery win, prize money, and the
title, and no new status, first time or again. The **Masters Gallery** on
the basement wall tallies each Masters winner's wins, the player's or a
notable trainer's, including trainers who won the events the player
declined.

## Balance

Informational for now. The balance explorer shows, at the Masters, who has
reigned where, who is a Master, and which seats are guaranteed. With the
aloof rule off, the Champions come to the Masters at any world progress:
Lance (TR 200, level 100) attends from the first Masters event.

## Boundaries

In: the Masters' identity and caretaker, the Master rule, its lineup (five
seats, guaranteed Master seats, no aloof rule), phone numbers, the Masters'
title rules, and the Masters Gallery. The league machinery it shares,
including its halls, belongs to [Leagues](leagues.md).

Out of scope: tag or double battles at Indigo or Hoenn, and any status or
reward for winning the Masters beyond its Gallery win, prize money, and
title.

## Specifications

- [Sevii Masters specification](../specs/sevii-masters.md): the Master rule,
  phone contacts, the Masters' lineup changes, the title and Gallery, saved
  state, load validation, presentation, and acceptance.
- [Leagues specification](../specs/leagues.md): the shared league machinery
  and the halls.

## References

- [Leagues](leagues.md)
- [Notable trainers](notable-trainers.md)
- [Notable haunts](../roadmap/prds/notable-haunts.md)
- [Player Trainer Rating](player-trainer-rating.md)
