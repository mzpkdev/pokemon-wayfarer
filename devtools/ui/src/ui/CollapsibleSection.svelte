<script lang="ts">
  import type { Snippet } from "svelte"

  type Props = {
    title: string
    label?: string
    meta?: string
    count?: number | string
    open?: boolean
    children: Snippet
  }

  let { title, label = title, meta, count, open = false, children }: Props = $props()
</script>

<details class="min-w-0 border-b-2 border-line last:border-b-0" {open} aria-label={label}>
  <summary
    class="flex cursor-pointer list-none items-center justify-between gap-3 px-4 py-3 marker:content-none hover:bg-room-soft focus-visible:outline-offset-[-3px]"
  >
    <span class="min-w-0">
      <span class="block text-sm font-semibold text-ink">{title}</span>
      {#if meta}
        <span class="mt-0.5 block break-all font-mono text-[0.68rem] text-ink-3">{meta}</span>
      {/if}
    </span>
    <span class="flex shrink-0 items-center gap-3">
      {#if count !== undefined}
        <span class="border-2 border-ink bg-room px-1.5 font-mono text-xs text-room-ink"
          >{count}</span
        >
      {/if}
      <span class="disclosure-mark text-ink-3" aria-hidden="true">+</span>
    </span>
  </summary>
  <div class="min-w-0 border-t-2 border-line">{@render children()}</div>
</details>

<style>
  .disclosure-mark {
    font-family: var(--font-mono);
    font-size: 1rem;
    line-height: 1;
  }

  details[open] .disclosure-mark {
    color: var(--color-ink);
    transform: rotate(45deg);
  }
</style>
