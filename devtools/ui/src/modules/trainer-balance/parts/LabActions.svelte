<script lang="ts">
  import Button from "../../../ui/Button.svelte"
  import type { BalanceLab } from "../lab.svelte.js"

  /** The room band's actions: import an experiment file or export the current one. */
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

<Button class="h-9 text-sm" onclick={() => importInput.click()}>Import</Button>
<!-- Phones show "Export" so the band keeps room for its tabs; the name stays whole. -->
<Button class="h-9 text-sm" variant="solid" aria-label="Export experiment" onclick={download}
  >Export<span class="max-sm:hidden"> experiment</span></Button
>
<input
  class="sr-only"
  type="file"
  accept=".json,application/json"
  aria-label="Import experiment file"
  bind:this={importInput}
  onchange={importFile}
/>
