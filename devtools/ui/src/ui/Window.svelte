<script lang="ts">
  import type { Snippet } from "svelte"
  import type { HTMLAttributes } from "svelte/elements"

  import { cn } from "../lib/cn.js"

  type Props = HTMLAttributes<HTMLElement> & {
    /** The element to render; pick the landmark the panel is. */
    as?: "section" | "div" | "aside" | "nav" | "article" | "header"
    children?: Snippet
    class?: string
  }

  let { as = "section", children, class: className, ...rest }: Props = $props()
</script>

<!-- A GBA-window panel: white, ink frame, hard offset shadow. -->
<svelte:element this={as} {...rest} class={cn("window", className)}>
  {@render children?.()}
</svelte:element>
