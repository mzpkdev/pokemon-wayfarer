# Genesect in the Bug-Catching Contest

Implemented: No

National Park holds the Bug-Catching Contest every Tuesday, Thursday and
Saturday. A player who has won once has little reason to come back. Genesect, a
Bug-type mythical with no source in the game, gives them one.

## Intent

The contest asks for the best bug in the park. One day the best bug in the park
is a legend, and the player has eight minutes, one Pokémon and a bag of Sport
Balls.

It is the only legendary met under contest rules. The rest of the game's
legendaries are fought with a full team; this one is a test of one well-chosen
partner.

## Design

### The steps

1. **Win the contest once,** on any day and with any bug.
2. **Hear about it.** From then on, both gate attendants mention that something
   big has been scaring the bugs.
3. **Enter the next contest.** Genesect is standing in the tall grass at the
   far west of the park, in plain sight.
4. **Battle it** with the one Pokémon brought in.
5. **Catch it and the contest ends there.** Nothing else in the park can beat
   it, so the player goes straight to the judging and wins.

Genesect is there on all three contest days until it is caught.

### Meeting Genesect

- Below TR 120 it watches the player warily, like Wayfarer's other legendaries.
  The contest goes on as usual.
- At TR 120 the battle starts.
- It follows the standing rule: it
  [never faints](../../prds/legendaries-never-faint.md).

| How the battle ends | What happens |
| --- | --- |
| Caught | The contest ends and Genesect is judged |
| Driven off at 1 HP | It is gone for the rest of this contest, and back at the next one |
| The player runs | It stays where it is, and can be tried again while time is left |
| The player loses | The contest is over, as with any loss. It is back at the next one |

The clock does not cut a battle short. If time runs out during the battle, the
contest ends afterwards.

### The judging

Genesect takes first place, with its own lines from the judge and the other
catchers. The prize is the usual first prize. Genesect goes to the PC, like any
contest catch.

### One contest a day

The contest is meant to be entered once a day, and the attendants already have a
line for players who have been. But nothing records the visit, so today it can
be entered again and again. This feature fixes that. Without it, "the next
contest" would be a minute away.

### Every bug on the stage

The judging shows the player's catch on stage, but only for ten species. Most of
the Thursday and Saturday bugs leave an empty spot. This feature makes the stage
show any catch, Genesect included.

## Boundaries

- No new map, quest or item.
- How the judge scores other bugs, the prizes, the contest days and the wild
  tables do not change.
- The player's own Balls and items still work in the contest, as now.
- Genesect carries no Drive and has no other forms here.
- Other legendaries do not join the contest.

## Balance

Genesect is level 50, like most of Wayfarer's mythicals. The bugs around it are
far weaker, which is part of the scene.

With Genesect asleep and at 1 HP, 30 Sport Balls give a little better than even
odds, about 60%. Awake and at half health, it is closer to 30%. The right partner
matters more than luck: it needs to survive, put Genesect to sleep and lower its
HP without driving it off.

## Presentation

The attendants' line, once the player has won and until Genesect is caught:

> Something big has been scaring the bugs.
>
> It keeps to the tall grass on the far west side.

The judge:

> In all my years of judging, I've never seen anything like it…
>
> The winner is {PLAYER}, with GENESECT!

Shaun, who says during the contest that he is only looking for rare Pokémon:

> SHAUN: That's the rarest one I've ever seen!

## Interactions

- **Pokédex:** Genesect becomes obtainable. It is mythical, so no list ever
  required it.
- **Earlier wins:** the game does not remember them, so a player who has won
  before must win once more.

## Playtesting

- Do players who have won once come back and notice Genesect?
- Is eight minutes enough to walk over, battle, and still feel the clock?
- Does losing Genesect for a whole contest feel fair after a mistake?

## References

- [Specification](../specs/bug-contest-genesect.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Safari Zones and the Bug-Catching Contest](../../specs/safari-zones.md#the-bug-catching-contest)
