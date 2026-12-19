# Victini on Mirage Island

Implemented: No

Mirage Island lies off Route 130, in Hoenn's far south sea. It appears only when
a Pokémon in the party happens to match a hidden daily number: about a 1 in
11,000 chance a day with a full party. Almost no player will ever see it. This
feature lets players find the island, and gives it a resident.

## Intent

A place that comes and goes is a wonderful secret, as long as it does come.
Checking whether the island is out today should become a small habit, and the
first time it is should be a thrill.

Victini belongs there. It has no source in the game, and the original games also
kept it on a small island of its own.

## Design

### When the island appears

- It appears on **one day in every four**, for the whole in-game day. Which of
  the four days is random, so the player can't plan it by counting.
- There are never more than six days in a row without it. An in-game day is
  about two hours of play.
- The old way still works. If a party Pokémon matches the day's hidden number,
  the island is there too.
- A player who is on the island at midnight can stay. It is gone once they leave
  and come back.

### How the player finds out

Pacifidlog Town is nearby, just past Route 131. The old man there already says each day
whether he can see the island. He now also hints that it is worth asking again,
and at what is on it.

Nothing else announces the island. Players who Surf past on the right day can
also simply find it.

### Victini

Victini stands in the open at the north end of the island, near the tall grass.

- It is there whenever the island is, until it is caught.
- Below TR 120 it watches the player warily, like Wayfarer's other legendaries.
  At TR 120 the battle starts.
- It [never faints](../../prds/legendaries-never-faint.md). Driven off, it rests until the
  next in-game day, then is back the next time the island appears.
- After running, teleporting or losing, it is there on the next visit, if the
  island still is.
- Only catching it is permanent.

### The rest of the island

The wild Wynaut and the Berry tree stay as they are. They give players a reason
to visit before they are ready for Victini, and after they have caught it.

## Boundaries

- No new map, quest, item or ticket.
- The island's shape, wild Pokémon and Berry do not change.
- It does not depend on badges, a League or any story. The player needs only
  what it takes to Surf there.
- Mirage Tower, in the desert, is a different place and does not change.

## Balance

Victini is level 50, like Mew and Jirachi.

The island is out about once every eight hours of play, and never stays away for
more than about twelve. A failed attempt costs a wait for the next appearance, which is
longer than for other legendaries. That is the price of the place, and the
reason its days can't be rarer.

## Presentation

The old man in Pacifidlog, when the island is not there:

> I can't see MIRAGE ISLAND today…
>
> But it never stays away for long. Ask me again another day!

When it is, and Victini is on it:

> Oh! Oh my!
> I can see MIRAGE ISLAND today!
>
> And something small and bright is hopping about on it!

When Victini is caught or resting, he says only the first part.

## Interactions

- **Pokédex:** Victini becomes obtainable. It is mythical, so no list ever
  required it.
- **Clock:** resting or waiting for a day to pass follows the in-game clock, as
  everything daily does.

## Playtesting

- Do players learn to ask in Pacifidlog, or do they need a hint elsewhere?
- Is one day in four often enough to feel fair, and rare enough to feel special?
- After driving Victini off, does the longer wait feel worth it?

## References

- [Specification](../specs/mirage-island-victini.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [In-game clock](../../specs/in-game-clock.md)
