<script lang="ts">
  import { tick } from "svelte"

  import { productDocuments } from "../modules/docs/documents.js"
  import trainerCatalog from "../modules/trainer-balance/catalog.json"
  import { fieldMapSummaries, loadFieldCatalogJson } from "./fieldCatalog.js"
  import { searchEntries, type JumpEntry } from "./jump.js"
  import { DEFAULT_FIELD_BUILD, fieldMapHref, labTrainerHref, libraryDocHref } from "./links.js"
  import { roomById, rooms } from "./rooms.js"

  let dialog = $state<HTMLDialogElement | null>(null)
  let input = $state<HTMLInputElement | null>(null)
  let query = $state("")
  let activeIndex = $state(0)
  let mapEntries = $state<JumpEntry[]>([])
  let mapsState = $state<"idle" | "loading" | "ready" | "error">("idle")

  const staticEntries: JumpEntry[] = [
    ...rooms.map((room) => ({
      room: room.id,
      label: room.label,
      detail: `${room.version} · tool`,
      href: room.href,
    })),
    ...trainerCatalog.trainers.map((trainer) => ({
      room: "lab" as const,
      label: trainer.name,
      detail: `${trainer.region} · ${trainer.role}`,
      href: labTrainerHref(trainer.id),
    })),
    ...productDocuments.map((document) => ({
      room: "library" as const,
      label: document.title,
      detail: document.path,
      href: libraryDocHref(document.path),
    })),
  ]

  let results = $derived(searchEntries([...staticEntries, ...mapEntries], query))

  const loadMaps = (): void => {
    if (mapsState !== "idle") return
    mapsState = "loading"
    loadFieldCatalogJson()
      .then((catalog) => {
        mapEntries = fieldMapSummaries(catalog).map((map) => ({
          room: "field" as const,
          label: map.name,
          detail: [map.id, map.mapSection, map.region].filter(Boolean).join(" · "),
          href: fieldMapHref(
            map.name,
            map.builds.includes(DEFAULT_FIELD_BUILD) ? null : (map.builds[0] ?? null),
          ),
        }))
        mapsState = "ready"
      })
      .catch(() => {
        mapsState = "error"
      })
  }

  export const open = async (): Promise<void> => {
    if (!dialog || dialog.open) return
    query = ""
    activeIndex = 0
    dialog.showModal()
    loadMaps()
    await tick()
    input?.focus()
  }

  const close = (): void => {
    dialog?.close()
  }

  const go = (entry: JumpEntry | undefined): void => {
    if (!entry) return
    close()
    if (entry.href.startsWith("#")) window.location.hash = entry.href
    else window.location.assign(entry.href)
  }

  const optionId = (index: number): string => `jump-option-${index}`

  const scrollActiveIntoView = async (): Promise<void> => {
    await tick()
    document.getElementById(optionId(activeIndex))?.scrollIntoView({ block: "nearest" })
  }

  const handleInputKeydown = (event: KeyboardEvent): void => {
    if (event.key === "ArrowDown" || event.key === "ArrowUp") {
      event.preventDefault()
      if (results.length === 0) return
      const step = event.key === "ArrowDown" ? 1 : -1
      activeIndex = (activeIndex + step + results.length) % results.length
      void scrollActiveIntoView()
    } else if (event.key === "Enter") {
      event.preventDefault()
      go(results[activeIndex])
    }
  }

  const handleWindowKeydown = (event: KeyboardEvent): void => {
    if (event.key.toLocaleLowerCase("en") !== "k" || !(event.metaKey || event.ctrlKey)) return
    event.preventDefault()
    if (dialog?.open) close()
    else void open()
  }

  const handleBackdropClick = (event: MouseEvent): void => {
    if (event.target === dialog) close()
  }
</script>

<svelte:window onkeydown={handleWindowKeydown} />

<!-- svelte-ignore a11y_click_events_have_key_events, a11y_no_noninteractive_element_interactions -->
<dialog
  bind:this={dialog}
  class="window m-auto mt-[12vh] w-[min(40rem,calc(100vw-2rem))] p-0 text-ink backdrop:bg-ink/40"
  aria-label="Jump to anything"
  onclick={handleBackdropClick}
>
  <div class="flex items-center gap-2.5 border-b-2 border-ink px-3">
    <svg
      class="size-4 shrink-0 text-ink-3"
      viewBox="0 0 24 24"
      fill="none"
      stroke="currentColor"
      stroke-width="2.5"
      stroke-linecap="square"
      aria-hidden="true"><circle cx="11" cy="11" r="7" /><path d="m20 20-3.5-3.5" /></svg
    >
    <input
      bind:this={input}
      bind:value={query}
      class="h-12 min-w-0 flex-1 border-0 bg-transparent text-base outline-none placeholder:text-ink-3"
      type="text"
      placeholder="Maps, documents, trainers, tools…"
      role="combobox"
      aria-label="Jump to"
      aria-expanded="true"
      aria-controls="jump-results"
      aria-autocomplete="list"
      aria-activedescendant={results.length > 0 ? optionId(activeIndex) : undefined}
      autocomplete="off"
      spellcheck="false"
      oninput={() => (activeIndex = 0)}
      onkeydown={handleInputKeydown}
    />
    <kbd class="border border-line px-1.5 font-mono text-[10px] text-ink-3">esc</kbd>
  </div>
  <ul id="jump-results" class="m-0 max-h-[50vh] list-none overflow-y-auto p-1.5" role="listbox">
    {#each results as entry, index (`${entry.room}:${entry.href}`)}
      {@const room = roomById(entry.room)}
      <li
        id={optionId(index)}
        class={[
          "grid cursor-pointer grid-cols-[10px_minmax(0,1fr)_auto] items-center gap-3 px-3 py-2",
          index === activeIndex && "bg-room-soft outline-2 outline-ink",
        ]}
        role="option"
        aria-selected={index === activeIndex}
        onclick={() => go(entry)}
        onmousemove={() => (activeIndex = index)}
      >
        <span
          class="block size-2.5 outline-[1.5px] outline-ink outline-solid"
          style:background={room.color}
          aria-hidden="true"
        ></span>
        <span class="min-w-0">
          <span class="block truncate text-sm font-semibold">{entry.label}</span>
          <span class="block truncate font-mono text-[11px] text-ink-3">{entry.detail}</span>
        </span>
        <span class="text-label">{room.label}</span>
      </li>
    {:else}
      <li class="px-3 py-6 text-center text-sm text-ink-3" role="presentation">
        {mapsState === "loading" ? "Loading maps…" : "Nothing matches."}
      </li>
    {/each}
  </ul>
  {#if mapsState === "error"}
    <p class="m-0 border-t-2 border-line px-4 py-2 text-xs text-ink-3">
      Maps are unavailable: the map catalog could not be loaded.
    </p>
  {/if}
</dialog>
