# Puzzle legendaries

Implemented: No

Wayfarer keeps four classic puzzles whose best prize is an item, an Unown, or
nothing at all. Eight legendary and mythical Pokémon have no source in the game.
This feature puts one behind the other.

## Intent

A hard puzzle in an ancient place should have something ancient at the end of
it. Today the player can solve the Ruins of Alph, clear all eight Trick House
rooms, or wake the Tanoby Ruins, and never meet anything bigger than an Unown.

Each puzzle keeps its present rewards and gains a legendary as its true ending.
The player finds it by finishing something they may already have started, so the
discovery feels earned and needs no new map or quest.

## Design

### The four puzzles

| Puzzle | Region | Hidden legendary | Why it fits |
| --- | --- | --- | --- |
| Ruins of Alph: Kabuto, Omanyte and Aerodactyl chambers | Johto | Xerneas, Zygarde, Yveltal | Each path runs through a fossil brought back to life; these three stand for life, order and destruction |
| Trick House | Hoenn | Hoopa | The trickster who steps through rings |
| Tanoby Key | Sevii Islands | Glastrier, Spectrier, Calyrex | A forgotten king and his two steeds, in the islands where Galar's Pokémon live. A Tanoby hiker already says a mystic Pokémon sleeps inside |
| Dotted Hole | Sevii Islands | Volcanion | A Pokémon of fire and water under the island, stirred when the Sapphire goes |

### Ruins of Alph

Each legendary belongs to one picture: Xerneas to Kabuto, Zygarde to Omanyte,
Yveltal to Aerodactyl. All three can be caught.

The path uses what the Ruins already have:

1. Solve the sliding puzzle. The floor opens and the player falls to the
   fossil below.
2. Revive that fossil.
3. Bring the Pokémon to the ancient sensor in the same chamber. The wall opens
   onto the item room.
4. Go on to the room of Unown words behind it. The legendary is there.

The legendary only appears once its own picture is whole. A player who opens the
wall with a Kabuto from elsewhere still gets the items, finds the words room
empty, and can come back after solving the puzzle.

The Ho-Oh chamber is unchanged. Its reward is already Ho-Oh's Sacred Ash.

### Trick House

After the eighth room, the Trick Master hands over the tent and leaves on his
journey. The house is empty except for his note.

Once he is gone, reading the note reveals a golden ring hanging in the air
behind the scroll. Stepping through leads to the Trick Master's back room, where
Hoopa is waiting in his place.

### Tanoby Ruins

Solving the Tanoby Key boulder puzzle causes a rumble far away. That rumble now
means something: Glastrier, Spectrier and Calyrex appear, each in a different
chamber of the Tanoby Ruins. They can be met in any order, and all three can be
caught.

Unown and the other wild Pokémon stay in the chambers as they are now, before
and after the puzzle.

### Dotted Hole

The four Braille floors lead to the Sapphire, as they do now. When the thief
takes the gem, the floor trembles and grows warm. The next time the player
enters the room, Volcanion is standing in it.

Volcanion waits for the theft because the Sapphire scene needs the room to
itself. It waits for nothing later: not the Warehouse, the Sapphire's recovery,
or Celio's repair.

### Meeting a legendary

Every encounter follows the rule Wayfarer's other legendaries use:

- The player can solve the puzzle and walk up to the legendary at any rating.
- Below TR 120 it watches the player warily, with a short line that says they
  need more experience. Nothing is lost.
- At TR 120 the battle starts.
- Only catching it ends the encounter for good.
- It [never faints](../../prds/legendaries-never-faint.md). Driven to its last HP, it runs
  away and is back the next in-game day.
- After running, teleporting or losing, it is there on the next visit.

## Boundaries

- No new maps, puzzles, quests or items. Existing puzzle rewards stay.
- Legendaries the original games place in Sinnoh are not used here. They wait
  for Sinnoh itself.
- The Safari Zones stay the home of Kalos's ordinary wild Pokémon. Its
  legendaries and mythicals were left to a later plan, and five of them live
  here.
- No puzzle requires another, or another region's story.
- Each puzzle can be built and released alone. The Ruins of Alph come first.
- Alternate forms are not part of the reward. Hoopa is Confined, Zygarde is in
  its 50% form, and Calyrex does not ride either steed.
- The other missing legendaries, including the rest of Generations V to VIII,
  need their own homes.
- Visible chases and new roaming legendaries are separate ideas.

## Balance

Xerneas, Yveltal and Zygarde are level 70, like Rayquaza, Groudon and Kyogre.
The other five are level 50, like the legendary birds.

The puzzles sit at different depths on purpose:

| Puzzle | What it asks for besides TR 120 |
| --- | --- |
| Tanoby Ruins | Surf, Strength, and one boulder puzzle |
| Ruins of Alph | A sliding puzzle and a revived fossil for each legendary, with some chambers likely to need Surf |
| Dotted Hole | Cut, four Braille floors, and Celio's request for the gems |
| Trick House | Six Hoenn badges, a Hoenn League win, and eight trick rooms |

## Presentation

Clues stay light and are true whenever the player hears them:

- A scientist at the Ruins of Alph lab suspects that whatever the chambers hide
  sleeps until their pictures are whole.
- The Tanoby hiker keeps his line about a mystic Pokémon, and his guess that
  other ruins hide more. That points to the Ruins of Alph without naming them.
- The Dotted Hole trembles when the Sapphire is taken.
- The Trick Master's note leads to the ring.

Each legendary is visible on the map before the battle and cries when it begins.

## Interactions

- **Pokédex:** the eight species become obtainable, so six of them start to
  count toward National completion. Hoopa and Volcanion are mythical and stay
  excused. None of the eight is on a home list, so both home lists can still be
  completed at home.
- **Saves already past a puzzle:** a finished puzzle counts. The legendary is
  there on the player's next visit.

## Playtesting

- Do players who solve a sliding puzzle understand that the revived fossil
  opens the next step?
- Does anyone find Hoopa without being told, or does the empty house need a
  stronger hint?
- After the Tanoby rumble, do players think to search the chambers?
- Do three level 70 battles in one place feel like a finale or a chore?

## References

- [Specification](../specs/puzzle-legendaries.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Wild encounters v2: legendaries](../../prds/wild-encounters-v2.md#legendaries)
- [Sevii independent story beats](../../prds/sevii-independent-story-beats.md)
- [Journey milestones](journey-milestones.md)
