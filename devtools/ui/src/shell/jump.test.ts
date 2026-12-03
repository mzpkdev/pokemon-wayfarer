import { describe, expect, it } from "vitest"

import { searchEntries, scoreEntry, type JumpEntry } from "./jump.js"

const entry = (label: string, detail = ""): JumpEntry => ({
  room: "field",
  label,
  detail,
  href: `#${label}`,
})

describe("scoreEntry", () => {
  it("requires every word to match", () => {
    expect(scoreEntry(entry("Route 101", "Hoenn"), "route hoenn")).not.toBeNull()
    expect(scoreEntry(entry("Route 101", "Hoenn"), "route kanto")).toBeNull()
  })

  it("ignores case and accents", () => {
    expect(scoreEntry(entry("Pokémon Center"), "POKEMON")).not.toBeNull()
  })
})

describe("searchEntries", () => {
  const entries = [
    entry("Leagues", "prds/leagues.md"),
    entry("League scaling", "prds/league-scaling.md"),
    entry("Notable trainers", "mentions league"),
    entry("Brock", "Kanto"),
  ]

  it("ranks label prefixes above label and detail matches", () => {
    expect(searchEntries(entries, "league").map((result) => result.label)).toEqual([
      "Leagues",
      "League scaling",
      "Notable trainers",
    ])
  })

  it("returns everything in order for an empty query, up to the limit", () => {
    expect(searchEntries(entries, "  ", 2).map((result) => result.label)).toEqual([
      "Leagues",
      "League scaling",
    ])
  })
})
