# The two heroes and Eternatus

Implemented: No

Two stone wolves stand at the top of Ruin Valley, on Six Island. One carries a
sword in its mouth, and the other has a shield for a face. Alone, the player
can't wake them. With a friend beside them, both wake and fight.

## Intent

Notable trainers already walk with the player and fight beside them, but nothing
in the game asks for it. This gives that friendship a battle of its own.

In Pokémon Sword and Shield, the player and their friend Hop meet Zacian and
Zamazenta together. The Sevii Islands are this game's home for Galar, so the
meeting happens there.

## Design

### Waking them

The statues are there from the start, so players can find them long before they
can use them. To wake them, the player needs both:

- Trainer Rating 120; and
- a notable trainer [walking with them](../../prds/notable-interactions.md).

Any friend will do. There is no quest, item or time of day.

### The battle

1. Touching either statue wakes both. Zacian and Zamazenta, each at level 70,
   fight the player and their friend.
2. The player brings their first three Pokémon able to battle, and the friend
   brings up to three. This is how battles with a friend already work.
3. While both are there, no Ball can be thrown.
4. One brought down to its last HP [doesn't faint](../../prds/legendaries-never-faint.md).
   It flees, and the other stays, as with
   [Reshiram and Zekrom](reshiram-zekrom.md).
5. Now the player can throw Balls at the one that is left.

**The friend's attacks never chase one off.** They stop at 1 HP, so the last hit is
the player's. Poison or weather can still drive one off. If all of the player's
three faint, the friend fights on without holding back.

### How it can end

| What happens | What the player finds next |
| --- | --- |
| One is driven off, the other caught | The one that fled is back the next in-game day, alone |
| Both are driven off, on different turns | Both are back the next in-game day |
| The player runs or teleports | The ones still there are back on the next visit |
| The player loses | Both are there on the next visit |

Only catching is permanent.

### One left

When only one is there, because the other is caught or resting, it wakes for the
player alone. That is a normal battle, one on one, with Balls from the first turn.
The friend watches.

### Runs that can't bring a friend

Nobody can walk with the player in a Normal or Hardcore Nuzlocke, or in a One-Type
run. There, both wake for the player alone, and the player needs two Pokémon able to
battle.

No run's catching rules apply to these three. In a One-Type run, one of another type
goes to the PC, so Eternatus is never out of reach.

### Eternatus

Once both are caught, Eternatus appears at the very bottom of Mt. Ember, in the
room where the Ruby lies. It is level 80, the strongest of the Galar Pokémon, and
the player faces it alone.

It follows the usual rules. It never faints, it rests for a day if driven off, and
it stays until it is caught.

## Boundaries

- No new map, item, quest or character.
- The Crowned forms, the Rusted Sword and the Rusted Shield are not part of this.
- Eternamax Eternatus is not part of this.
- No story or Hall of Fame is needed.
- What friends do elsewhere doesn't change.

## Balance

- **The price is a friendship.** Making a friend and finding them out walking
  takes time, and they must come along to Six Island.
- **The friend helps and doesn't decide.** They soak up attacks and weaken both.
  The last hit is left to the player.
- **A weak friend is fine.** A friend with one or two Pokémon still opens the way.
- **Eternatus gets a lower catch rate.** In the original games any Ball almost
  always catches it. Here it would be caught on the first turn. It gets 3, like
  most legendaries.

## Presentation

The statues use the Pokémon's own sprites in stone grey. When they wake, the
colour comes back and both cry out.

Touching a statue without a friend, from Trainer Rating 120:

> A wolf carved from stone.
>
> There are words below it:
>
> "We stood side by side. So must you."

With a trainer who is only showing the player around their haunt:

> The wolf doesn't stir. Your guide isn't here to fight.

Below 120, with or without a friend:

> A wolf carved from stone. It's cold to the touch.

With a friend:

> The stone is warm…
>
> Both statues began to move!

After the second one is caught:

> The ground shook. Something has woken far below MT. EMBER…

Eternatus, on talking to it:

> The whole cave is beating like a heart…

## Interactions

- **Ruin Valley:** the scientist, the trainers and the Dotted Hole don't change.
- **Mt. Ember:** the Ruby stays where it is, and can be taken before or after.
- **Catching beside a friend:** two problems in today's game can lose a Pokémon
  from the party. They must be fixed first. The specification describes them.

## Playtesting

- Do players understand "side by side" as "bring a friend"?
- Can players get a friend to Six Island without trouble?
- Does the friend's help feel useful when they never finish a battle?
- Does a battle with four Pokémon of up to level 70 drag on?

## References

- [Specification](../specs/galar-heroes.md)
- [Notable interactions](../../prds/notable-interactions.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Reshiram and Zekrom](reshiram-zekrom.md)
