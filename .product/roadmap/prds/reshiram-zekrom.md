# Reshiram and Zekrom, together

Implemented: No

Two dragons, one white and one black, fight at the bottom of Meteor Falls. When
the player steps in, both turn on them at once.

## Intent

Every other legendary in the game is one Pokémon against one. This is a battle
with two at the same time, and it asks a question no other does: which one do
you want today?

Reshiram and Zekrom have no source in the game. In Pokémon Black and White they
are two halves of one dragon that fell out and never stopped fighting. Hoenn is
the home of Gen V, and Meteor Falls is its cave for Dragon trainers.

## Design

### Finding them

They appear at Trainer Rating 120, and stay until they are caught. There is no
quest, item, time of day or luck involved.

They are in the last room of Meteor Falls, at the far end of the pool, on either
side of the Dragon Claw TM. Getting there takes Waterfall and Surf, as it does
today.

John and Jay, the old couple who battle as a pair in the same cave, tell the
player about them. Talking to the couple is optional.

### The battle

1. Talking to either dragon starts a battle against **both**, each at level 70.
   The player needs two Pokémon able to fight.
2. While both are there, no Ball can be thrown. This is already the rule for two
   wild Pokémon.
3. A dragon brought down to its last HP [doesn't faint](../../prds/legendaries-never-faint.md).
   It clings on and flees, and **the other one stays and keeps fighting**.
4. Now the player can throw Balls at the one that is left.

So the player picks which dragon to chase off and which to catch.

### Only one flees each turn

One attack can hit both dragons. If both would be driven off in the same turn,
the first one flees and the other holds on at 1 HP. Otherwise a single
Earthquake could cost the player the whole day.

On a later turn, the one that stayed can be driven off as usual.

### How it can end

| What happens | What the player finds next |
| --- | --- |
| One is driven off, the other caught | The one that fled is back the next in-game day, alone |
| Both are driven off, on different turns | Both are back the next in-game day |
| One is driven off, then the player runs or teleports | The one left is there on the next visit, and the other the next in-game day |
| The player runs or teleports with both still there | Both are there on the next visit |
| The player loses, at any point | Both are there on the next visit |

Only catching is permanent.

### One dragon left

When only one is there, because the other is caught or resting, it is a normal
battle: one on one, one Pokémon is enough, and Balls work from the first turn.

## Boundaries

- No new map, item, quest or character.
- No story or Hall of Fame is needed, in any region.
- Kyurem, its fused forms and the DNA Splicers are not part of this.
- Other legendaries keep fleeing exactly as they do now.
- The Dragon Claw TM stays where it is and can be taken without a battle.

## Balance

- **Their moves help each other.** At level 70, Reshiram knows Fusion Flare and
  Zekrom knows Fusion Bolt. Each doubles in power when it comes right after the
  other. Driving one off quickly is the way to survive.
- **The price of the choice is a day.** The dragon that flees comes back at full
  health, but alone, so the second catch is easier than the first.
- **Hitting both can pay off.** Weakening both and finishing them with one attack
  leaves the second at 1 HP, easy to catch. This is accepted. It takes care to set
  up, and any more damage on a later turn drives it off.
- A challenge with a party of one Pokémon can't fight two at once. There, talking
  to a dragon starts a one-on-one battle with that dragon.

## Presentation

In the room, the dragons face each other, not the entrance. When the player talks
to one, both cry out and turn to the player.

In battle:

> Oh! A wild RESHIRAM and ZEKROM appeared!

When the first is driven off, it slides off the screen:

> RESHIRAM clung on with the last of its strength!
>
> The wild RESHIRAM fled!

When the second would be driven off in the same turn, only the first line plays.

With only one Pokémon able to fight:

> Two dragons stand before you. You need two POKéMON able to battle!

John, after his battle, from Trainer Rating 120 until one of the dragons is caught:

> JOHN: Two dragons are fighting at the very bottom of this cave. One is white,
> and the other is black.

Jay:

> JAY: When we argue, we settle it with a POKéMON battle. Those two dragons down
> below must be having quite an argument…

## Playtesting

- Does the player understand that attacking one means giving it up for the day?
- Is 2-on-2 at level 70 hard but fair, above all when both Fusion moves land?
- Does anyone use the 1 HP trick, and does it feel clever or cheap?
- Do the two 64x64 sprites look right beside each other, with the TM between them?
- Do players find the room without the couple's hint?

## References

- [Specification](../specs/reshiram-zekrom.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Wild double battles](../../prds/wild-double-battles.md)
- [Home Pokédex lists](../../prds/home-pokedex-lists.md)
