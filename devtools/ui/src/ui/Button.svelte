<script lang="ts">
  import type { Snippet } from "svelte"
  import type { HTMLButtonAttributes } from "svelte/elements"

  import { cn } from "../lib/cn.js"

  type Props = HTMLButtonAttributes & {
    children?: Snippet
    class?: string
    variant?: "outline" | "selected" | "solid" | "subtle"
  }

  let {
    children,
    class: className,
    type = "button",
    variant = "outline",
    ...rest
  }: Props = $props()

  const variants = {
    outline:
      "border-2 border-ink bg-surface text-ink shadow-lift-sm hover:bg-room-soft active:translate-x-[3px] active:translate-y-[3px] active:shadow-none",
    solid:
      "border-2 border-ink bg-ink text-white shadow-lift-sm hover:bg-ink-2 active:translate-x-[3px] active:translate-y-[3px] active:shadow-none",
    selected: "border-2 border-ink bg-room text-room-ink",
    subtle: "border-2 border-transparent text-ink-2 hover:bg-room-soft hover:text-ink",
  }
</script>

<button
  {...rest}
  {type}
  class={cn(
    "px-3 py-1.5 font-semibold disabled:cursor-not-allowed disabled:opacity-60 disabled:active:translate-none",
    variants[variant],
    className,
  )}
>
  {@render children?.()}
</button>
