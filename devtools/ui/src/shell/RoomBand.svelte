<script lang="ts">
  import type { Snippet } from "svelte"

  import { roomById, type RoomId } from "./rooms.js"

  export type RoomTab = {
    label: string
    href: string
    current: boolean
  }

  type Props = {
    room: RoomId
    /** The room's own sections, drawn as folder tabs. */
    tabs?: readonly RoomTab[]
    /** Buttons on the right of the band. */
    actions?: Snippet
  }

  let { room, tabs = [], actions }: Props = $props()

  let info = $derived(roomById(room))
</script>

<div
  class="sticky top-12 z-20 flex h-[52px] items-stretch gap-5 border-b-2 border-ink bg-room px-5 text-room-ink"
  data-testid="room-band"
>
  <h1 class="m-0 self-center font-display text-2xl leading-none font-semibold tracking-[0.01em]">
    {info.label}<small class="ml-2 font-pixel text-[11px] font-normal opacity-80" aria-hidden="true"
      >{info.version}</small
    >
  </h1>
  {#if tabs.length > 0}
    <nav class="flex items-end gap-1" aria-label={`${info.label} sections`}>
      {#each tabs as tab (tab.href)}
        <a
          class={[
            "inline-flex items-center border-2 border-b-0 px-3.5 text-sm font-semibold no-underline",
            tab.current
              ? "-mb-0.5 h-10 border-ink bg-paper text-ink"
              : "h-[38px] border-transparent hover:bg-white/25",
          ]}
          href={tab.href}
          aria-current={tab.current ? "page" : undefined}>{tab.label}</a
        >
      {/each}
    </nav>
  {/if}
  {#if actions}
    <div class="ml-auto flex items-center gap-2">{@render actions()}</div>
  {/if}
</div>
