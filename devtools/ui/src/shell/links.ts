/**
 * Addresses that open an item in another room. Doors and the jump palette build
 * their hrefs here so each room's URL scheme lives in one place.
 */
import { docsHash } from "../modules/docs/catalog.js"

/** The build Field opens when a URL names none. */
export const DEFAULT_FIELD_BUILD = "wayfarer"

/**
 * Opens a map in Field. Field resolves `map` within the URL's build, so pass the
 * map's build when the default build doesn't contain it.
 */
export const fieldMapHref = (mapName: string, build?: string | null): string => {
  const parameters = new URLSearchParams()
  if (build && build !== DEFAULT_FIELD_BUILD) parameters.set("build", build)
  parameters.set("map", mapName)
  return `?${parameters.toString()}#cartographer`
}

/** Opens a document in Library, optionally at a heading. */
export const libraryDocHref = (path: string, section?: string | null): string => {
  return docsHash(path, section)
}

/** Opens a trainer in Lab. */
export const labTrainerHref = (trainerId: string): string => {
  return `#trainer-balance?trainer=${encodeURIComponent(trainerId)}`
}
