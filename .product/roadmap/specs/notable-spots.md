# Notable spots (roadmap)

PRD: [Notable spots](../prds/notable-spots.md)
Implemented: No

Live doc: [Notable spots](../../specs/notable-spots.md). [Haunts](../../specs/notable-haunts.md) are built, but spots don't play their follow-ups or make room for them yet.

## Follow-ups at spots

A follow-up from an earlier haunt quest plays at a spot in place of the activity
line, in the same order as at haunts, at most one per talk:

1. [Courier delivery](../../specs/notable-haunts.md#delivery), while the trainer is the
   active parcel's recipient;
2. the [Egg sitting follow-up](../../specs/notable-haunts.md#the-follow-up), while the
   trainer has an outstanding egg; and
3. the [Courier trail](../../specs/notable-haunts.md#refreshing-the-trail), while the
   trainer is the active parcel's sender.

A follow-up's own reward is the only reward at a spot. A **meeting** at a spot
is one stay: from the trainer's arrival there until they leave. The Egg sitting
follow-up and the Courier trail play once per stay, as they play once per
placement at a haunt. Their bits belong in the trainer's travel record and
clear when the trainer arrives somewhere new.

### Courier recipients at spots

A [Courier recipient](../../specs/notable-haunts.md#the-recipient)
can be a trainer out at a spot, not only one at a haunt. `{PLACE}` then
says the spot map's own location name: the name of its region-map section,
such as "CERULEAN CITY" or "ROUTE 2". Spots have no authored name of their
own, unlike a haunt's Name; a named spot's Spot column is a review label.

The source is each map's `region_map_section`
([CeruleanCity_hns/map.json](../../../game/data/maps/CeruleanCity_hns/map.json),
line 6: `MAPSEC_CERULEAN_CITY`), which mapjson writes into the map header
([mapjson.cpp](../../../game/tools/mapjson/mapjson.cpp), line 1185) as
`regionMapSectionId`. `GetMapName`
([region_map.c](../../../game/src/region_map.c), line 2652) turns a section
into its name, such as "CERULEAN CITY"
([region_map_sections.json](../../../game/src/data/region_map/region_map_sections.json),
lines 728-729). The debug warp menu reads another map's name the same way,
through `Overworld_GetMapHeaderByGroupAndId`
([debug.c](../../../game/src/debug.c), line 1543). One catch: `GetMapName`
looks names up in `GetActiveRegionMapEntries` (line 306), which picks the
Hoenn, Sevii, or Kanto and Johto table from the *player's* current map.
Naming a recipient on a map from another region needs the table for that
map's region, not the player's.

## Haunts and spots

A haunt's standing tile is never also a spot; the extraction drops any spot
that lands on one, and a map's haunt authors check the named-spot list in turn.
The per-map capacity counts trainers at haunts as well as at spots, and a haunt
keeps its own capacity. An interior that hosts both a haunt and a named spot,
such as the Fighting Dojo, holds one: while a trainer is at the haunt, the
named spot is full. Spots add `fish` and `visit` to the haunts' activity list,
and train and relax also take haunts with those tags.

## Later

- More detected kinds, such as libraries, if the named-spot list grows past what
  is comfortable to author.
- Per-trainer activity lines, if the shared ones get stale.
- Play style or momentum tweaking template timing, so that a rising trainer
  moves faster (shorter pauses and browse intervals).
