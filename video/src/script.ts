// The storyboard's words: what the narrator says in each scene, which the
// game's text box under the map prints as they say it. This file imports nothing, so
// `scripts/voice.mjs` can read it under Node to make the voice-over.
//
// The WAYFARER narrates: a traveler who has walked all six lands, glad
// to see an old face back. The script unfolds the way a player's hopes do:
// start anywhere, then the question every FRLG player had (where was the
// S.S. Anne going?), and its answer opens the whole world. Nobody from the games; a character the project owns. The text box
// prints their words as ordinary NPC dialogue, so the cut without a voice
// still reads as them talking.
//
// A scene is one picture's worth of words: each punchline has its own scene,
// so the picture can act it out (`cast` in `timeline.ts`) and cut on it.

export type Scene = {
  id: string
  /**
   * What the voice says and the text box prints. Empty for a scene with music
   * only. A line break (\n) turns the box's page there; the voice reads on.
   * A beat (|) holds a moment before the words after it, as before a
   * punchline: the voice pauses and the box waits to print on (|| holds longer).
   */
  narration: string
  /** The least the scene lasts, in seconds; it runs longer when the words need it. */
  seconds: number
  /** False keeps the text box away, as over the title card, which says it itself; the voice still speaks. */
  boxed?: boolean
  /**
   * Seconds of picture before the words start and after they end, in place of the usual
   * (`LEAD_SECONDS` and `TAIL_SECONDS` in `schedule.ts`): less, for a scene that should
   * get on with it.
   */
  lead?: number
  tail?: number
}

/** Names the text box prints in capitals, as the game does; the longer of two overlapping names first. */
export const BOX_CAPS = [
  "Pokémon Wayfarer",
  "Pokémon",
  "Pallet Town",
  "New Bark Town",
  "Littleroot",
  "Kanto",
  "Johto",
  "Hoenn",
  "Sinnoh",
  "Sevii Islands",
  "Kalos",
  "Safari Zones",
  "Safari Zone",
  "Galar",
  "Wooloo",
  "Surf",
  "Alola",
  "S.S. Anne",
  "Vermilion",
  "League",
  "Gym Leaders",
  "Elite Four",
  "Brock",
  "Lt. Surge",
  "Game Corner",
  "Wallace",
  "Route 119",
  "Day-Care",
  "Golem",
  "Gyms",
]

export const SCENES: Scene[] = [
  {
    id: "pallet",
    // The opening is one line, and quick: the film shouldn't start by waiting.
    narration: "Everyone started in Pallet Town.",
    seconds: 2.5,
    lead: 0.3,
    tail: 0.3,
  },
  // The other two starts are a quick look each: Pallet is where the film begins.
  {
    id: "newbark",
    narration: "This time? New Bark.",
    seconds: 1.6,
    lead: 0.2,
    tail: 0.2,
  },
  {
    id: "littleroot",
    narration: "Or Littleroot. Start anywhere.",
    seconds: 2,
    lead: 0.2,
    tail: 0.25,
  },
  {
    id: "anne",
    narration: "Ever wonder where the S.S. Anne went?",
    seconds: 3,
  },
  {
    id: "alola",
    narration: "Alola. This time, you came along.",
    seconds: 3.5,
  },
  {
    id: "wait",
    narration: "She sails when she sails. | Blink, and she's gone.",
    seconds: 3.5,
  },
  {
    id: "lands",
    narration: "Kanto was never the whole world. | Six of them, all told.",
    seconds: 6,
  },
  {
    id: "galar",
    narration: "The Sevii Islands swear they're Galar now. | Ask the Wooloo.",
    seconds: 5.5,
  },
  {
    id: "kalos",
    narration: "Never been to Kalos. Too far. | But now? Kalos came to the Safari Zone.",
    seconds: 6,
  },
  {
    id: "surf",
    narration:
      "Still on that beach? | Nobody hands out Surf anymore.\nI bet something down there knows it.",
    seconds: 10.5,
  },
  {
    id: "leaders",
    narration:
      "Gym Leaders? | Hardly ever at the Gym.\nBrock's helping at the Day-Care. | Always up for a trade.",
    seconds: 11,
  },
  {
    id: "surge",
    // Surge and Wallace are quick looks: Brock had the scene, these say he's not the only one.
    narration: "Lt. Surge? Game Corner.",
    seconds: 1.8,
    tail: 0.4,
  },
  {
    id: "wallace",
    narration: "Wallace? Still fishing.",
    seconds: 1.8,
    tail: 0.5,
  },
  {
    id: "fame",
    narration:
      "Word gets around. | Soon your heroes know your name.\n| Who's that? | Oh, it's the League.",
    seconds: 7,
  },
  {
    id: "golem",
    narration:
      "And who's in the Elite Four this year? | Brock. With a Golem.\n| Wonder where he got that.",
    seconds: 7,
  },
  {
    id: "open",
    narration: "Good to have you back, wayfarer. | See you out there.",
    seconds: 7,
  },
]
