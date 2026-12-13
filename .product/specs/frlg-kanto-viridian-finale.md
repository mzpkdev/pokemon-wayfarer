# Viridian Gym and Giovanni finale

PRD: [FRLG Kanto story on HNS maps](../prds/frlg-kanto-story-on-hns-maps.md)

Supporting requirements: [independent story beats](../prds/frlg-kanto-independent-story-beats.md) and [shared Indigo circuit](wayfarer-interregional-league-circuit.md).

Implemented: Yes

## Gym and access

The HNS Viridian City exterior and Gym doorway are used with the
complete FRLG `ViridianCity_Gym_Frlg` 20×24 layout and arrow maze, its eight
regular trainers, guide, Giovanni, and both doorway directions for Wayfarer.
Reuse the existing layout binary; event, warp, script, Trainer, asset, and map
selection must not edit `map.bin`. Audit selected-map inclusion and rendered
collision before choosing arrival positions. The Gym can be entered and explored
before Giovanni is available, and remains traversable after he departs. Trainers
use ordinary Wayfarer scaling and one-time defeat state; importing FRLG script
names does not make their raw Trainer IDs safe to reuse.

Giovanni's challenge becomes available once the Celadon Rocket Hideout is
resolved **and** Silph Co. is liberated, in either order. The Hideout's Giovanni
battle and Silph Scope reward, and Silph's Giovanni battle and liberation, are
the two local prerequisites. Pokémon Tower/Fuji, the Snorlax, any specific
badge count, Trainer Rating (TR), an Indigo clear, and unrelated regional
progress are not prerequisites. Entering early gives truthful local guidance
without granting a victory or closing the Gym: until both prerequisites are met
Giovanni is not in the Gym (he is at the Hideout and Silph Co.; the Gym Guide
says the Leader is waiting on matters in Celadon and Silph Co.), and the Gym stays
explorable. The Gym stages him when it loads, from the same conditions the story-away
table uses: Hideout Giovanni defeated, Silph Scope received, Silph liberated, and
not yet departed. Once they hold he stands at his post and runs the finale. A loss leaves Giovanni available
to retry and does not award a badge, TM, or finale state.

The current finale uses the FRLG final Gym source order: Rhyhorn 45, Dugtrio 42,
Nidoqueen 44, Nidoking 45, Rhyhorn 50, retaining both Rhyhorn. These are source
levels under the current bespoke five-slot player-TR projection in
[party construction](../../game/src/battle_main.c), independent of the disabled
shared six-slot Gym feature. The v0
[notable trainers](notable-trainers.md) design builds Giovanni's
badge battle from his own TR, grown from world progress, and six-slot roster.
This five-member source remains provenance, not a required early party or
immutable prefix for every team size.
Under that model his Hideout and Silph battles also use his TR. Preserve
battle identity and truthful local dialogue in either model.

## Victory, reward, and departure

Giovanni awards the single Kanto Earth Badge through existing Wayfarer badge
accounting: one first-award badge and TR contribution, with no duplicate from
reload, repeated interaction, or another Gym owner. He also offers the TM that
teaches **Earthquake**, selected by move semantics rather than assuming FRLG's
TM26 number matches Wayfarer's item numbering. Prior ownership does not count as
this reward's delivery; give one copy on the first successful handoff. A full
Bag leaves that TM claimable at Giovanni. His farewell looks to Johto and
reads the Radio Tower's resolution
([Team Rocket across regions](team-rocket-across-regions.md)). He departs only after delivery
succeeds, and his departure from the Gym is permanent: he never leads it again, and
his Gym copy never returns. From then on he is a [notable trainer](notable-trainers.md)
walker with no home: a drifter between the Celadon Game Corner and the Burned
Tower who holds no Gym, never goes home, and never stops in Viridian City
([departure](notable-world-simulation.md#departure)). The phone and the
at-home checks name where he really is, never the Viridian Gym, and his contact
entry names no home. He still turns up at haunts outside Viridian City and in
league lineups (see [notable story continuity](notable-story-continuity.md)).
The badge is not granted a second time during a deferred TM claim.

Giovanni's defeat does not run the source script's broad `FLAG_HIDE_MISC_KANTO_ROCKETS` cleanup, mark optional Rocket incidents complete, erase unfinished rewards, or make the Tower or Silph story state regress. The Gym, guide, arrows, and entrance stay usable after departure. No Giovanni rematch or repeat Earth Badge/TM path follows, and no other Leader awards a badge here: [Blue's succession](#blue-succeeds-giovanni) awards none. FRLG Gym Trainer post-victory handling is mapped to stable Wayfarer state and creates no repeatable ordinary battles.

## Blue succeeds Giovanni

Blue takes the Viridian Gym once Giovanni has departed **and** the player has
a committed first Indigo win, in either order. Until both hold, Blue is
absent from Viridian's exterior and Gym scripts, objects, guide text, and
dependent dialogue. Once both hold he keeps the Gym for good:

- His own object stands on the dais beside Giovanni's post, at (3, 2), so the
  hidden find on Giovanni's tile stays in reach. It is shown as a Gym
  Leader's own Gym object is: while he is dwelling at home in the Gym
  ([notable world simulation](notable-world-simulation.md#who-is-simulated)).
  His home place becomes the Gym; his home base stays Pallet Town
  ([home base](notable-spots.md#home-base)). He is never Home-locked, since
  he holds no badge.
- He offers his daily [rematch](gym-leader-rematches.md#seats) there, and
  awards no badge, TM, or reward.
- The Gym Guide names him as the Gym's Leader. The statue still reads
  "LEADER: GIOVANNI".

No Cinnabar-to-Viridian Gym invitation exists. His Indigo Champion role
stays, and there is no Trick Room TM reward.

## Blue at the Saffron Dojo

Retired. Wayfarer gave Blue a repeatable Saffron Fighting Dojo battle, with
an authored party and Battle Point rewards, from the first committed Indigo
win. [Notable haunts](notable-haunts.md#cameos-and-the-dojo)
retire the Dojo rematch room and every seat in it, Blue's included. Blue
still appears as Indigo Champion, and at haunts. His battle came back as
Viridian's rematch ([Blue succeeds Giovanni](#blue-succeeds-giovanni)).

## Acceptance

- Enter and leave the full arrow maze before either investigation, after each
  alone, after both in either order, and after Giovanni leaves. Check all Gym
  warps both ways, guide, eight Trainers, collision, save/reload, and
  loss/retry.
- Confirm the exact five-species source team and Wayfarer Gym scaling. Win once; verify one Earth Badge/TR contribution, one Earthquake TM, a full-Bag retry, prior TM ownership, and permanent departure only after delivery. No repeated battle or reward follows.
- Finish Indigo before Giovanni and Giovanni before Indigo. Shared Indigo admission still requires at least eight global badges, with no Viridian badge prerequisite.
- Verify no Blue object or invitation in Viridian or Cinnabar until Giovanni has departed and the first Indigo win is committed; after both, Blue stands beside Giovanni's post and offers his rematch, the guide names him, and Blue still appears as Indigo Champion. Leave Tower/Fuji, Snorlax, optional Rocket scenes, and unrelated League/region state untouched by the Gym finale.
- Selected maps, warps, and Trainer and item dependencies generate cleanly, and the release ROM builds; the rendered FRLG maze and HNS city doorway match.

Giovanni's and Blue's battles follow the [notable trainers](notable-trainers.md) design; Blue gains no badge.

## Source anchors

- [FRLG Gym map](../../game/data/maps/ViridianCity_Gym_Frlg/map.json), [scripts](../../game/data/maps/ViridianCity_Gym_Frlg/scripts.inc), and [Giovanni party](../../game/src/data/trainers_frlg.party)
- [HNS city](../../game/data/maps/ViridianCity_hns/map.json), [current Gym](../../game/data/maps/ViridianCity_Gym_hns/scripts.inc)
