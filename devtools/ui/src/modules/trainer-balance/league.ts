/** Text for the invitation simulator's tables. */
import { LOCATION_REGIONS } from "./engine.js"
import { catalog, type BalanceLab } from "./lab.svelte.js"

type Simulation = BalanceLab["simulation"]
export type SimulatedInvitation = Simulation["invitations"][number]
type Badges = Simulation["badges"]

export const CHOICE_TEXT = {
  win: "accept & win",
  lose: "accept & lose",
  decline: "decline",
} as const

export const locationRegions = (league: keyof typeof LOCATION_REGIONS): string =>
  LOCATION_REGIONS[league]?.join(" + ") ?? "neutral location"

const choiceReason = (invitation: SimulatedInvitation, badges: Badges): string => {
  const count = `Indigo ${badges.Indigo}, Hoenn ${badges.Hoenn}`
  switch (invitation.reason) {
    case "only eligible":
      return `only eligible (${count})`
    case "least recently called":
      return `least recently called (${invitation.eligible
        .map((league) => {
          const call = invitation.lastCall[league]
          return `${league} ${call === null ? "never" : `call ${call}`}`
        })
        .join(", ")})`
    case "tie: most badges":
      return `tie (never called) → most badges (${count})`
    case "tie: Indigo":
      return `tie (never called, ${count}) → Indigo`
  }
}

/** Why a league calls, and whether the Masters knows the player (Indigo and Hoenn both won). */
export const reasonText = (invitation: SimulatedInvitation, badges: Badges): string =>
  `${choiceReason(invitation, badges)}${
    invitation.league === "Sevii Masters"
      ? "; the caretaker calls: Indigo and Hoenn both won"
      : invitation.eligible.includes("Sevii Masters")
        ? ""
        : "; the Masters needs Indigo and Hoenn wins"
  }`

export const trainerName = (id: string): string =>
  catalog.find((trainer) => trainer.id === id)?.name ?? id

export const resultText = (invitation: SimulatedInvitation): string =>
  invitation.result === "win"
    ? invitation.firstWin
      ? "first win"
      : "repeat win"
    : invitation.result === "loss"
      ? "loss"
      : "declined"

export const championText = (champion: SimulatedInvitation["champion"] | null): string =>
  champion === null
    ? "—"
    : champion.kind === "player"
      ? "the player"
      : `${champion.entrant.trainer.name} (TR ${champion.entrant.tr})`
