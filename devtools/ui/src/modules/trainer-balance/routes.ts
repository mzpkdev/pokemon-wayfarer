/**
 * Lab routes: `#trainer-balance/<section>?trainer=<id>`. Both parts are optional, so bare
 * `#trainer-balance` opens the default section, and `#trainer-balance?trainer=brock` (the
 * shell's `labTrainerHref`) opens it on Brock. The trainer id is a `catalog.json` id; this module
 * does not check it against the catalog, the explorer does.
 */

/** The module's hash prefix. */
export const LAB_HASH = "#trainer-balance"

/** The Lab's sub-pages, in tab order. */
export const LAB_SECTIONS = [
  { id: "trainers", label: "Trainers" },
  { id: "checkpoints", label: "Checkpoints" },
  { id: "gym-ladder", label: "Gym ladder" },
  { id: "league", label: "League" },
] as const

export type LabSection = (typeof LAB_SECTIONS)[number]["id"]

/** The section bare `#trainer-balance` opens. */
export const DEFAULT_SECTION: LabSection = "trainers"

export type LabRoute = {
  section: LabSection
  /** The trainer named in the hash, or null when it names none. */
  trainerId: string | null
}

const isSection = (value: string): value is LabSection =>
  LAB_SECTIONS.some((section) => section.id === value)

const safeDecode = (value: string): string => {
  try {
    return decodeURIComponent(value)
  } catch {
    return value
  }
}

/**
 * Builds a Lab hash. Without a section it stays on the bare prefix (the default section);
 * without a trainer it has no query.
 */
export const labHash = (section?: LabSection | null, trainerId?: string | null): string => {
  const path = section ? `${LAB_HASH}/${section}` : LAB_HASH
  return trainerId ? `${path}?trainer=${encodeURIComponent(trainerId)}` : path
}

/**
 * Reads a Lab hash. A hash outside the module, a bare prefix or an unknown section opens the
 * default section; a missing or blank `trainer` reads as null.
 */
export const parseLabHash = (hash: string): LabRoute => {
  if (!hash.startsWith(LAB_HASH)) return { section: DEFAULT_SECTION, trainerId: null }
  const rest = hash.slice(LAB_HASH.length)
  if (rest && !rest.startsWith("/") && !rest.startsWith("?"))
    return { section: DEFAULT_SECTION, trainerId: null }
  const questionIndex = rest.indexOf("?")
  const path = (questionIndex === -1 ? rest : rest.slice(0, questionIndex)).replace(/^\/+/, "")
  const query = questionIndex === -1 ? "" : rest.slice(questionIndex + 1)
  const section = safeDecode(path.split("/")[0] ?? "")
  const trainerId = new URLSearchParams(query).get("trainer")?.trim() || null
  return { section: isSection(section) ? section : DEFAULT_SECTION, trainerId }
}
