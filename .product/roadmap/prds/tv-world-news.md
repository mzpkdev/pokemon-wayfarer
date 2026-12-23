# TV world news

Implemented: No

Specification: [TV world news](../specs/tv-world-news.md)

All numbers are tunable.

## Intent

The [television](../../prds/televisions.md) already tells you about today's swarm and a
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
| **Rising trainer** | Your own badge or League win, for two days after it, on every TV in every region. | "Big news from the PEWTER GYM! A young trainer named {PLAYER} has won the BOULDER BADGE!" |

- **Your own news comes first, everywhere.** For two days after you win a badge or a
  League, every TV in every region leads with it: your fame travels.
- **Otherwise the day decides.** Each region draws which kind of story airs today and
  which subject, from those that have something true to say. The story stays the same
  all day, so watching again gives the same report.
- **Always true, and local apart from you.** A story only names a trainer who is there
  now, a place you could go and a legendary you could face there, or a ship that really
  sails. Those stories are always about the TV's own region. Your own deeds are the one
  exception.

### What each story checks

- **Trainer sightings:** the trainer is placed at their spot today and isn't walking with
  you, and you can get there: the spot is in this region, and any field move it needs is
  one you can use now.
- **Legendary stirrings:** the legendary isn't caught or settled, isn't resting after you
  drove it off today, and everything it waits for is done (Trainer Rating, story, puzzle).
  Its name stays a secret: the rumour only points at the place.
- **Harbor report:** the ship really calls at that port at that time, counting the S.S.
  Anne before its captain's reward, a ship away on its maiden voyage, and a closed berth.
- **Rising trainer:** only badges and League wins. Trainer Rating stays hidden, as it is
  everywhere else.

## Boundaries

- One world story per broadcast at most, after the swarm and news event and before any
  programme. The swarm, news events and programmes don't change.
- No story about another region except the player's own deeds, and no story on a map in
  none of the regions.
- No species names in legendary stirrings, and no numbers for Trainer Rating.
- No notable passengers in the harbor report: nothing records who is aboard before you
  board.
- Old saves don't report deeds done before the update.

## Presentation

Each story is one or two pages in the news anchor's voice, after "In other news…" when a
news event aired, or straight after the swarm otherwise. Its first words name the
segment ("Trainer sightings!", "Harbor report:"), so a regular viewer learns them.

## Playtesting

- Does one story per broadcast make TVs worth checking, or does it make the broadcast
  feel long?
- Do trainer sightings lead players to haunts they hadn't found?
- Does a legendary rumour feel like a mystery worth following, or like a spoiler?
- Is the rising trainer story fun to see after a Gym, or does it get in the way?

## References

- [Televisions](../../prds/televisions.md), [Notable haunts](../../prds/notable-haunts.md),
  [Legendaries never faint](../../prds/legendaries-never-faint.md),
  [S.S. ferries](../../prds/ss-ferries.md), [Player Trainer Rating](../../prds/player-trainer-rating.md)
