<script lang="ts">
  import { Slider as ArkSlider } from "@ark-ui/svelte/slider"

  type Props = {
    label: string
    minimum: number
    maximum: number
    step?: number
    value: number
    onValueChange?: (value: number) => void
  }

  let { label, minimum, maximum, step = 1, value, onValueChange }: Props = $props()

  const handleValueChange = (details: { value: number[] }): void => {
    const next = details.value[0]
    if (next !== undefined) onValueChange?.(next)
  }
</script>

<ArkSlider.Root
  class="grid min-w-48 gap-2"
  min={minimum}
  max={maximum}
  {step}
  value={[value]}
  onValueChange={handleValueChange}
>
  <div class="flex items-baseline justify-between gap-4">
    <ArkSlider.Label class="text-label">{label}</ArkSlider.Label>
    <ArkSlider.ValueText class="font-mono text-sm font-medium text-ink" />
  </div>
  <ArkSlider.Control class="relative flex h-5 touch-none items-center">
    <ArkSlider.Track class="h-2 w-full border-2 border-ink bg-surface">
      <ArkSlider.Range class="h-full bg-room" />
    </ArkSlider.Track>
    <ArkSlider.Thumb
      index={0}
      class="size-4 border-2 border-ink bg-room shadow-lift-sm data-focus-visible:outline-3 data-focus-visible:outline-offset-2 data-focus-visible:outline-sapphire"
    >
      <ArkSlider.HiddenInput />
    </ArkSlider.Thumb>
  </ArkSlider.Control>
</ArkSlider.Root>
