/**
 * One shared read of Field's map catalog for the rooms around it (the jump
 * palette, Workbench's doors). The catalog is large (~12 MB), so it is fetched
 * and parsed at most once per page load and only on first use. Field itself
 * loads and validates its own copy.
 */
import { catalogUrl } from "../modules/cartographer/urls.js"

let pending: Promise<unknown> | null = null

/** The parsed, unvalidated catalog JSON. Callers read only the fields they need. */
export const loadFieldCatalogJson = (): Promise<unknown> => {
  pending ??= fetch(catalogUrl())
    .then((response) => {
      if (!response.ok) throw new Error(`Could not load Field's map catalog (${response.status}).`)
      return response.json() as Promise<unknown>
    })
    .catch((error: unknown) => {
      pending = null
      throw error
    })
  return pending
}

/** A map Field can open, as other rooms see it. */
export type FieldMapSummary = {
  name: string
  id: string
  mapSection: string | null
  region: string
  builds: string[]
}

const isRecord = (value: unknown): value is Record<string, unknown> =>
  typeof value === "object" && value !== null

/** Reads the map list out of the catalog JSON, skipping malformed entries. */
export const fieldMapSummaries = (catalog: unknown): FieldMapSummary[] => {
  if (!isRecord(catalog) || !Array.isArray(catalog.maps)) return []
  return catalog.maps.flatMap((map: unknown) => {
    if (!isRecord(map) || typeof map.name !== "string" || typeof map.id !== "string") return []
    return [
      {
        name: map.name,
        id: map.id,
        mapSection: typeof map.mapSection === "string" ? map.mapSection : null,
        region: typeof map.region === "string" ? map.region : "",
        builds: Array.isArray(map.builds)
          ? map.builds.filter((build): build is string => typeof build === "string")
          : [],
      },
    ]
  })
}
