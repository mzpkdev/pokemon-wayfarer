import { describe, expect, it } from "vitest"

import { fieldMapSummaries } from "./fieldCatalog.js"

describe("fieldMapSummaries", () => {
  it("keeps the fields other rooms need and skips malformed maps", () => {
    expect(
      fieldMapSummaries({
        maps: [
          {
            name: "Route101",
            id: "MAP_ROUTE101",
            mapSection: "MAPSEC_ROUTE_101",
            region: "hoenn",
            builds: ["emerald", "wayfarer", 3],
            layout: {},
          },
          { name: "Broken" },
          null,
        ],
      }),
    ).toEqual([
      {
        name: "Route101",
        id: "MAP_ROUTE101",
        mapSection: "MAPSEC_ROUTE_101",
        region: "hoenn",
        builds: ["emerald", "wayfarer"],
      },
    ])
  })

  it("returns nothing for a catalog without maps", () => {
    expect(fieldMapSummaries(null)).toEqual([])
    expect(fieldMapSummaries({})).toEqual([])
  })
})
