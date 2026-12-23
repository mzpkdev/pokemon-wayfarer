# TV world news

Implemented: Yes

Specification: [TV world news](../specs/tv-world-news.md)

All numbers are tunable.

## Intent

The [television](../prds/televisions.md) already tells you about today's swarm and a
coming sale. TV world news adds one more story about the region: something true that is
going on right now and is worth a trip. Someone you can meet, a place where something
stirs, a ship you can catch, or the news that you yourself made. A TV becomes a reason
to go somewhere, not only a list of prices.

## Design

### One story per broadcast

After the swarm and any news event, every broadcast adds **one world story**, before any
programme, whenever there's something true to tell. It picks one of four kinds:

| Story | What it says | Example |
| --- | --- | --- |
| **Trainer sightings** | A Gym Leader, Elite Four member, Champion or other well-known trainer is at one of their favourite spots in the region today. | "Trainer sightings! MISTY has been spotted at CERULEAN CAPE today." |
| **Legendary stirrings** | A rumour of a strange cry at a place where a legendary Pokémon waits for you now. It names the place, never the Pokémon. | "Hikers report a strange cry echoing from the POWER PLANT…" |
| **Harbor report** | One of the region's ships: where it calls and where it sails next. | "Harbor report: the S.S. TIDAL calls at LILYCOVE CITY tonight, bound for SEVEN ISLAND." |
| **Rising trainer** | Your own badge or League win, for two days after it, on every TV in every region. | "Big news from JOHTO! A young trainer named {PLAYER} has won the ZEPHYR BADGE!" |

- **Your own news comes first, everywhere.** For two days after you win a badge or a
  League, every TV in every region leads with it: your fame travels.
- **Otherwise the day decides.** Each region draws which kind of story airs today and
  which subject, from those that have something true to say. The story usually stays
  the same all day. It changes only when what's true changes: the legendary is driven
  off, the day's ship has sailed, or a better story turns up.
- **Always true, and local apart from you.** A story only names a trainer who is there
  now, a place you could go and a legendary you could face there, or a ship that really
  sails. Those stories are always about the TV's own region. Your own deeds are the one
  exception.

### What each story checks

- **Trainer sightings:** the trainer is placed at their spot today and isn't walking with
  you, and you can get there: any field move the way needs is one you can use now, and
  nothing in the story still bars the way (the guard at Cerulean Cave, for example).
- **Legendary stirrings:** the legendary isn't caught or settled, isn't resting after you
  drove it off today, everything it waits for is done (Trainer Rating, story, puzzle),
  and you can get there, as for a trainer sighting. Its name stays a secret: the rumour
  only points at the place.
- **When in doubt, leave it out.** Where it's unclear what a place's way in needs, the
  check asks for more, so a doubtful story doesn't air rather than send you somewhere you
  can't reach.
- **Harbor report:** the ship really calls at that port at that time, and the sailing is
  still to come today. It counts the S.S. Anne waiting for her first departure, the S.S.
  Aqua waiting for a Johto start's maiden voyage, and a closed berth.
- **Rising trainer:** only badges and League wins. Trainer Rating stays hidden, as it is
  everywhere else. The story names the region rather than the Gym town, since one badge
  can be won in two places.

## Boundaries

- One world story per broadcast at most, after the swarm and news event and before any
  programme. The swarm, news events and programmes don't change.
- No story about another region except the player's own deeds, and no story on a map in
  none of the regions.
- No species names in legendary stirrings, and no numbers for Trainer Rating.
- No notable passengers in the harbor report: nothing records who is aboard before you
  board.
- Old saves don't report deeds done before the update. The deed record adds 12 bytes to
  the save.

## Presentation

Each story is two pages in the news anchor's voice. "In other news…" comes before it, once:
after the swarm when no news event aired, or before the event when one did. Its first
words name the segment ("Trainer sightings!", "Harbor report!"), so a regular viewer
learns them.

## Playtesting

- Does one story per broadcast make TVs worth checking, or does it make the broadcast
  feel long?
- Do trainer sightings lead players to haunts they hadn't found?
- Does a legendary rumour feel like a mystery worth following, or like a spoiler?
- Is the rising trainer story fun to see after a Gym, or does it get in the way?

## References

- [Televisions](televisions.md), [Notable haunts](notable-haunts.md),
  [Legendaries never faint](legendaries-never-faint.md),
  [S.S. ferries](ss-ferries.md), [Player Trainer Rating](player-trainer-rating.md)
