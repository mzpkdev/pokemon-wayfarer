# Notable haunts (roadmap)

Implemented: No

Live doc: [Notable haunts](../../prds/notable-haunts.md). Specification: [roadmap spec](../specs/notable-haunts.md).

## Gym Leader rematches

Haunts host no rematches, and retiring the Saffron Dojo rematch room left
Kanto's and Johto's Gym Leaders with none, and they get none for now. The planned home is the leader's own Gym:
after the badge, once a day, the leader offers a rematch on the spot
([spec](../specs/notable-haunts.md#later)). Blue's post-Indigo Dojo battle
would come back there as Viridian's rematch, which changes the
[Viridian finale](../../specs/frlg-kanto-viridian-finale.md)'s rules.
Rematches at haunts or at other rematch spots stay open too.

## Other regions

The Johto, Hoenn, Sevii, and Alola haunt lists are drafts, not in the ROM
([spec](../specs/notable-haunts.md#other-regions)). Until they join the
catalog, only the travellers among Johto's and Hoenn's trainers are placed,
all at Kanto's haunts.

Johto has a draft list of nineteen haunts, from Cherrygrove City to Mt.
Silver, covering all twelve quest types. Wanted gets its first place at
the National Park, and Handicap at Sprout Tower, whose pool holds only
trainers far enough ahead to offer one: Drake, Will, Koga, and Bruno in
the first badges, and nobody after, so the tower stands empty then. Each
region now opens its own haunts each day, so adding Johto leaves every
Kanto day as it was. The
[specification](../specs/notable-haunts.md#johto-haunts) lists them; none is
worked through yet.

Hoenn has a draft list of eighteen, from Oldale Town to the Battle
Frontier, also covering all twelve quest types: Wanted at the Hoenn Safari Zone,
Handicap at Trainer Hill, and Swap battle at the Battle Frontier, where
rental battles are the place's own game. Norman is never placed for a player who grew up
in his household, since he is their father, and Wattson stays out of
Mauville City while his New Mauville request stands. The
[specification](../specs/notable-haunts.md#hoenn-haunts) lists them.

The islands have eight: six in Sevii, from the Ember Spa to Tanoby Ruins,
and two in Alola, Melemele's beach and Akala Forest. Sevii counts as Kanto,
so its haunts draw Kanto's trainers and travellers; Alola is nobody's
home, so travellers turn up there on holiday, at the S.S. Anne's secret
stop. Both open as one group of eight. No island haunt stands where an
island story plays: Lorelei's Icefall Cave, Moltres's Mt. Ember, Berry
Forest, Lost Cave, Five Isle Meadow, where Rockets guard the Warehouse, or
Four and Six Island, where Blue's scene plays. Sevii's Courier is at
Trainer Tower, where Johto and Hoenn travellers come to train about half
the time, so a parcel can go home to their region; the Ember Spa holds
Egg sitting. The
[specification](../specs/notable-haunts.md#sevii-and-alola-haunts) lists
them.

With the Johto and Hoenn drafts, every Gym Leader and non-aloof Elite Four
member would have haunts in their region, and travellers are placed in any
region, Alola only to them. Agatha and Karen, aloof and staying home, fit no
elite haunt there and are never placed.

## Tuning

The placement weights, the elite gate (player TR 80), the momentum window,
and the reward pools and their gates are placeholders to tune in
playtesting, with the balance report's explorer once it is built.

## Later

- Situations beyond one trainer and one quest: "The coach", two trainers in
  one haunt, "Show me", services, and challenge battles.
- Item swaps, and gifts from a trainer's roster.
- "Show me a hatchling", a cheap Egg sitting variant: the player shows any
  POKéMON of the trainer's type that they hatched.
- Eggs as reward-pool entries, such as a Close friend's egg of their
  buddy's line, like a Dratini egg from Lance.
- Trade value overrides for outliers such as Shuckle, only if playtest shows
  the plain value check being abused.
- A favourite species per trainer for Wanted, overriding the derived one for
  canon moments such as Brock's Rhyhorn trade.
- Haunts behind access conditions, such as a key item or a story beat.
- More ways to raise friendship: gifts and tag battles.
- Gossip at haunts: a friend telling the player where another trainer is.
- More ways to find a Courier recipient: phone calls to the sender, gossip,
  a Gym guide saying they're out somewhere, and routines the player can
  learn; with real travel, the sender can say where the recipient is
  heading.
- Trainers who walk to their haunts along routines instead of being
  placed, with at most two or three in one place; a
  world simulation that already walks trainers on the map and between maps.
- A two-on-one Handicap, with two of the player's POKéMON against the lone
  ace at once; Last stand, the reverse, with one of the player's POKéMON
  against the trainer's full team; and gossip about handicap wins.
- Explorer support: placements per world progress and the fit of each
  trainer.
