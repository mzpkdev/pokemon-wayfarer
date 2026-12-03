<script lang="ts">
  import { Checkbox as ArkCheckbox } from "@ark-ui/svelte/checkbox"
  import type { Snippet } from "svelte"

  type Props = {
    checked: boolean
    children?: Snippet
    onCheckedChange?: (checked: boolean) => void
  }

  let { checked = $bindable(), children, onCheckedChange }: Props = $props()

  const handleCheckedChange = (details: { checked: boolean | "indeterminate" }): void => {
    onCheckedChange?.(details.checked === true)
  }
</script>

<ArkCheckbox.Root
  bind:checked
  class="flex cursor-pointer items-center gap-2 text-sm whitespace-nowrap text-ink-2"
  onCheckedChange={handleCheckedChange}
>
  <ArkCheckbox.Control
    class="pointer-events-none flex size-[1.1rem] shrink-0 items-center justify-center border-2 border-ink bg-surface leading-none text-room-ink data-[state=checked]:bg-room data-focus-visible:outline-3 data-focus-visible:outline-offset-2 data-focus-visible:outline-sapphire"
  >
    <ArkCheckbox.Indicator>
      <svg aria-hidden="true" class="block size-3" viewBox="0 0 12 12"
        ><path d="m2 6 2.5 2.5L10 3" fill="none" stroke="currentColor" stroke-width="2" /></svg
      >
    </ArkCheckbox.Indicator>
  </ArkCheckbox.Control>
  <ArkCheckbox.HiddenInput />
  <ArkCheckbox.Label>{@render children?.()}</ArkCheckbox.Label>
</ArkCheckbox.Root>
