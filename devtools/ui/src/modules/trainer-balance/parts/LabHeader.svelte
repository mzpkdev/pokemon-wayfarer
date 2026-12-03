<script lang="ts">
  import type { BalanceLab } from "../lab.svelte.js"

  let { lab }: { lab: BalanceLab } = $props()

  let importInput: HTMLInputElement
  const download = (): void => {
    const url = URL.createObjectURL(new Blob([lab.exportText()], { type: "application/json" }))
    const link = document.createElement("a")
    link.href = url
    link.download = `wayfarer-balance-tr${lab.playerTR}.json`
    link.click()
    setTimeout(() => URL.revokeObjectURL(url), 1000)
  }
  const importFile = async (event: Event): Promise<void> => {
    const input = event.currentTarget as HTMLInputElement
    const file = input.files?.[0]
    if (file) {
      try {
        lab.importText(await file.text())
      } catch {
        lab.error = "Could not read that file."
      }
    }
    input.value = ""
  }
</script>

<header class="lab-header">
  <div>
    <div class="eyebrow">
      Wayfarer / design tools <span class="prototype">Experimental · v0</span>
    </div>
    <h1>Trainer balance</h1>
    <p>
      Author each notable trainer’s growth (start TR, archetype, peak TR), six-slot roster and move
      pool, and see their TR, team, the Gym ladder and simulated league invitations with lineups
      ranked by league score at any world progress.
    </p>
  </div>
  <div class="actions">
    <button type="button" onclick={() => importInput.click()}>Import</button>
    <button type="button" class="primary" onclick={download}>Export experiment</button>
    <input
      class="visually-hidden"
      type="file"
      accept=".json,application/json"
      aria-label="Import experiment file"
      bind:this={importInput}
      onchange={importFile}
    />
  </div>
</header>
