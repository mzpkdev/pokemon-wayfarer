import { describe, expect, it } from "vitest"

import { fieldMapHref } from "../../shell/links.js"
import { parseCartographerUrlState } from "../cartographer/urls.js"
import { fieldDoorHref, fieldMapIndexFromCatalog } from "./fieldDoors.js"

const catalog = {
  builds: [
    { id: "emerald", mapCount: 2, maps: ["Route101", "PetalburgCity"] },
    { id: "wayfarer", mapCount: 1, maps: ["Route101"] },
    { id: "firered", mapCount: 1, maps: ["PalletTown"] },
  ],
}

describe("fieldMapIndexFromCatalog", () => {
  it("prefers the Wayfarer build and falls back to the first build that has the map", () => {
    const index = fieldMapIndexFromCatalog(catalog)
    expect(index.get("Route101")).toBe("wayfarer")
    expect(index.get("PetalburgCity")).toBe("emerald")
    expect(index.get("PalletTown")).toBe("firered")
    expect(index.has("PetalburgCity_WallysHouse")).toBe(false)
  })

  it("ignores malformed catalogs", () => {
    expect(fieldMapIndexFromCatalog(null).size).toBe(0)
    expect(fieldMapIndexFromCatalog({ builds: [{ id: 3, maps: ["A"] }, "x"] }).size).toBe(0)
  })
})

describe("fieldDoorHref", () => {
  const index = fieldMapIndexFromCatalog(catalog)

  it("opens the map in Field with the build that has it", () => {
    const state = parseCartographerUrlState(fieldDoorHref(index, "PalletTown")!)
    expect(state.build).toBe("firered")
    expect(state.selectedMap).toBe("PalletTown")
  })

  it("leaves the build to Field's default when the default has the map", () => {
    expect(fieldDoorHref(index, "Route101")).toBe(fieldMapHref("Route101"))
  })

  it("has no door for maps Field doesn't draw", () => {
    expect(fieldDoorHref(index, "PetalburgCity_WallysHouse")).toBeNull()
  })
})
