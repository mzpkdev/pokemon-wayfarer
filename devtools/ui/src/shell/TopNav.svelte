<script lang="ts">
  import JumpPalette from "./JumpPalette.svelte"
  import { rooms, type RoomId } from "./rooms.js"

  type Props = { active: RoomId }

  let { active }: Props = $props()

  let palette = $state<ReturnType<typeof JumpPalette> | null>(null)

  const isMac = typeof navigator !== "undefined" && /Mac|iPhone|iPad/.test(navigator.platform)

  const isTyping = (target: EventTarget | null): boolean => {
    if (!(target instanceof HTMLElement)) return false
    return (
      target.isContentEditable ||
      target instanceof HTMLInputElement ||
      target instanceof HTMLTextAreaElement ||
      target instanceof HTMLSelectElement
    )
  }

  const handleKeydown = (event: KeyboardEvent): void => {
    if (event.defaultPrevented || event.altKey || event.ctrlKey || event.metaKey) return
    if (isTyping(event.target)) return
    const room = rooms.find((candidate) => candidate.shortcut === event.key)
    if (!room || room.id === active) return
    event.preventDefault()
    window.location.hash = room.href
  }
</script>

<svelte:window onkeydown={handleKeydown} />

<header
  class="sticky top-0 z-30 flex h-12 items-stretch gap-1 bg-ink pr-2 pl-3 text-white sm:pr-3 sm:pl-4"
  data-testid="topnav"
>
  <a
    class="mr-2 inline-flex items-center gap-2.5 font-pixel text-sm tracking-[0.04em] text-white no-underline lg:mr-4"
    href={rooms[0]!.href}
  >
    <span class="grid grid-cols-[repeat(2,7px)] gap-0.5" aria-hidden="true">
      {#each rooms as room (room.id)}
        <i class="block size-[7px]" style:background={room.color}></i>
      {/each}
    </span>
    <span class="sr-only lg:not-sr-only">WAYFARER</span>
  </a>
  <nav class="flex items-stretch gap-0.5" aria-label="Tools">
    {#each rooms as room (room.id)}
      {@const current = room.id === active}
      <a
        class={[
          "inline-flex items-center gap-2.5 px-3 font-pixel text-[13px] tracking-[0.03em] no-underline md:px-4",
          current ? "bg-room text-room-ink" : "text-[#cfcac0] hover:bg-[#222] hover:text-white",
        ]}
        href={room.href}
        aria-current={current ? "page" : undefined}
        aria-keyshortcuts={room.shortcut}
      >
        <span
          class="block size-2 shrink-0"
          style:background={current ? "var(--room-ink)" : room.color}
          aria-hidden="true"
        ></span>
        <span class={current ? undefined : "sr-only md:not-sr-only"}>{room.label}</span>
        <kbd
          class={[
            "hidden border px-1 font-mono text-[10px] leading-4 lg:inline",
            current ? "border-current opacity-70" : "border-[#3a3a3a] text-[#8d887f]",
          ]}
          aria-hidden="true">{room.shortcut}</kbd
        >
      </a>
    {/each}
  </nav>
  <button
    class="ml-auto inline-flex h-8 shrink-0 cursor-pointer items-center gap-2.5 self-center border border-[#3a3a3a] bg-[#1e1e1e] px-2.5 text-[13px] text-[#aaa59b] hover:border-[#5a5a5a] hover:text-white lg:min-w-60 lg:pr-1.5"
    type="button"
    aria-keyshortcuts={isMac ? "Meta+K" : "Control+K"}
    onclick={() => palette?.open()}
  >
    <svg
      class="size-3.5"
      viewBox="0 0 24 24"
      fill="none"
      stroke="currentColor"
      stroke-width="2.5"
      stroke-linecap="square"
      aria-hidden="true"><circle cx="11" cy="11" r="7" /><path d="m20 20-3.5-3.5" /></svg
    >
    <span class="sr-only lg:not-sr-only">Jump to anything…</span>
    <kbd
      class="ml-auto hidden border border-[#3a3a3a] px-1.5 py-px font-mono text-[10px] text-[#cfcac0] lg:inline"
      aria-hidden="true">{isMac ? "⌘K" : "Ctrl K"}</kbd
    >
  </button>
</header>

<JumpPalette bind:this={palette} />
