# Journey milestones

Implemented: No

To be designed. This PRD records a concern and what already bears on it; no
rule here is decided or built.

## Intent

A Pokémon game is a journey with milestones. You leave home, each route leads
somewhere new, badges mark how far you've come, and there are always places you
can't reach yet. That pull toward the next place is one of the things players
value most in the series.

An open world puts the most strain on this. Wayfarer opens every region from
the start and has no ending, so the sense of progress can't come from a fixed
order or a finish line. If every region feels the same when you arrive,
travelling stops feeling like progress. A sense of frontier has to come from
somewhere else.

## What already gives a frontier

- **Outlands** sit at the player's level cap and stay dangerous all game
  ([Wild level scaling](../../specs/wild-level-scaling.md)).
- **Ferries** carry the player between regions on real routes
  ([S.S. ferries](../../prds/ss-ferries.md)).
- **Legendaries** wait behind their stories and TR 120.
- **Field moves** come from the Pokémon the player catches: one that knows
  Surf opens the sea ([HM field use](../../prds/hm-field-use.md)).
- **Mt. Silver** opens through Oak after eight Kanto badges, and Sinjoh lies
  beyond it.

## Where it is weak

- **Gym Leaders the player has outgrown.** A leader's TR follows world
  progress whichever region they're in, so the order the regions are played
  in doesn't matter
  ([Notable trainers](../../specs/notable-trainers.md#growth-with-world-progress)).
  What matters is the leader's peak TR. With the placeholder catalog and the
  [new level cap curve](../../prds/experience-and-level-caps.md), every Gym
  Leader's team level is within about 6 of the cap up to eight badges. After
  that, the 14 leaders with a peak TR of 110 or less fall behind: 7–18 levels
  under the cap at sixteen badges and 29–41 under at twenty-four, in whichever
  region has not been finished yet, the home region included. The 10 leaders
  with a peak TR of 160 or more stay within about 7 of the cap. (Tate & Liza
  were a Star with peak TR 170, 23 above the cap at sixteen badges; they are
  now a Steady with peak TR 160.)
- **The mid-game slump.** Pokémon's level-up content is built for a journey
  that ends around Lv 50–60. In Wayfarer's own data (Ultra Sun/Ultra Moon
  learnsets), 97% of level-based evolutions and 87% of level-up moves come by
  Lv 50. The [new level cap curve](../../prds/experience-and-level-caps.md)
  reaches 50 at sixteen badges instead of eight, which spreads most of that
  content over the first two regions. With the old curve (50 at eight badges,
  100 at twenty-four), badges 9–24, two-thirds of the journey, fell in the
  range with 3% of evolutions and 13% of new moves: about 1.6 new moves per
  species across those 50 levels. Past sixteen badges the slump remains:
  starters and pseudo-legendaries fare better (Charizard learns four moves
  after Lv 50); many others learn one or none. A team that is fully evolved by
  then gains little but stats from levelling.

## Boundaries

- Every region stays open: frontier must not come back as hard gates on
  whole regions.
- Nothing scales from the player's party levels, and the level cap stays soft
  ([party progression](../../prds/trainer-rating-party-progression.md#design)).

## Open questions

- What makes each region feel like a new place to explore, whichever order it
  is played in?
- Where are the places a player can't reach yet at each stage, and what opens
  them?
- What does a Gym Leader the player has outgrown ask of their team, if not
  levels?
- Where do new moves, evolutions, and team changes come from after eight
  badges, when levelling no longer brings them?

## References

- [Player Trainer Rating](../../prds/player-trainer-rating.md)
- [Notable trainers](../../specs/notable-trainers.md)
- [Wild level scaling](../../specs/wild-level-scaling.md)
- [Experience and level caps](../../prds/experience-and-level-caps.md)
