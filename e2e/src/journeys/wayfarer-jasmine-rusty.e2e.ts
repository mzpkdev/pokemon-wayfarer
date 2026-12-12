// Jasmine's RUSTY trade at the Olivine Gym, opened as her thanks for AMPHY once her badge is won and the medicine
// has reached the Lighthouse. Talks to the Gym's Jasmine object from in front of her: the offer and a NO, a
// cancelled pick, and the talk after the trade.
import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"
import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

const lines = {
  thanks: "…AMPHY is well again, thanks to you.",
  ask: "Would you trade any of your POKéMON for my RUSTY?",
  decline: "…Oh… That’s okay. I understand…",
  followUp: "…How is RUSTY doing? I hope you’re taking good care…",
}

// Jasmine stands at (8, 4); the player talks to her from the tile below.
const arrangeGym = (game: GameSession, traded: boolean) =>
  game.arrange({
    checkpoint: "new-bark-after-intro",
    player: { position: { map: "olivine-gym", x: 8, y: 5 }, facing: "up" },
    story: {
      flags: {
        badge6: true,
        defeatedOlivineGym: true,
        hideOlivineGymJasmine: false,
        olivineGymTradeDone: traded,
      },
      // Her badge leaves the Olivine state at 8, past the medicine's 5.
      vars: { olivineCityState: 8 },
    },
    determinism: { textSpeed: "instant" },
  })

type Talk = { boxes: string[]; screens: string[] }

// Talks to Jasmine and drives the talk to its end: answers the YES / NO prompt as asked, backs out of the pick
// screen with B, and takes each box that waits for a button with A. Returns each distinct box (line breaks as
// spaces) and the screens that opened.
const talk = async (game: GameSession, name: string, answer: "yes" | "no"): Promise<Talk> => {
  const boxes: string[] = []
  const screens: string[] = []
  let buttonSequence = -1
  let still = 0
  await game.player.interact()
  await game.wait.frames(10)
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    const mode = state.ui.mode
    if (mode !== "overworld" && mode !== "dialogue" && screens.at(-1) !== mode) {
      screens.push(mode)
      await game.wait.frames(30)
      await capture(game, `${name}-screen-${mode}`)
    }
    const text = state.dialogue.fullText?.replace(/\s+/g, " ")
    if (text && boxes.at(-1) !== text) {
      boxes.push(text)
      still = 0
      await game.wait.frames(8)
      await capture(game, `${name}-${boxes.length}`)
    }
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.controlsLocked)
      return { boxes, screens }
    if (state.choice.kind === "yes-no") {
      await game.controls.press(answer === "yes" ? "a" : "b")
      await game.wait.frames(20)
    } else if (mode === "storage") {
      // The pick: back out without choosing.
      await game.wait.frames(30)
      await game.controls.press("b")
      await game.wait.frames(30)
    } else if (state.dialogue.awaitingButton && state.dialogue.sequence !== buttonSequence) {
      buttonSequence = state.dialogue.sequence
      await game.controls.press("a")
      await game.wait.frames(12)
    } else if (mode === "dialogue" && state.dialogueOpen && ++still >= 10) {
      // A page break inside one message waits in the text printer, which awaitingButton doesn't report.
      still = 0
      await game.controls.press("a")
      await game.wait.frames(12)
    } else await game.wait.frames(12)
  }
  throw new Error(`${name} did not release the field: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Jasmine's RUSTY trade", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("offers RUSTY as thanks for AMPHY, and a NO or a cancelled pick ends with her farewell and keeps it open", async () => {
    await arrangeGym(game, false)

    const no = await talk(game, "rusty-no", "no")
    expect(no.boxes.join(" ")).toContain(lines.thanks)
    expect(no.boxes.join(" ")).toContain(lines.ask)
    const declined = no.boxes.findIndex((box) => box.includes(lines.decline))
    expect(declined).toBeGreaterThanOrEqual(0)
    // Her farewell follows the decline, as in her other post-badge talks.
    expect(no.boxes.length).toBeGreaterThan(declined + 1)
    const farewell = no.boxes.at(-1)!
    expect(farewell).not.toContain(lines.decline)

    const cancelled = await talk(game, "rusty-cancel", "yes")
    expect(cancelled.boxes.join(" ")).toContain(lines.thanks)
    expect(cancelled.screens).toContain("storage")
    expect(cancelled.boxes.join(" ")).toContain(lines.decline)
    expect(cancelled.boxes.at(-1)).toBe(farewell)
    expect(await game.story.flag("olivineGymTradeDone")).toBe(false)

    // Still open: the next talk offers again.
    const again = await talk(game, "rusty-again", "no")
    expect(again.boxes.join(" ")).toContain(lines.thanks)
  })

  it("never offers RUSTY again after the trade, and asks after it", async () => {
    await arrangeGym(game, true)

    const after = await talk(game, "rusty-after", "no")
    const text = after.boxes.join(" ")
    expect(text).not.toContain(lines.thanks)
    expect(text).not.toContain(lines.ask)
    expect(text).toContain(lines.followUp)
    expect(after.screens).not.toContain("storage")
  })
})
