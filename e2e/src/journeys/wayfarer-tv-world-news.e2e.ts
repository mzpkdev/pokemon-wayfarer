import { afterAll, beforeAll, describe, expect, it } from "webanvil/test";

import { GameSession } from "../harness/game-session";

// TV world news (.product/specs/tv-world-news.md): after the news, a TV adds one story about its own
// region, and the player's own new badge leads every TV in every region for two days.
const seed = 0x51ab1e5;
const firstDay = 22_000;
const greeting = "It's time for POKéMON NEWS!";
const stories =
  /Trainer sightings!|Hikers report a strange cry|Harbor report!|Big news from/g;
const newBark = { map: "players-house-1f", x: 5, y: 2 } as const;
const pallet = { map: "reds-house-1f", x: 4, y: 2 } as const;

// Watches the TV the player faces to the end and returns its messages in order.
const watch = async (game: GameSession): Promise<string> => {
  const said: string[] = [];
  let sequence = (await game.state.read()).dialogue.sequence;
  await game.player.interact();
  for (let attempt = 0; attempt < 400; attempt++) {
    const state = await game.state.read();
    if (state.dialogue.sequence > sequence) {
      sequence = state.dialogue.sequence;
      said.push(state.dialogue.fullText);
    }
    if (said.length > 0 && state.ready && !state.scriptActive)
      return said.join("\n").replace(/\s+/g, " ").replaceAll("’", "'");
    // Only while the script runs: a spare press after the last message would switch the TV on again.
    if (state.scriptActive) await game.controls.press("a");
    await game.wait.frames(20);
  }
  throw new Error(`the TV never finished: ${JSON.stringify(said)}`);
};

const watchAt = async (
  game: GameSession,
  tv: typeof newBark | typeof pallet,
  day: number,
): Promise<string> => {
  await game.dailySlots.pin({ day, seed });
  await game.player.warp(tv.map, tv.x, tv.y, "up");
  await game.wait.forReady();
  return watch(game);
};

describe.sequential("Wayfarer TV world news", () => {
  let game: GameSession;

  beforeAll(async () => {
    game = await GameSession.launch();
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: {
        facing: "up",
        position: { map: newBark.map, x: newBark.x, y: newBark.y },
      },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    });
  });
  afterAll(async () => {
    await game?.close();
  });

  it("adds one story about Johto after the news on a new save, the same on every viewing", async () => {
    for (let day = firstDay; day < firstDay + 5; day++) {
      const said = await watchAt(game, newBark, day);
      const found = said.match(stories) ?? [];
      expect(said).toContain(greeting);
      // A Johto start's ships always call at Olivine, so there is always something true to tell.
      expect(found).toHaveLength(1);
      const story = found[0] ?? "";
      expect(said.indexOf(story)).toBeGreaterThan(
        said.indexOf("In other news"),
      );
      if (story === "Harbor report!") expect(said).toContain("OLIVINE CITY");
      expect(said).not.toMatch(
        /calls at (VERMILION|SLATEPORT|LILYCOVE|ONE ISLAND|SEVEN ISLAND|MELEMELE)/,
      );
      expect(await watch(game)).toBe(said);
    }
  });

  it("leads every region's TV with the player's new badge for two days, then goes back to the region's news", async () => {
    // The first map load after arranging took the snapshot; a badge won now is news.
    await game.story.setFlag("badge1", true);
    const kanto = await watchAt(game, pallet, firstDay);
    expect(kanto).toContain("Big news from JOHTO!");
    expect(kanto).toContain("has won the ZEPHYR BADGE!");
    const johto = await watchAt(game, newBark, firstDay + 1);
    expect(johto).toContain("has won the ZEPHYR BADGE!");
    const later = await watchAt(game, pallet, firstDay + 2);
    expect(later).not.toContain("Big news from");
  });
});
