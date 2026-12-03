import { DEFAULT_FIELD_BUILD, fieldMapHref } from "../../shell/links.js"
import { loadFieldCatalogJson } from "../../shell/fieldCatalog.js"

/** Which Field build can open each map, by map name. Maps Field doesn't draw are absent. */
export type FieldMapIndex = ReadonlyMap<string, string>

/**
 * Reads the build membership out of Field's map catalog. Only the `builds` list is read, so the
 * index stays independent of the rest of Field's schema.
 */
export const fieldMapIndexFromCatalog = (value: unknown): FieldMapIndex => {
  const index = new Map<string, string>()
  const builds =
    typeof value === "object" && value !== null && "builds" in value && Array.isArray(value.builds)
      ? (value.builds as unknown[])
      : []
  for (const build of builds) {
    if (typeof build !== "object" || build === null) continue
    const { id, maps } = build as { id?: unknown; maps?: unknown }
    if (typeof id !== "string" || !Array.isArray(maps)) continue
    for (const map of maps) {
      if (typeof map !== "string") continue
      if (!index.has(map) || id === DEFAULT_FIELD_BUILD) index.set(map, id)
    }
  }
  return index
}

/** Shares one catalog read with the rest of the app; `signal` only stops this caller waiting. */
export const loadFieldMapIndex = async (signal?: AbortSignal): Promise<FieldMapIndex> => {
  const catalog = await loadFieldCatalogJson()
  signal?.throwIfAborted()
  return fieldMapIndexFromCatalog(catalog)
}

/** A door into Field for `mapName`, or null when Field doesn't draw that map. */
export const fieldDoorHref = (index: FieldMapIndex, mapName: string): string | null => {
  const build = index.get(mapName)
  return build ? fieldMapHref(mapName, build) : null
}
