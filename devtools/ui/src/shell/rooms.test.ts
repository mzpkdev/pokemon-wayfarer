import { describe, expect, it } from "vitest"

import { roomById, roomFromHash, rooms } from "./rooms.js"

describe("roomFromHash", () => {
  it("keeps the modules' existing hash routes", () => {
    expect(roomFromHash("")).toBe("field")
    expect(roomFromHash("#cartographer")).toBe("field")
    expect(roomFromHash("#metatiles")).toBe("workbench")
    expect(roomFromHash("#metatiles/general")).toBe("workbench")
    expect(roomFromHash("#docs")).toBe("library")
    expect(roomFromHash("#docs/prds/leagues.md?section=intent")).toBe("library")
    expect(roomFromHash("#trainer-balance")).toBe("lab")
    expect(roomFromHash("#trainer-balance/league")).toBe("lab")
  })

  it("opens every room from its own href", () => {
    for (const room of rooms) expect(roomFromHash(room.href)).toBe(room.id)
  })
})

describe("rooms", () => {
  it("gives each room a distinct shortcut and colour", () => {
    expect(new Set(rooms.map((room) => room.shortcut)).size).toBe(rooms.length)
    expect(new Set(rooms.map((room) => room.color)).size).toBe(rooms.length)
    expect(roomById("lab").version).toBe("Gold")
  })
})
