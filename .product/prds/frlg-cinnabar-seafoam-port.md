# FRLG Cinnabar, Seafoam Islands, and coastal routes port

Implemented: Yes

## Intent

Restore FireRed and LeafGreen Route 19, Route 20, Route 21 North and South,
Cinnabar Island, and Seafoam Islands as one playable stretch of Wayfarer's
Kanto coast. Cinnabar is a town with its
Mansion, Blaine's Gym, Pokémon Lab, Pokémon Center, and Mart. Seafoam is the
five-floor cave with its boulder and current puzzle and Articuno encounter.
Access to this coast does not depend on an unrelated regional story being completed.

The four route maps retain their FRLG Trainers, other NPCs, signs, hidden
items, and ordinary wild encounters. Route 19 connects Fuchsia to Route 20;
Route 20 connects Cinnabar, both Seafoam entrances, and Route 19; both Route
21 sections connect Pallet to Cinnabar. The HNS Kingler blockade and its
Blaine-dependent Route 19 dialogue do not control this coast.

## Design

### Cinnabar Island

Cinnabar is the full FRLG town exterior with its connected interiors. The island stays intact. The Mansion has its four floors, statue switches, diaries, Trainers, items, wild Pokémon,
and B1F Secret Key. The Secret Key opens the town Gym. The Gym has its six quiz doors,
Gym Trainers, Blaine battle, Volcano Badge, and TM38 reward. Blaine appears and
awards the badge only at Cinnabar; the Seafoam and Fighting Dojo relocation
scenes do not run in Wayfarer. Blaine has no cameo, as no Gym Leader has one in
Wayfarer ([notable haunts](../roadmap/specs/notable-haunts.md#cameos-and-the-dojo)),
and nothing else opens his Saffron Dojo seat, so his Dojo rematch can't be
reached.

The four Lab rooms keep their trades, Metronome tutor, and fossil revival.
Helix Fossil, Dome Fossil, and Old Amber each produce their existing species
through a deposit, leave-and-return, and collection flow. The Center heals and is the Fly/whiteout destination, with its second-floor service space, and the
Mart has its shop. Every service has a working interaction or a clear unavailable
response; there is no reachable dead interaction.

Dialogue and encounters suit the intact FRLG town: there is no eruption dialogue, no volcanic encounters, and no New Bark shortcut. An eruption is outside this design.

### Seafoam Islands

Seafoam is FRLG's 1F through B4F, with no HNS ice cave, relocated Gym, or Secret Cave. Both Route 20 entrances, the floor
connections, Strength boulders, currents, and stopped-current layouts are intact. Articuno
is the cave's single local legendary encounter on B4F. The player can explore
the cave before becoming eligible to battle or capture Articuno; an ineligible
visit cannot consume the encounter. Its readiness rule belongs to the Kanto
legendary design.

FRLG Seafoam has no Secret Cave and no Groudon. Groudon's
capture belongs to Hoenn's Terra Cave and its separate story rules.

### Routes 19, 20, and 21

The routes are the complete FRLG route content, with the FRLG layouts and their
regular trainers, non-Trainer NPCs, signs, hidden items, Surf and fishing
encounters, and Route 21 land encounters. The two FRLG Route 21 maps form one
continuous Pallet-to-Cinnabar crossing. Trainer battles use Wayfarer's scaling
and defeat-state rules, and route encounter sources follow its combined
FireRed/LeafGreen day/night ecology policy.

Both Seafoam doorways on Route 20 reset unfinished
boulder paths when the player returns to the route. The open-world
native-Surf crossing works without requiring Blaine's badge, a story victory, or an
HM item. There is no HNS Route 19 Kingler blockade,
Seafoam Gym directions, or duplicate HNS route Trainers and encounters.
The HNS Route 19 Cave is not a Wayfarer Kyogre site; Hoenn's Marine
Cave remains the later Kyogre capture destination under its own story rules.

### Blue and independent stories

Blue is not at Cinnabar and does not meet the player there. Giovanni owns the FRLG Viridian Gym and the Earth Badge, and Blue is absent from Viridian; see the [Viridian finale](../specs/frlg-kanto-viridian-finale.md). Blue's Dojo unlock follows committed Indigo victory. The [notable trainers](notable-trainers.md) design gives Blue and Blaine their own growing TR and roster for every battle with them. No dialogue claims a Cinnabar meeting or an eruption. The port's source parties are provenance references, not mandatory opening teams.

Blaine's victory does not summon Bill or start a voyage. Bill's Meteorite
delivery and all Sevii travel and stories retain their independently owned
introduction and access rules. Visiting Cinnabar, taking the ferry, and
completing the local Gym can occur in any order allowed by their own local
requirements.

## Boundaries

- This is a Wayfarer selection of existing FRLG maps and gameplay. Standalone
  HNS and FRLG retain their own maps and behavior.
- Pallet and Fuchsia are the external coast interfaces. Keep Wayfarer's
  open-world access and ordinary encounters. Choose connection and shoreline
  changes by Porymap inspection and traversal rather than assuming matching
  dimensions prove a usable crossing.
- The feature does not add an eruption state, another Blaine Gym, a Kanto
  Groudon or Kyogre encounter, a Bill-triggered Sevii unlock, or a new
  campaign order.
- Existing Hoenn Groudon story and capture rules, global badge accounting,
  Trainer Rating (TR), and regional League admission remain owned by their
  designs.

## Interactions

Mansion and Gym progress is local: the player may reach the island and use its
Center, Mart, and Lab before obtaining the Secret Key. Seafoam exploration is
also independent of the Mansion and Blaine. The selected Route 20 and Route 21
connections allow travel in both directions with Wayfarer's approved
native Surf rules, without a story victory or HM item requirement.

The coast gives one Blaine badge award, one Articuno encounter, and
claimable one-time items and fossil rewards after travel, save/reload, a full
Bag or party, and an interrupted battle where applicable. Trainer parties use
Wayfarer's scaling rules; stock FRLG levels alone do not define Wayfarer
difficulty.

## Playtesting

- Reach Cinnabar from Pallet through both Route 21 maps and from Fuchsia
  through Routes 19 and 20. Enter Seafoam from both Route 20 sides, cross
  back, and Surf onto and off each shore without collision or camera breaks.
- Challenge every selected route Trainer, speak to the other route NPCs, claim
  route hidden items, and sample every authored wild method on each route map.
- Complete the Mansion switch and Secret Key loop, all six Gym quizzes, the
  Blaine battle and deferred TM handoff, then return after saving.
- Use every Lab service, heal and whiteout at the Center, Fly back to town, and
  shop at the Mart before and after defeating Blaine.
- Traverse both Seafoam entrances and all five floors; stop each current,
  reach Articuno, and verify an early visit does not consume it.
- Visit Viridian before and after Cinnabar and after beating Blaine. Giovanni holds the Gym in each case and no dialogue mentions a Cinnabar meeting.

## References

- [Cinnabar implementation specification](../specs/frlg-cinnabar-town-port.md)
- [HNS Cinnabar and Seafoam map retirement](../specs/frlg-cinnabar-seafoam-hns-retirement.md)
- [Seafoam implementation specification](../specs/frlg-seafoam-islands-port.md)
- [Coastal route implementation specification](../specs/frlg-kanto-coastal-routes-port.md)
- [Coastal and state integration specification](../specs/frlg-cinnabar-seafoam-integration.md)
- [FRLG Kanto independent story beats](frlg-kanto-independent-story-beats.md)
- [Sevii independent story beats](sevii-independent-story-beats.md)
