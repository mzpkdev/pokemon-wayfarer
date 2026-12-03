import type { RoomId } from "./rooms.js"

/** One place the jump palette can open. */
export type JumpEntry = {
  room: RoomId
  label: string
  /** Secondary text: a constant, a path, a region. Also searched. */
  detail: string
  href: string
}

const normalize = (value: string): string =>
  value
    .normalize("NFKD")
    .replace(/[̀-ͯ]/g, "")
    .toLocaleLowerCase("en")

/**
 * Score an entry for a query: every query word must appear in the label or the
 * detail. Label-prefix matches rank first, then label matches, then detail-only.
 * Returns null when the entry doesn't match.
 */
export const scoreEntry = (entry: JumpEntry, query: string): number | null => {
  const words = normalize(query).split(/\s+/).filter(Boolean)
  if (words.length === 0) return 0
  const label = normalize(entry.label)
  const detail = normalize(entry.detail)
  let score = 0
  for (const word of words) {
    if (label.startsWith(word)) score += 3
    else if (label.includes(word)) score += 2
    else if (detail.includes(word)) score += 1
    else return null
  }
  return score
}

/** The best matches for a query, best first, ties kept in source order. */
export const searchEntries = (
  entries: readonly JumpEntry[],
  query: string,
  limit = 40,
): JumpEntry[] => {
  const scored: Array<{ entry: JumpEntry; score: number; index: number }> = []
  entries.forEach((entry, index) => {
    const score = scoreEntry(entry, query)
    if (score !== null) scored.push({ entry, score, index })
  })
  return scored
    .toSorted((left, right) => right.score - left.score || left.index - right.index)
    .slice(0, limit)
    .map(({ entry }) => entry)
}
