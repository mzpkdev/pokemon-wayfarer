# Experience and level caps

Implemented: No

Decided direction, not built. The current rules are in
[Trainer Rating party progression](../../prds/trainer-rating-party-progression.md).

## Intent

Wayfarer is a cozy forever save, and Pokémon's level-up content is built for a
journey that ends around Lv 50–60. With the current curve the level cap reaches
50 at eight badges, so the first region uses up 97% of level-based evolutions
and 87% of level-up moves, and the rest of the journey has little left to
level toward ([Journey milestones](journey-milestones.md)).

A slower level cap curve spreads that content across regions, so each new
region brings evolutions and moves to look forward to, whichever order it is
played in. Experience that pays most for fighting strong opponents keeps
training worthwhile without letting a party drift past the cap on easy routes.

## Design

### Level cap curve

The level cap reaches **Lv 35 at eight badges** (TR 80) and **Lv 50 at sixteen
badges** (TR 120). The other anchors are open. Everything else about the cap
stays: it follows TR, league wins don't move it, and it is soft
([party progression](../../prds/trainer-rating-party-progression.md#design)).
Players can always train past it at half experience, and Exp. Candy and Rare
Candy still ignore it.

| Badges | TR | Level cap now | New level cap |
| ---: | ---: | ---: | ---: |
| 0 | 0 | 15 | open |
| 4 | 40 | 28 | open |
| 8 | 80 | 50 | **35** |
| 16 | 120 | 75 | **50** |
| 24 | 160 | 100 | open |

### Scaled experience

Experience is weighted by the level gap, as in Black/White and from Sun/Moon
on: beating a Pokémon above your Pokémon's level pays more, and beating one
below it pays much less. Training the Pokémon way still works, and it pays
best against Outlands, Gyms, and notable trainers. Easy routes give a party
at the cap little. The soft cap's half experience applies on top.

### Base experience

Every experience award from battling or catching is multiplied by **0.75**,
before the other experience rules. The opt-in Exp. Multiplier challenge option
stacks on top of it, so its ×1.0 setting means 0.75 of the original award. Exp.
Candy and Rare Candy are unchanged.

### Exp. Share

Exp. Share stays a key item the player switches on and off, and switching it
on is a trade-off, not free experience. Every player starts with it, switched
off, and it is the only Exp. Share: the held EXP. SHARE S is not in Wayfarer,
and the NPCs who gave it give the key item to a player without one
([Item givers](../../specs/item-givers.md#exp-share)). It never adds experience: it splits
the same award across the party. With it on, the Pokémon that fought share
**half** of each award, and the benched party members share the **other half**
evenly. With it off, the Pokémon that fought share the whole award, as today.

So the player chooses between levelling the Pokémon they battle with and
spreading growth across the team. Each Pokémon's share is then scaled by its
own level, so a low-level benched Pokémon catches up faster, and the soft
cap's half experience still applies to each Pokémon at or above the cap.

### Feedback

No message announces reduced experience. Gains from weaker opponents, at the
cap, or through Exp. Share show as the usual experience message.

## Balance

Share of all level-based evolutions and level-up moves (Wayfarer's
Ultra Sun/Ultra Moon learnsets) that each stretch of the journey unlocks, with
Lv 100 at twenty-four badges:

| Curve | Badges 1–8 | Badges 9–16 | Badges 17–24 |
| --- | --- | --- | --- |
| Now (50 at 8, 75 at 16) | 97% evolutions, 87% moves | 3%, 11% | 0%, 2% |
| New (35 at 8, 50 at 16) | 68%, 62% | 29%, 25% | 3%, 13% |

- **Starters.** Most starters' final forms evolve at Lv 36, one level past the
  eight-badge cap: a player reaches them by training one level at half
  experience, or early in their second region.
- **The first region runs lower** than the original games, whose eighth Gyms
  sit around Lv 40–50. The world scales with the cap, so the difficulty is the
  same.
- **Pseudo-legendaries** (Lv 50–55) evolve around the start of the third
  region.

## Interactions

- **Experience sources.** Regular trainers come back from day to day, so
  experience never runs out; the Exp. Charm and Lucky Egg each add 1.5×, and
  catching gives experience. These decide how often a party sits at the cap
  and are tuned together with the base multiplier.
- **Fixed-level legendaries.** Legendary encounters have fixed levels and open
  at TR 120, where the new cap is Lv 50. A Lv 50 legendary, such as Zapdos or
  the first of Lugia and Ho-oh, is exactly at the cap and obeys. The second of
  Lugia and Ho-oh is Lv 70 and would disobey until the cap reaches 70, near
  the end of the journey. Their levels, their TR gate, or the obedience rule
  for them has to change with the curve.

- **Other level curves.** Road level, the Wilds and Outlands bonuses, the Gym
  member curve, and notable trainers' team level are tuned against the current
  cap and move with it, so the world keeps its place relative to the cap
  ([Player-TR scalers](../../specs/player-trainer-rating.md#player-tr-scalers-v0)).
- **Unchanged.** TR, the badges that raise it, league qualification, and Poké
  Mart tiers follow TR, not levels.
- **Evolution in the world.** Stronger forms appear only once they've reached
  their level, for everyone, so wild Pokémon and trainers in the first region
  field fewer final forms.

## Boundaries

- No hard cap, and nothing scales from the player's party levels.
- The opt-in challenge options (Level Cap, Exp. Multiplier) keep working.
- Standalone builds keep their own experience rules.

## Playtesting

- How often does a typical party sit at the cap, and does that feel like a
  brake or a penalty?
- Does each region bring evolutions and moves to look forward to?
- How long does training one level past the cap take, for example for a
  Charmeleon at 35?

## Open questions

- The anchors at 0, 4, and 24 badges, including whether the cap still reaches
  Lv 100 at twenty-four badges or stops lower and leaves the rest as a slow
  goal past the soft cap.
- The Exp. Share split (half and half is the starting point).
- How fixed-level legendaries fit the new curve.
- Whether Outlands sit a few levels above the cap to stay dangerous.
- Whether trainer battles keep the 1.5× experience bonus (dropped from
  Sun/Moon on) and catching keeps giving experience.

## References

- [Trainer Rating party progression](../../prds/trainer-rating-party-progression.md)
- [Player Trainer Rating](../../specs/player-trainer-rating.md)
- [Wild level scaling](../../specs/wild-level-scaling.md)
- [Journey milestones](journey-milestones.md)
