<script lang="ts">
  import { rooms, type RoomId } from "./rooms.js"

  type Props = { active: RoomId }

  let { active }: Props = $props()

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
  class="sticky top-0 z-30 flex h-12 items-stretch gap-1 bg-ink pr-3 pl-4 text-white"
  data-testid="topnav"
>
  <a
    class="mr-4 inline-flex items-center gap-2.5 font-pixel text-sm tracking-[0.04em] text-white no-underline"
    href={rooms[0]!.href}
  >
    <span class="grid grid-cols-[repeat(2,7px)] gap-0.5" aria-hidden="true">
      {#each rooms as room (room.id)}
        <i class="block size-[7px]" style:background={room.color}></i>
      {/each}
    </span>
    WAYFARER
  </a>
  <nav class="flex items-stretch gap-0.5" aria-label="Tools">
    {#each rooms as room (room.id)}
      {@const current = room.id === active}
      <a
        class={[
          "inline-flex items-center gap-2.5 px-4 font-pixel text-[13px] tracking-[0.03em] no-underline",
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
        {room.label}
        <kbd
          class={[
            "border px-1 font-mono text-[10px] leading-4",
            current ? "border-current opacity-70" : "border-[#3a3a3a] text-[#8d887f]",
          ]}
          aria-hidden="true">{room.shortcut}</kbd
        >
      </a>
    {/each}
  </nav>
</header>
