<script lang="ts">
  import type { MetatileCatalogContext } from "./catalog.js"
  import { cn } from "../../lib/cn.js"
  import Window from "../../ui/Window.svelte"

  type Props = {
    activeContextId: string
    contexts: readonly MetatileCatalogContext[]
    loadingContextId?: string | null
    onSelectContext?: (id: string) => void
  }

  let { activeContextId, contexts, loadingContextId = null, onSelectContext }: Props = $props()
  let query = $state("")
  let list = $state<HTMLUListElement | null>(null)

  const labelFor = (context: MetatileCatalogContext): string => {
    return `${context.primaryTileset} + ${context.secondaryTileset}`
  }

  /** Tileset names without the source prefix, for the compact list rows. */
  const shortName = (tileset: string): string => tileset.replace(/^gTileset_/, "")

  let visibleContexts = $derived(
    contexts
      .filter((context) =>
        labelFor(context).toLocaleLowerCase("en").includes(query.toLocaleLowerCase("en")),
      )
      .toSorted((left, right) => {
        const usageDifference = right.usedMetatileCount - left.usedMetatileCount
        if (usageDifference) return usageDifference
        const placementDifference = right.placementCount - left.placementCount
        if (placementDifference) return placementDifference
        return labelFor(left).localeCompare(labelFor(right))
      }),
  )

  /* Keep the active context in view inside the list, without scrolling the page. */
  $effect(() => {
    const row = list?.querySelector<HTMLElement>(
      `[data-context-id="${CSS.escape(activeContextId)}"]`,
    )
    if (!list || !row) return
    const top = row.offsetTop
    if (top < list.scrollTop || top + row.offsetHeight > list.scrollTop + list.clientHeight) {
      list.scrollTop = top - (list.clientHeight - row.offsetHeight) / 2
    }
  })
</script>

<Window as="nav" class="grid min-h-0 content-start" aria-label="Metatile render contexts">
  <div class="flex items-baseline justify-between gap-2 border-b-2 border-ink px-3 pt-3 pb-2">
    <h2 class="m-0 text-label">Render contexts</h2>
    <span class="font-mono text-xs text-ink-3">{contexts.length}</span>
  </div>
  <div class="border-b-2 border-line p-2">
    <label class="sr-only" for="metatile-context-search">Find a render context</label>
    <input
      id="metatile-context-search"
      class="h-8 w-full border-2 border-ink bg-surface px-2 text-sm text-ink placeholder:text-ink-3"
      bind:value={query}
      placeholder="Find a tileset"
      type="search"
    />
  </div>
  <ul
    bind:this={list}
    class="relative m-0 grid max-h-[26rem] list-none content-start overflow-y-auto p-1.5"
  >
    {#each visibleContexts as context (context.id)}
      {@const active = context.id === activeContextId}
      <li data-context-id={context.id}>
        <button
          type="button"
          class={cn(
            "grid w-full min-w-0 gap-0.5 px-2 py-1.5 text-left",
            active
              ? "bg-room font-semibold text-room-ink outline-2 -outline-offset-2 outline-ink"
              : "text-ink hover:bg-room-soft",
          )}
          aria-busy={context.id === loadingContextId ? "true" : undefined}
          aria-current={active ? "true" : undefined}
          onclick={() => onSelectContext?.(context.id)}
        >
          <span class="sr-only">{labelFor(context)},</span>
          <span class="min-w-0 text-sm break-words" aria-hidden="true"
            >{shortName(context.primaryTileset)}<span class="font-normal opacity-80"
              >{` + ${shortName(context.secondaryTileset)}`}</span
            ></span
          >
          <small
            class={cn("font-mono text-[0.68rem] font-normal", active ? "opacity-90" : "text-ink-3")}
            >{context.mapCount} maps · {context.usedMetatileCount} used</small
          >
        </button>
      </li>
    {/each}
    {#if visibleContexts.length === 0}
      <li class="px-2 py-3 text-xs text-ink-3">No render contexts match that ID.</li>
    {/if}
  </ul>
</Window>
