# Legendaries never faint

Implemented: No

Today, knocking out a legendary removes it from the game, usually for good. One
critical hit can cost the player a Pokémon they never get another chance at.
This is the standing rule that replaces that, for every legendary and mythical
Pokémon in Wayfarer, now and later.

## Intent

A legendary should be lost only by never catching it, not by one unlucky hit.
The player can fight at full strength, make mistakes, and come back.

The rule also keeps legendaries feeling powerful: they are never beaten into
the ground, only driven off.

## Design

### The rule

1. **A legendary can't be knocked out.** Anything that would take its last HP
   leaves it at 1 HP instead: an attack, poison, burn, weather, or a move that
   would make it faint by itself.
2. **Then it runs away at once.** There is no turn left to throw a Ball. The
   player sees it cling on, then flee.
3. **It comes back the next in-game day,** fully healed, in the same place and
   at the same level. An in-game day is about two hours of play.
4. **Only catching it is permanent.**

Lowering it to 1 HP on purpose is different. False Swipe would not have knocked
it out, so the legendary stays and the player can throw Balls.

| How the battle ends | What happens |
| --- | --- |
| Caught | It is the player's. The encounter is over for good. |
| Driven off at 1 HP | It rests, and is back the next in-game day. |
| The player runs, teleports or loses | It is there on the next visit, as now. |

### Roaming legendaries

Raikou, Entei, Latias and Latios follow the same rule. One that is driven off
leaves its routes until the next day, then roams again at full health. When a
roamer flees by itself, as they do every turn, it still keeps its wounds and
status.

### Legendaries with a story

Driving a legendary off moves its story on, exactly as defeating it does today.
The Kimono Girls finish their ceremony, Eusine says his goodbye, and Kurt goes
home. The player is never asked to repeat a scene. Only the Pokémon comes back:

| Legendary | Where it returns |
| --- | --- |
| Lugia, Ho-Oh | Its chamber, without the ceremony |
| Suicune | Route 25, without Eusine |
| Celebi | The shrine in Ilex Forest, without the GS Ball |
| Jirachi | The white rock on Mt. Moon answers again at night |
| Groudon, Kyogre | The Weather Institute reports strange weather again |
| Deoxys, Mew | The island's puzzle or chase starts over |
| Arceus | Its second battle only, the one where it can be caught |

### New legendaries

Any legendary added later follows this rule without its own design. A plan that
needs an exception has to say so.

## Boundaries

- Only battles where the legendary can be caught. Arceus's first battle must
  still be won, so it can be beaten there.
- Trainers' legendaries faint normally, and so do the player's own.
- Trainer Rating, levels, catch rates and places do not change.
- Legendaries still run from the same Pokémon and moves as before. This rule
  adds no new way to keep one in battle.
- Earlier saves are not repaired. Some legendaries already knocked out there come
  back, and others stay gone.

## Balance

- Driving a legendary off gives no experience, so it can't be farmed.
- The price of a mistake is the wait and a full-health rematch, plus the Balls
  already thrown. It is not the Pokémon.
- The 1 HP is not a reward. Fleeing at once stops a strong attack from becoming
  a free False Swipe.

## Presentation

In battle:

> LUGIA clung on with the last of its strength!
>
> The wild LUGIA fled!

Back in the field, the line promises the return without naming a time:

> LUGIA is gone for now. It may come back once it has rested.

## Playtesting

- Does the player understand that it will return?
- Is one in-game day long enough to matter, and short enough not to annoy?
- Does anyone feel cheated when it flees from 1 HP without a throw?

## References

- [Specification](../specs/legendaries-never-faint.md)
- [Puzzle legendaries](puzzle-legendaries.md)
- [Genesect in the Bug-Catching Contest](bug-contest-genesect.md)
- [Emerald Lati roaming](emerald-lati-roaming.md)
- [Wild encounters v2: legendaries](../../prds/wild-encounters-v2.md#legendaries)
