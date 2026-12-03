/**
 * The four tools ("rooms") of the devtools app. Each room owns one module, one
 * game-version colour, and the hash prefix its module routes under.
 */
export type RoomId = "field" | "workbench" | "library" | "lab"

export type Room = {
  id: RoomId
  /** Name shown in the navbar and the room band. */
  label: string
  /** The game version whose colour the room wears. */
  version: "Emerald" | "Sapphire" | "Ruby" | "Gold"
  /** CSS colour of the room, for gems and doors pointing at it. */
  color: string
  /** Hash that opens the room. Modules may route below it, e.g. `#docs/…`. */
  href: string
  /** Number key that jumps to the room. */
  shortcut: "1" | "2" | "3" | "4"
}

export const rooms: readonly Room[] = [
  {
    id: "field",
    label: "Field",
    version: "Emerald",
    color: "var(--color-emerald)",
    href: "#cartographer",
    shortcut: "1",
  },
  {
    id: "workbench",
    label: "Workbench",
    version: "Sapphire",
    color: "var(--color-sapphire)",
    href: "#metatiles",
    shortcut: "2",
  },
  {
    id: "library",
    label: "Library",
    version: "Ruby",
    color: "var(--color-ruby)",
    href: "#docs",
    shortcut: "3",
  },
  {
    id: "lab",
    label: "Lab",
    version: "Gold",
    color: "var(--color-gold)",
    href: "#trainer-balance",
    shortcut: "4",
  },
]

export const roomById = (id: RoomId): Room => rooms.find((room) => room.id === id)!

/**
 * Resolves the room for a location hash. The hash prefixes are the modules'
 * existing routes, so old links keep working: `#trainer-balance…` is Lab,
 * `#docs…` is Library, `#metatiles…` is Workbench, anything else is Field
 * (Cartographer keeps its state in the query string).
 */
export const roomFromHash = (hash: string): RoomId => {
  if (hash.startsWith("#trainer-balance")) return "lab"
  if (hash.startsWith("#docs")) return "library"
  if (hash.startsWith("#metatiles")) return "workbench"
  return "field"
}
