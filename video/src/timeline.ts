// The storyboard's pictures: where the camera is in each scene, what time of
// day the world keeps, what is drawn over the map and what is laid over it.
// The words are in `script.ts`; each direction here is keyed by its scene.
import type { Bounds } from "~/world-map/data"
import { DAY_START } from "~/world-map/living"
import type { StartId } from "~/world-map/starts"

import type { Actor, Toss } from "./actors"
import type { Layers } from "./shot"

/** Where the camera looks: resolved against the map's data once it has loaded. */
export type Target =
  | { kind: "world"; room?: number }
  /** A point on the world grid at a zoom: what the studio's COPY gives. */
  | { kind: "point"; x: number; y: number; zoom: number }
  /** The named regions (`meta.regions`), all fitted in the view. */
  | { kind: "regions"; names: string[]; room?: number }
  /** A point in a map's own tiles (its center when none), at a zoom in CSS pixels per tile. */
  | { kind: "map"; name: string; x?: number; y?: number; zoom: number }
  /** The 24 Gyms and the three leagues. */
  | { kind: "circuit"; room?: number }
  /** A Gym Leader or Elite Four member (their slug in `notables.json`), wherever the scene's clock has them. */
  /** `dx` and `dy` move the camera off them, in tiles, to keep a seam of the map out of the frame. */
  | { kind: "notable"; slug: string; zoom: number; dx?: number; dy?: number }
  /** A ship (`aqua`, `anne` or `tidal`), wherever the scene's clock has her: at her pier or out on her lane. */
  /** `dx` and `dy` move the camera off her, in tiles, to keep her pier in the frame. */
  | { kind: "ship"; id: string; zoom: number; dx?: number; dy?: number }

/**
 * A moment of a scene: a fraction of the way through it (0 to 1), or a phrase
 * of its narration, when the voice starts it (or the box, without a voice).
 * A phrase holds the picture to the words however long the voice takes.
 * `{ on, plus }` is `plus` seconds after the moment `on` (before it, when negative).
 */
export type Moment = number | string | { on: Moment; plus: number }

/**
 * The camera at the moment `at` of the scene; the camera flies
 * between keyframes. `ease` shapes the flight into this keyframe: "both" (the
 * default) starts and ends gently, "in" only starts gently and arrives at
 * speed, "out" leaves at speed and settles, "none" keeps one pace, so a long
 * move can pass through a keyframe without stopping.
 */
export type Keyframe<M = Moment> = { at: M; to: Target; ease?: "both" | "in" | "out" | "none" }

/** A span of a scene, between two moments. */
export type Span<M = Moment> = { from: M; to: M }

/** A scene's pictures; `Direction<number>` once its moments are fractions of the scene. */
export type Direction<M = Moment> = {
  shots: Keyframe<M>[]
  /** A fade from black at the scene's start, and to black at its end, in seconds. */
  fade?: { in?: number; out?: number }
  /**
   * The game clock, in game minutes: held, run from one time to another across
   * the scene, or through `keys` of [moment, minute], running straight from each
   * to the next and held before the first and after the last.
   */
  clock: { at: number } | { from: number; to: number } | { keys: [M, number][] }
  /**
   * The ships and the train held at this game minute while the clock is elsewhere:
   * a scene that jumps in time at its cut keeps them where the last scene left them.
   */
  shipsAt?: number
  /** Layers to turn off or on, over the default of everything but the sightings. */
  layers?: Partial<Layers>
  /**
   * The wild Pokémon waves, popping out of the whole world from the scene's start, or from
   * the moment `from`. They pop one home after another (`HOMES` in the website's `wild.ts`);
   * `wave` times the loop so the named home's wave (its `id`) begins at its moment.
   */
  wild?: boolean | { from: M; wave?: { home: string; at: M } }
  /**
   * The player rides in on their bike along a start's route over each span,
   * the camera coming in with them; between rides they wait at the door, and
   * the game's warp (a fade to black and back) cuts to the next start. `look`
   * moves where the camera ends up off the door, in tiles. With `track` the
   * camera stays close on the rider instead, as the game's does, at a zoom (or
   * from one to another across the ride) and never looking outside `within`,
   * a box in the town's own tiles: what lies past it has seams to keep out of frame.
   */
  rides?: (Span<M> & {
    start: StartId
    look?: { dx: number; dy: number }
    track?: { zoom: number | [number, number]; within: Bounds }
    /** Tiles of the route already ridden when the ride begins: it picks up that far along. */
    skip?: number
  })[]
  /**
   * The badge pins, and how much of the league circuit is drawn (0 pins only,
   * 1 the whole circuit). With `earn`, the named badges are earned one after
   * another across that span, each lighting with a sparkle, and a league calls
   * once it has its eight, its leg of the trail lighting.
   */
  badges?: { circuit: number | [number, number]; earn?: Span<M> & { badges: number[] } }
  /** The daily trainers and items on every road, with the day stepping from 1 to `days` across the scene. */
  daily?: { days: number } | { day: number }
  /**
   * Gym Leaders and the Elite Four walking their routines: everyone, or the named
   * few picked out. `minHeight` is their least height close in (zoom 16); further
   * out it shrinks back to the map's own, so a wide shot isn't crowded with them.
   */
  notables?: { only?: string[]; except?: string[]; marker?: boolean; minHeight?: number }
  /** A card over the map: the logo and lines of text. */
  title?: Span<M> & { lines: string[]; logo?: boolean }
  /**
   * The scene's actors: the player, people and Pokémon walking the map and
   * the bubbles over their heads (`actors.ts`), and things thrown between them.
   */
  cast?: Actor<M>[]
  tosses?: Toss<M>[]
  /** The phone ringing over the picture for a span; the caller's name comes up at `named`. */
  phone?: Span<M> & { caller: string; named: M }
  /**
   * The league's five picked like a slot machine, as the website's tour shows it: from a
   * moment on the map dims and five seats shuffle through every trainer's face, each
   * stopping on its own (by their slug in the roster) at its moment, in battle order. Then
   * the `star` steps forward at `grow`, the rest falling away, and a partner's picture
   * slides in beside them.
   */
  lineup?: {
    from: M
    seats: { slug: string; at: M }[]
    star: string
    grow: M
    partner: { src: string; at: M }
  }
  /** White flashes at these moments, as the game flashes into a battle. */
  flashes?: M[]
}

const h = (hours: number, minutes = 0) => hours * 60 + minutes

/** Half a warp between rides, and the fade a scene cuts with, in seconds. */
const CUT = 0.35
/**
 * Every land you can walk, fitted, which fills the frame better than the whole grid and its sea.
 * Sinnoh's maps are on the grid but nobody can get there yet, so it isn't counted.
 */
const LANDS: Target = {
  kind: "regions",
  names: ["JOHTO", "KANTO", "HOENN", "SINJOH", "SEVII ISLANDS", "ALOLA"],
  room: 0.95,
}

/** Brock at the Day-Care, close: four pixels a pixel, 15 tiles either side of him. */
const BROCK: Target = { kind: "notable", slug: "brock", zoom: 64 }

/** The Sevii Islands, Galar's land, all of the chain in view. */
const SEVII: Target = { kind: "regions", names: ["SEVII ISLANDS"], room: 0.9 }

/**
 * Melemele's south beach, where the Anne lands in Alola as the game's ferry does: the sand,
 * its palm, and the water below it she comes in by and lies in (her berth is 26,36).
 */
const MELEMELE = "MelemeleIsle_hns"
const MELEMELE_BEACH: Target = { kind: "map", name: MELEMELE, x: 25, y: 35, zoom: 64 }
/** Where you stand on the beach once she has gone, over where she lay. */
const SHORE = { x: 26, y: 33 }
/** The palm that turns to look at you, at the beach's west end. */
const PALM = { x: 22, y: 32 }

/**
 * Where the wait scene leaves the clock, and the lands scene picks it up: the lifting shot is
 * one with the wait, so the Anne, standing off west, keeps on at the same slow pace.
 */
const ANNE_GONE = h(33, 35)
/** Where the lands scene leaves the clock, its 6 s at the wait's pace; the scenes after hold the ships there. */
const SHIPS_HELD = h(33, 42)

/** When the Anne casts off from Vermilion: a second before the cut. */
const ANNE_SAILS: Moment = { on: 1, plus: -1 }

/** Kanto's Safari Zone, the beach side: the gate's path, and the tall grass east of it. */
const SAFARI_BEACH = "FuchsiaCity_SafariZoneBeach_hns"
const SAFARI: Target = { kind: "map", name: SAFARI_BEACH, x: 27.5, y: 32, zoom: 64 }

/** The cast, as the box's Surf sentence ends; the tug on the line as it says what's down there; and setting off on what was caught. */
const FISH: Moment = { on: "I bet", plus: -0.6 }
const BITE: Moment = { on: "something", plus: 0.2 }
const RIDE: Moment = { on: BITE, plus: 2.1 }
/** Off the beach into the water, then away east under the cliffs, stopping short of the rock off their end. */
// Straight lines, as the game moves you a tile at a time: south off the beach, then a turn
// east, at one pace all the way (about a tile in 0.17 s).
const TURN: Moment = { on: RIDE, plus: 1.05 }
const RIDE_MARKS = [
  { at: RIDE, x: 26, y: 34 },
  { at: { on: RIDE, plus: 0.5 }, x: 26, y: 34 },
  { at: TURN, x: 26, y: 37 },
  { at: 1, x: 39, y: 37 },
]
const RIDE_FACE = [
  { at: RIDE, to: "south" as const },
  { at: TURN, to: "east" as const },
]

/** The League rings half a second before the box asks who it is, so he answers what you see. */
const RINGS = { on: "Who's that", plus: -0.5 }

/** When you notice the Anne leaving without you: as the box says she sails when she sails. */
const NOTICED = { on: "when she sails", plus: 0.2 }

/** Five Isle Meadow, close, where the Wooloo graze. */
const MEADOW: Target = { kind: "map", name: "FiveIsland_Meadow_Frlg", x: 12.5, y: 27, zoom: 64 }
/** The flock, a few of them: where each stands, the step it takes, and the way it faces first. */
const WOOLOO: [number, number, number, number, "south" | "west" | "east" | "north"][] = [
  [14, 22, -1, 0, "west"],
  [12, 26, 0, 0, "south"],
  [12, 28, -1, 0, "west"],
]
/** The one in the middle, which hops as the box names them. */
const WOOLOO_HOPS = 1

// Who "you" are changes with where the scene is, so nobody is in two lands at once: RED,
// who sailed from Vermilion, is the one left on the beach in Alola (and still there to
// fish his way off it); LEAF walks Kanto's Safari Zone; and KRIS trades with Brock in Johto.
export const DIRECTIONS: Record<string, Direction> = {
  // Cold open: RED rides in to his front door, the camera coming in with him.
  pallet: {
    shots: [{ at: 0, to: { kind: "map", name: "PalletTown_hns", x: 12, y: 10, zoom: 24 } }],
    clock: { at: h(9) },
    // Close on him all the way, four pixels a pixel. Past the town's own tiles the map has
    // seams: Route 1's forest to the north, and to the east the forest that fills the gap to
    // the coast. The forest to the west is clean.
    rides: [
      {
        start: "kanto",
        from: 0,
        to: 0.75,
        // Six of its fourteen tiles already ridden, so the short scene doesn't rush the rest.
        skip: 6,
        track: { zoom: 64, within: { left: -9, top: 0.5, right: 23, bottom: 19.5 } },
      },
    ],
    // Blue is one of the cast here, standing outside the lab: the map's own stands on its
    // door. He looks round as you reach yours.
    notables: { except: ["blue"] },
    cast: [
      {
        sprite: "blue",
        map: "PalletTown_hns",
        marks: [{ at: 0, x: 16, y: 14 }],
        face: [
          { at: 0, to: "south" },
          { at: 0.77, to: "west" },
        ],
      },
    ],
    fade: { in: 0.4, out: CUT },
  },
  // GOLD rides in to New Bark Town.
  newbark: {
    shots: [{ at: 0, to: { kind: "map", name: "NewBarkTown_hns", x: 14, y: 16, zoom: 24 } }],
    clock: { at: h(9) },
    // Close on him from Route 29's grass to his door, clear of the cliff north of town
    // and of the open sea past the pond to the east.
    rides: [
      {
        start: "johto",
        from: 0,
        to: 0.8,
        // Over half its 32 tiles already ridden, so the short scene doesn't rush the rest.
        skip: 17,
        track: { zoom: 64, within: { left: -40, top: 1, right: 33.5, bottom: 38 } },
      },
    ],
    fade: { in: CUT, out: CUT },
  },
  // BRENDAN rides in to Littleroot Town, close on him like the other two. The ride picks up
  // at the foot of Route 101, below its last ledge, and the camera never looks north of there:
  // a bike going down over ledges is not a thing the game lets you do.
  littleroot: {
    shots: [{ at: 0, to: { kind: "map", name: "LittlerootTown", x: 10, y: 10, zoom: 24 } }],
    clock: { at: h(9) },
    rides: [
      {
        start: "hoenn",
        from: 0,
        to: 0.8,
        skip: 22,
        track: { zoom: 64, within: { left: -14, top: -5.9, right: 34, bottom: 20 } },
      },
    ],
    fade: { in: CUT, out: CUT },
  },
  // The Anne at Vermilion's pier in the evening; she casts off at half past eight and
  // the camera rides out of the bay with her, close in as the game's own camera is.
  anne: {
    // She lies under the pier's shed through the words, the camera keeping the shed in the
    // frame above her, and casts off a second before the cut; the camera settles onto her
    // as she gets under way.
    shots: [
      { at: 0, to: { kind: "ship", id: "anne", zoom: 60, dy: -1.5 } },
      { at: ANNE_SAILS, to: { kind: "ship", id: "anne", zoom: 62, dy: -1.5 } },
      { at: 1, to: { kind: "ship", id: "anne", zoom: 63, dy: -0.5 } },
    ],
    // She casts off at half past eight, the clock running at the pace it has through the
    // words (about four game minutes a second), so she gets under way as slowly as she should.
    clock: {
      keys: [
        [0, h(20, 24)],
        [ANNE_SAILS, h(20, 30)],
        [1, h(20, 34)],
      ],
    },
    fade: { in: CUT, out: CUT },
  },
  // The answer, shown: morning at Melemele, and the Anne in at the beach she lands at.
  // You step off onto the sand, and the palm you walk past turns to look at you.
  alola: {
    shots: [
      { at: 0, to: MELEMELE_BEACH },
      { at: 1, to: MELEMELE_BEACH },
    ],
    // She came in at nine the morning after she left Vermilion, and lies at her berth bow
    // out, the way she'll leave.
    clock: { from: h(33, 1), to: h(33, 7) },
    cast: [
      {
        sprite: "exeggutor-alola",
        map: MELEMELE,
        marks: [{ at: 0, ...PALM }],
        face: [
          { at: 0, to: "south" },
          { at: { on: "came along", plus: 0.2 }, to: "east" },
        ],
      },
      {
        sprite: "red",
        map: MELEMELE,
        from: "This time",
        // Off her deck and up onto the sand, then west along the water's edge, at the game's
        // own walking pace (a tile in about a quarter of a second).
        marks: [
          { at: "This time", x: SHORE.x, y: SHORE.y + 1 },
          { at: { on: "This time", plus: 0.27 }, ...SHORE },
          { at: { on: "This time", plus: 0.8 }, x: PALM.x + 2, y: SHORE.y },
        ],
        face: [{ at: { on: "This time", plus: 0.8 }, to: "west" }],
        hops: [{ on: "came along", plus: 0.45 }],
        emotes: [{ at: { on: "came along", plus: 0.45 }, kind: "exclamation", seconds: 0.9 }],
      },
    ],
    fade: { in: CUT },
  },
  // Half an hour on she casts off again while you're still looking at the palm tree:
  // you turn, run for the water's edge, and she's gone.
  wait: {
    shots: [
      { at: 0, to: MELEMELE_BEACH },
      { at: 1, to: MELEMELE_BEACH },
    ],
    // She casts off at half past nine, just into the scene, and stands off west along the
    // beach.
    clock: { from: h(33, 29), to: ANNE_GONE },
    cast: [
      { sprite: "exeggutor-alola", map: MELEMELE, marks: [{ at: 0, ...PALM }], face: "east" },
      {
        sprite: "red",
        map: MELEMELE,
        to: { on: NOTICED, plus: 0.4 },
        marks: [{ at: 0, x: PALM.x + 2, y: SHORE.y }],
        face: [
          { at: 0, to: "west" },
          { at: NOTICED, to: "south" },
        ],
        emotes: [{ at: NOTICED, kind: "exclamation", seconds: 0.4 }],
      },
      {
        sprite: "red",
        map: MELEMELE,
        from: { on: NOTICED, plus: 0.4 },
        marks: [
          { at: { on: NOTICED, plus: 0.4 }, x: PALM.x + 2, y: SHORE.y },
          { at: { on: NOTICED, plus: 0.8 }, ...SHORE },
        ],
        face: [{ at: { on: NOTICED, plus: 0.9 }, to: "south" }],
      },
    ],
  },
  // Left behind on the beach, the camera lifts off you: Alola, then every land there is,
  // their Pokémon popping out, settled as the box counts them.
  lands: {
    shots: [
      { at: 0, to: MELEMELE_BEACH },
      { at: 0.04, to: MELEMELE_BEACH },
      { at: "Six of", to: LANDS, ease: "both" },
      { at: 1, to: LANDS },
    ],
    clock: { from: ANNE_GONE, to: SHIPS_HELD },
    cast: [
      { sprite: "exeggutor-alola", map: MELEMELE, marks: [{ at: 0, ...PALM }], face: "east" },
      { sprite: "red", map: MELEMELE, marks: [{ at: 0, ...SHORE }], face: "south" },
    ],
    wild: { from: "the whole world" },
  },
  // Over to the Sevii Islands while the box passes on what folk there say, their Galar
  // Pokémon popping, then straight down into Five Isle Meadow for the punchline: the flock.
  galar: {
    shots: [
      { at: 0, to: LANDS },
      { at: "swear", to: SEVII },
      { at: "Galar now", to: SEVII },
      { at: "Ask the", to: MEADOW, ease: "in" },
      { at: 1, to: MEADOW },
    ],
    clock: { at: SHIPS_HELD },
    wild: { from: 0, wave: { home: "sevii", at: "they're Galar" } },
    cast: WOOLOO.map(([x, y, dx, dy, face], i) => ({
      sprite: "wooloo" as const,
      map: "FiveIsland_Meadow_Frlg",
      marks: [
        { at: 0, x, y },
        // Each takes its step as the camera comes down, and is standing again before the
        // box names them: a turn made while one still walks would be lost.
        { at: { on: "Ask the", plus: -0.7 + i * 0.1 }, x, y },
        { at: { on: "Ask the", plus: -0.1 + i * 0.1 }, x: x + dx, y: y + dy },
      ],
      face: [
        { at: 0, to: face },
        { at: { on: "Wooloo", plus: 0.5 }, to: "south" as const },
      ],
      hops: i === WOOLOO_HOPS ? [{ on: "Wooloo", plus: 0.6 }] : undefined,
    })),
    fade: { out: CUT },
  },
  // Every land, and Kalos nowhere on it. Then down into the Safari Zone at Fuchsia, the one
  // everybody remembers: you come in at the gate and up the path, and it is Kalos standing
  // in the tall grass (Gogoat, Pyroar, Furfrou and Vivillon are all this zone's own).
  kalos: {
    shots: [
      { at: 0, to: LANDS },
      { at: "Too far", to: LANDS },
      { at: "But now", to: SAFARI, ease: "in" },
      { at: 1, to: SAFARI },
    ],
    clock: { at: SHIPS_HELD },
    cast: [
      { sprite: "gogoat", map: SAFARI_BEACH, marks: [{ at: 0, x: 32, y: 34 }], face: "west" },
      { sprite: "pyroar", map: SAFARI_BEACH, marks: [{ at: 0, x: 36, y: 31 }], face: "south" },
      {
        sprite: "furfrou",
        map: SAFARI_BEACH,
        marks: [
          { at: 0, x: 33, y: 31 },
          { at: "came to", x: 33, y: 31 },
          { at: { on: "came to", plus: 1 }, x: 31, y: 31 },
        ],
        face: "west",
      },
      {
        sprite: "vivillon",
        map: SAFARI_BEACH,
        marks: [
          // Fluttering by the path's bend, clear of where you stop.
          { at: 0, x: 27, y: 25 },
          { at: "But now", x: 27, y: 25 },
          { at: 1, x: 26, y: 27 },
        ],
      },
      {
        sprite: "leaf",
        map: SAFARI_BEACH,
        marks: [
          // Already a little way up the path, so the rest is a walk, not a run.
          { at: 0, x: 20, y: 33 },
          { at: "But now", x: 20, y: 33 },
          { at: { on: "Safari Zone", plus: -1.1 }, x: 20, y: 28 },
          { at: "Safari Zone", x: 24, y: 28 },
        ],
        face: [{ at: "Safari Zone", to: "east" }],
        hops: [{ on: "Safari Zone", plus: 0.1 }],
        emotes: [{ at: { on: "Safari Zone", plus: 0.1 }, kind: "exclamation", seconds: 1.4 }],
      },
    ],
    fade: { in: CUT, out: CUT },
  },
  // Back on Melemele's beach, where the Anne left you: you have been standing there all this
  // while. You turn to the water, cast, and what bites carries you off east under the cliffs,
  // the palm tree seeing you go. It is a Luvdisc: of what a rod brings up off Melemele by day, the one
  // that knows Surf the day it's caught and that the game draws you riding (it has surfing
  // sprites for some Pokémon, and a plain blob for the rest).
  surf: {
    shots: [
      { at: 0, to: MELEMELE_BEACH },
      { at: RIDE, to: MELEMELE_BEACH },
      { at: 1, to: { kind: "map", name: MELEMELE, x: 33, y: 35, zoom: 64 } },
    ],
    clock: { at: h(36) },
    cast: [
      {
        sprite: "exeggutor-alola",
        map: MELEMELE,
        marks: [{ at: 0, ...PALM }],
        face: "east",
        hops: [{ on: RIDE, plus: 1 }],
      },
      {
        sprite: "red",
        map: MELEMELE,
        to: FISH,
        marks: [{ at: 0, ...SHORE }],
        face: [
          { at: 0, to: "south" },
          { at: { on: "Still", plus: 0.7 }, to: "north" },
          { at: "Nobody", to: "south" },
        ],
        emotes: [{ at: { on: "Nobody", plus: 0.2 }, kind: "question", seconds: 1.4 }],
      },
      // The rod out over the water, the float down, a tug, and the reel in.
      {
        sprite: "red-fishing",
        map: MELEMELE,
        from: FISH,
        to: RIDE,
        marks: [{ at: 0, ...SHORE }],
        // Out over the sea to the south: the sheet's front-facing frames, 8 to 11.
        face: "south",
        poses: [
          { at: FISH, frame: 8 },
          { at: { on: FISH, plus: 0.12 }, frame: 9 },
          { at: { on: FISH, plus: 0.24 }, frame: 10 },
          { at: { on: FISH, plus: 0.36 }, frame: 11 },
          { at: BITE, frame: 10 },
          { at: { on: BITE, plus: 0.12 }, frame: 11 },
          { at: { on: BITE, plus: 0.24 }, frame: 10 },
          { at: { on: BITE, plus: 0.36 }, frame: 11 },
          { at: { on: BITE, plus: 0.6 }, frame: 10 },
          { at: { on: BITE, plus: 0.72 }, frame: 9 },
          { at: { on: BITE, plus: 0.84 }, frame: 8 },
        ],
        emotes: [{ at: BITE, kind: "exclamation", seconds: 0.6 }],
      },
      {
        sprite: "luvdisc",
        map: MELEMELE,
        from: { on: BITE, plus: 0.7 },
        to: { on: BITE, plus: 1.75 },
        marks: [{ at: 0, x: SHORE.x, y: SHORE.y + 2 }],
        face: "north",
        hops: [{ on: BITE, plus: 0.7 }],
      },
      { sprite: "luvdisc-surf", map: MELEMELE, from: RIDE, marks: RIDE_MARKS, face: RIDE_FACE },
      {
        sprite: "red-surfing",
        map: MELEMELE,
        from: RIDE,
        marks: RIDE_MARKS,
        face: RIDE_FACE,
        lift: 0.35,
      },
    ],
    tosses: [
      {
        sprite: "ball",
        map: MELEMELE,
        from: SHORE,
        to: { x: SHORE.x, y: SHORE.y + 2 },
        span: { from: { on: BITE, plus: 1.25 }, to: { on: BITE, plus: 1.75 } },
        height: 1,
      },
    ],
    fade: { in: CUT, out: CUT },
  },
  // Straight on from every land at night: every Gym Leader and Elite Four member's marker
  // lights up, then one dive onto Brock, landing as the box names him, on the morning
  // two days on that he's caring for the Pokémon at the Day-Care on Route 34, in Johto.
  leaders: {
    shots: [
      { at: 0, to: LANDS },
      { at: "Hardly ever", to: LANDS },
      // Landing close on him, so Goldenrod's cut-off edges, 16 tiles and more to his east,
      // stay out of frame.
      { at: "Brock's helping", to: BROCK },
      { at: 1, to: BROCK },
    ],
    // Two days on from the Anne, cut on as the markers light up, so nobody races to get there;
    // the ships stay where the last scene left them.
    clock: { from: h(82), to: h(82, 15) },
    shipsAt: SHIPS_HELD,
    // Brock is one of the cast here, so he can turn to you: the map's own Brock stays out.
    notables: { marker: true, minHeight: 64, except: ["brock"] },
    // You come down the road with a Graveler at your heels; he turns, the Graveler goes
    // over in its ball, and one comes back. What a trade does to a Graveler, players know.
    cast: [
      {
        sprite: "brock",
        marks: [{ at: 0, x: 530, y: 1186 }],
        face: [
          { at: 0, to: "south" },
          { at: "Always up", to: "west" },
        ],
        emotes: [{ at: { on: "Always up", plus: 2.3 }, kind: "heart", seconds: 1.5 }],
      },
      {
        sprite: "kris",
        from: "Brock's helping",
        marks: [
          { at: "Brock's helping", x: 523, y: 1177 },
          { at: { on: "Brock's helping", plus: 1.9 }, x: 523, y: 1186 },
          { at: { on: "Brock's helping", plus: 3 }, x: 528, y: 1186 },
        ],
      },
      {
        sprite: "graveler",
        from: { on: "Brock's helping", plus: 0.2 },
        to: { on: "Always up", plus: 0.5 },
        marks: [
          { at: { on: "Brock's helping", plus: 0.2 }, x: 523, y: 1177 },
          { at: { on: "Brock's helping", plus: 2.1 }, x: 523, y: 1186 },
          { at: { on: "Brock's helping", plus: 3 }, x: 527, y: 1186 },
        ],
      },
    ],
    tosses: [
      {
        sprite: "ball",
        from: { x: 527, y: 1186 },
        to: { x: 530, y: 1186 },
        span: { from: { on: "Always up", plus: 0.5 }, to: { on: "Always up", plus: 1.1 } },
      },
      {
        sprite: "ball",
        from: { x: 530, y: 1186 },
        to: { x: 528, y: 1186 },
        span: { from: { on: "Always up", plus: 1.5 }, to: { on: "Always up", plus: 2.1 } },
      },
    ],
    fade: { in: CUT, out: CUT },
  },
  // Two more lives, a quick look each. Lt. Surge in Celadon in the afternoon, coming down
  // the street, through the gap in the fence and in at the Game Corner's door.
  surge: {
    shots: [
      { at: 0, to: { kind: "point", x: 1281.5, y: 1003.5, zoom: 60 } },
      { at: 1, to: { kind: "point", x: 1281.5, y: 1003.5, zoom: 64 } },
    ],
    clock: { from: h(16), to: h(16, 10) },
    // The map's own Surge stands on the door; this one walks to it.
    layers: { walkers: false },
    cast: [
      {
        sprite: "surge",
        to: { on: "Corner", plus: 0.65 },
        // At the game's walking pace, a tile in about a quarter of a second: he's well down
        // the street when the scene cuts in, and in at the door as the box names it.
        marks: [
          { at: { on: "Corner", plus: -3.5 }, x: 1293, y: 1006 },
          { at: { on: "Corner", plus: -0.5 }, x: 1281, y: 1006 },
          { at: { on: "Corner", plus: 0.3 }, x: 1281, y: 1003 },
          { at: { on: "Corner", plus: 0.65 }, x: 1281, y: 1002 },
        ],
      },
    ],
    fade: { in: CUT, out: CUT },
  },
  // Wallace on Route 119 at noon, on the open bank east of the river with his rod out over
  // the water, where Feebas hides on a few tiles of it. He doesn't move: that's the joke.
  wallace: {
    shots: [
      { at: 0, to: { kind: "point", x: 378.5, y: 1627, zoom: 60 } },
      { at: 1, to: { kind: "point", x: 378.5, y: 1627, zoom: 64 } },
    ],
    clock: { from: h(12, 30), to: h(12, 40) },
    // The map's own Wallace stands in the long grass across the river.
    layers: { walkers: false },
    cast: [
      { sprite: "wallace", marks: [{ at: 0, x: 378, y: 1626 }], face: "west" },
      // The rod in his hands, reaching half a tile out over the water.
      { sprite: "rod", marks: [{ at: 0, x: 377.5, y: 1626 }] },
    ],
    fade: { in: CUT, out: CUT },
  },
  // Eight badges from three regions land one by one over Johto and Kanto while word of you
  // gets around; the eighth lands as the phone rings, and it's the Indigo League calling.
  fame: {
    shots: [
      { at: 0, to: { kind: "regions", names: ["JOHTO", "KANTO"], room: 0.92 } },
      { at: 1, to: { kind: "regions", names: ["JOHTO", "KANTO"], room: 0.92 } },
    ],
    clock: { at: h(11) },
    badges: {
      circuit: 0,
      // Clair's Rising Badge first: the one GSC players remember as the wall.
      earn: { from: 0.02, to: RINGS, badges: [7, 8, 2, 9, 1, 11, 3, 10] },
    },
    phone: { from: RINGS, to: 1, caller: "INDIGO LEAGUE", named: "the League" },
    fade: { in: CUT },
  },
  // The whole circuit, then who you'll face, picked like a slot machine as on the website:
  // four seats stop on Elite Four regulars and the last on Brock. He steps forward, the
  // Golem slides in beside him, and the box wonders where he got it.
  golem: {
    shots: [
      { at: 0, to: { kind: "regions", names: ["JOHTO", "KANTO"], room: 0.92 } },
      { at: "Elite Four", to: { kind: "circuit", room: 0.9 } },
      { at: 1, to: { kind: "circuit", room: 0.9 } },
    ],
    clock: { at: h(11) },
    badges: {
      circuit: [0, 1],
      earn: { from: -1, to: -0.5, badges: [7, 8, 2, 9, 1, 11, 3, 10] },
    },
    // The five in battle order, weakest first. The reels stop on the four you'd expect one
    // after another while the box asks, and the first seat, last, on the one you wouldn't.
    lineup: {
      from: "And who's in",
      seats: [
        { slug: "brock", at: "Brock" },
        { slug: "koga", at: { on: "And who's in", plus: 1.3 } },
        { slug: "lorelei", at: { on: "And who's in", plus: 1.7 } },
        { slug: "will", at: { on: "And who's in", plus: 2.1 } },
        { slug: "karen", at: { on: "And who's in", plus: 2.5 } },
      ],
      star: "brock",
      grow: "With a",
      partner: { src: "/actors/golem-front.png", at: "With a" },
    },
  },
  open: {
    shots: [
      { at: 0, to: { kind: "regions", names: ["KANTO"], room: 1 } },
      { at: 1, to: LANDS },
    ],
    clock: { at: h(17) },
    // The box says goodbye over the map; the card comes up once it has.
    title: {
      from: { on: "out there", plus: 0.9 },
      to: 1,
      lines: ["Free. Made in the open.", "20.01.2027"],
      logo: true,
    },
  },
}

/** The clock scenes without one keep: mid-morning, the map at its brightest. */
export const DEFAULT_MINUTES = DAY_START + 120
