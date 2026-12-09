import { startMenuActions, type StartMenuAction } from "../catalog"
import { type SessionRuntime } from "../runtime"
import { type ControlsApi } from "./controls"

export type StartMenuApi = {
  // Moves the open Start menu's cursor onto the action and presses A. Entries come and go
  // (POKéDEX, DEXNAV, POKéGEAR, Safari and Bug Contest rows), so journeys name the entry
  // instead of counting presses.
  select: (action: StartMenuAction) => Promise<void>
}

const maxEntries = 9

export const createStartMenuApi = (runtime: SessionRuntime, controls: ControlsApi): StartMenuApi => ({
  select: async (action) => {
    // Let the menu finish drawing and start taking input before reading its cursor.
    await runtime.advance(30)
    const [count, actions, cursor] = await Promise.all([
      runtime.readBytes(runtime.address("sNumStartMenuActions"), 1),
      runtime.readBytes(runtime.address("sCurrentStartMenuActions"), maxEntries),
      runtime.readBytes(runtime.address("sStartMenuCursorPos"), 1),
    ])
    const entries = Array.from(actions).slice(0, count[0]!)
    const target = entries.indexOf(startMenuActions[action])
    if (target === -1) throw new Error(`Start menu has no ${action} entry: ${JSON.stringify(entries)}`)
    for (let step = cursor[0]!; step < target; step++) await controls.press("down")
    for (let step = cursor[0]!; step > target; step--) await controls.press("up")
    await controls.press("a")
  },
})
