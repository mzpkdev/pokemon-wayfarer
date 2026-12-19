import {
  encodeStartWildBattleRequest,
  encodeWinBattleRequest,
  encodeLoseBattleRequest,
  maxMoves,
} from "../protocol"
import { type MailboxApi } from "../mailbox"
import { type SessionRuntime } from "../runtime"
import { type BattleSpeed } from "./arrange"
import { toWireMon, type MonFixture } from "./fixtures"

export type WildBattleFixture = Omit<MonFixture, "egg" | "level"> & {
  level: number
  egg?: never
}

export type BattleApi = {
  startWild: (wild: WildBattleFixture) => Promise<void>
  win: () => Promise<void>
  lose: () => Promise<void>
  // Read-only probes for battle speed checks.
  rngState: () => Promise<string>
  battlerHp: (battler: number) => Promise<number>
  battlerMaxHp: (battler: number) => Promise<number>
  musicClock: () => Promise<number>
  savedSpeed: () => Promise<BattleSpeed>
  // Sets the retired FAST BATTLES bit as an old save that stored Off would have it.
  setRetiredFastBattlesOff: (off: boolean) => Promise<void>
}

// gMPlayInfo_BGM.clock: struct MusicPlayerInfo { songHeader, status, 4 bytes, clock }.
const musicPlayerClockOffset = 12
const challengeSettingsSize = 32

export const createBattleApi = (runtime: SessionRuntime, mailbox: MailboxApi): BattleApi => ({
  startWild: async (wild) => {
    if (wild.level < 1 || wild.level > 100)
      throw new Error("Wild Pokémon level must be between 1 and 100")
    if ((wild.moves?.length ?? 0) > maxMoves)
      throw new Error(`Test ROM supports at most ${maxMoves} moves per wild Pokémon`)
    await mailbox.execute(
      (requestId) => encodeStartWildBattleRequest(runtime.abi, requestId, toWireMon(wild)),
      "start wild battle",
    )
  },
  lose: async () => {
    await mailbox.execute(
      (requestId) => encodeLoseBattleRequest(runtime.abi, requestId),
      "lose current battle",
    )
  },
  win: async () => {
    await mailbox.execute(
      (requestId) => encodeWinBattleRequest(runtime.abi, requestId),
      "win current battle",
    )
  },
  rngState: async () => {
    const bytes = await runtime.readBytes(runtime.address("gRngValue"), 16)
    return Array.from(bytes, (byte) => byte.toString(16).padStart(2, "0")).join("")
  },
  battlerHp: async (battler) => {
    const [offset, size] = await Promise.all([
      runtime.readUint16(runtime.address("gE2EBattleMonHpOffset")),
      runtime.readUint16(runtime.address("gE2EBattleMonSize")),
    ])
    const address = runtime.address("gBattleMons") + battler * size + offset
    const bytes = await runtime.readBytes(address, 2)
    return bytes[0]! | (bytes[1]! << 8)
  },
  battlerMaxHp: async (battler) => {
    const [offset, size] = await Promise.all([
      runtime.readUint16(runtime.address("gE2EBattleMonMaxHpOffset")),
      runtime.readUint16(runtime.address("gE2EBattleMonSize")),
    ])
    return runtime.readUint16(runtime.address("gBattleMons") + battler * size + offset)
  },
  musicClock: () => runtime.readUint32(runtime.address("gMPlayInfo_BGM") + musicPlayerClockOffset),
  savedSpeed: async () => {
    const saveBlock3 = await runtime.readUint32(runtime.address("gSaveBlock3Ptr"))
    const offset = await runtime.readUint16(runtime.address("gE2EChallengeSettingsOffset"))
    const [settings, mask] = await Promise.all([
      runtime.readBytes(saveBlock3 + offset, challengeSettingsSize),
      runtime.readBytes(runtime.address("gE2EBattleSpeedMask"), challengeSettingsSize),
    ])
    // The mask marks the option's two bits; shift them down to 0-2 (1x-3x).
    let value = 0
    let bit = 0
    for (let index = 0; index < challengeSettingsSize; index++)
      for (let shift = 0; shift < 8; shift++)
        if (mask[index]! & (1 << shift)) {
          if (settings[index]! & (1 << shift)) value |= 1 << bit
          bit++
        }
    if (bit !== 2 || value > 2) throw new Error(`Unexpected battle speed bits: ${value} of ${bit}`)
    return (value + 1) as BattleSpeed
  },
  setRetiredFastBattlesOff: async (off) => {
    const saveBlock3 = await runtime.readUint32(runtime.address("gSaveBlock3Ptr"))
    const address =
      saveBlock3 + (await runtime.readUint16(runtime.address("gE2EChallengeSettingsOffset")))
    const [settings, mask] = await Promise.all([
      runtime.readBytes(address, challengeSettingsSize),
      runtime.readBytes(runtime.address("gE2ERetiredFastBattlesMask"), challengeSettingsSize),
    ])
    const updated = settings.map((byte, index) =>
      off ? byte | mask[index]! : byte & ~mask[index]!,
    )
    await runtime.writeBytes(address, Uint8Array.from(updated))
  },
})
