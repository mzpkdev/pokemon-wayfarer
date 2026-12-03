<script lang="ts">
  import Button from "../../ui/Button.svelte"
  import Checkbox from "../../ui/Checkbox.svelte"

  type Props = {
    surfaceMapCount: number
    componentCount: number
    topologyDiagnosticCount: number
    atlasOverlapCount: number
    showTopologyConflicts: boolean
    showAtlasOverlaps: boolean
    showExits: boolean
    showObjects: boolean
    showEncounterTrainers?: boolean
    encounterMode?: boolean
    encounterMapCount?: number
    onToggleExits?: (value: boolean) => void
    onToggleObjects?: (value: boolean) => void
    onToggleEncounterTrainers?: (value: boolean) => void
    onToggleTopologyConflicts?: (value: boolean) => void
    onToggleAtlasOverlaps?: (value: boolean) => void
    onZoomOut?: () => void
    onZoomIn?: () => void
    onFit?: () => void
  }

  let {
    surfaceMapCount,
    componentCount,
    topologyDiagnosticCount,
    atlasOverlapCount,
    showTopologyConflicts,
    showAtlasOverlaps,
    showExits,
    showObjects,
    showEncounterTrainers = true,
    encounterMode = false,
    encounterMapCount = 0,
    onToggleExits,
    onToggleObjects,
    onToggleEncounterTrainers,
    onToggleTopologyConflicts,
    onToggleAtlasOverlaps,
    onZoomOut,
    onZoomIn,
    onFit,
  }: Props = $props()
</script>

<div class="window max-w-[52rem] px-3 py-2.5" role="group" aria-label="Map layers">
  <div class="flex flex-wrap items-center gap-x-4 gap-y-2">
    <span class="font-mono text-xs text-ink-3"
      >{surfaceMapCount} surfaces · {componentCount} groups</span
    >
    {#if encounterMode}
      <span class="font-mono text-xs text-ink-2">{encounterMapCount} encounter maps</span>
      <Checkbox checked={showEncounterTrainers} onCheckedChange={onToggleEncounterTrainers}
        >Trainer events</Checkbox
      >
    {:else}
      {#if topologyDiagnosticCount > 0}
        <Checkbox checked={showTopologyConflicts} onCheckedChange={onToggleTopologyConflicts}
          >Topology diagnostics ({topologyDiagnosticCount})</Checkbox
        >
      {/if}
      {#if atlasOverlapCount > 0}
        <Checkbox checked={showAtlasOverlaps} onCheckedChange={onToggleAtlasOverlaps}
          >Overlaps ({atlasOverlapCount})</Checkbox
        >
      {/if}
      <Checkbox checked={showExits} onCheckedChange={onToggleExits}>Exits</Checkbox>
      <Checkbox checked={showObjects} onCheckedChange={onToggleObjects}>Objects</Checkbox>
    {/if}
    <div class="ml-auto flex items-center gap-1.5" aria-label="Map controls">
      <Button
        class="min-w-8 px-2 py-0.5 font-mono"
        aria-label="Zoom out"
        onclick={() => onZoomOut?.()}>−</Button
      >
      <Button
        class="min-w-8 px-2 py-0.5 font-mono"
        aria-label="Zoom in"
        onclick={() => onZoomIn?.()}>+</Button
      >
      <Button class="px-2.5 py-0.5 text-sm" onclick={() => onFit?.()}>Fit view</Button>
    </div>
  </div>
</div>
