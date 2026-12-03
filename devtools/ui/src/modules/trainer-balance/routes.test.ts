import { describe, expect, it } from "vitest"

import { labTrainerHref } from "../../shell/links.js"
import { DEFAULT_SECTION, LAB_SECTIONS, labHash, parseLabHash } from "./routes.js"

describe("Lab routes", () => {
  it("opens the default section from the bare module hash", () => {
    expect(DEFAULT_SECTION).toBe("trainers")
    expect(labHash()).toBe("#trainer-balance")
    expect(parseLabHash("#trainer-balance")).toEqual({ section: "trainers", trainerId: null })
    expect(parseLabHash("#trainer-balance/")).toEqual({ section: "trainers", trainerId: null })
  })

  it("round-trips every section, with and without a trainer", () => {
    for (const { id } of LAB_SECTIONS) {
      expect(labHash(id)).toBe(`#trainer-balance/${id}`)
      expect(parseLabHash(labHash(id))).toEqual({ section: id, trainerId: null })
      expect(labHash(id, "tate-liza")).toBe(`#trainer-balance/${id}?trainer=tate-liza`)
      expect(parseLabHash(labHash(id, "tate-liza"))).toEqual({
        section: id,
        trainerId: "tate-liza",
      })
    }
  })

  it("names a trainer on the default section without a section segment", () => {
    expect(labHash(null, "brock")).toBe("#trainer-balance?trainer=brock")
    expect(parseLabHash("#trainer-balance?trainer=brock")).toEqual({
      section: "trainers",
      trainerId: "brock",
    })
  })

  it("reads the shell's trainer links", () => {
    expect(parseLabHash(labTrainerHref("lt-surge"))).toEqual({
      section: "trainers",
      trainerId: "lt-surge",
    })
  })

  it("encodes and decodes trainer ids", () => {
    const hash = labHash("league", "a b&c")
    expect(hash).toBe("#trainer-balance/league?trainer=a%20b%26c")
    expect(parseLabHash(hash).trainerId).toBe("a b&c")
  })

  it("falls back to the default section and no trainer for anything else", () => {
    expect(parseLabHash("#trainer-balance/nowhere?trainer=brock")).toEqual({
      section: "trainers",
      trainerId: "brock",
    })
    expect(parseLabHash("#trainer-balance/league?trainer=")).toEqual({
      section: "league",
      trainerId: null,
    })
    expect(parseLabHash("#trainer-balance/league?other=1")).toEqual({
      section: "league",
      trainerId: null,
    })
    expect(parseLabHash("#trainer-balancing/league")).toEqual({
      section: "trainers",
      trainerId: null,
    })
    expect(parseLabHash("#docs/specs/leagues.md")).toEqual({
      section: "trainers",
      trainerId: null,
    })
    expect(parseLabHash("")).toEqual({ section: "trainers", trainerId: null })
  })
})
