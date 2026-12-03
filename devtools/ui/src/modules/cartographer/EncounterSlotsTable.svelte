<script lang="ts">
  import { mapImageUrl } from "./urls.js"
  import type { ResolvedEncounterSlot } from "./encounters.js"

  type Props = {
    slots: readonly ResolvedEncounterSlot[]
    trainerRating: number
  }

  let { slots, trainerRating }: Props = $props()

  const levelLabel = (minimum: number, maximum: number): string => {
    return minimum === maximum ? `Lv. ${minimum}` : `Lv. ${minimum}–${maximum}`
  }

  const percentage = (weight: number): string => {
    return `${(weight * 100).toFixed(1).replace(/\.0$/, "")}%`
  }
</script>

<div class="min-w-0 overflow-x-auto border-2 border-ink [scrollbar-width:thin]">
  <table class="w-full min-w-[26rem] border-collapse text-left text-sm">
    <thead class="bg-paper text-ink-3">
      <tr class="font-mono text-[0.68rem] tracking-[0.06em]">
        <th scope="col" class="border-b border-line px-3 py-2 font-medium">Slot</th>
        <th scope="col" class="border-b border-line px-3 py-2 font-medium">Table species</th>
        <th scope="col" class="border-b border-line px-3 py-2 font-medium"
          >Rolls at rating {trainerRating}</th
        >
        <th scope="col" class="border-b border-line px-3 py-2 text-right font-medium"
          >Selection weight</th
        >
      </tr>
    </thead>
    <tbody>
      {#each slots as slot (slot.source.slotIndex)}
        <tr class="border-b border-line last:border-b-0">
          <td class="px-3 py-3 align-top font-mono text-xs text-ink-3"
            >{slot.source.slotIndex + 1}</td
          >
          <td class="px-3 py-3 align-top">
            <div class="flex min-w-0 items-center gap-2 font-medium text-ink">
              {#if slot.source.sprite}
                <img
                  class="size-7 shrink-0 object-contain [image-rendering:pixelated]"
                  src={mapImageUrl(slot.source.sprite.path)}
                  alt=""
                  width={slot.source.sprite.widthPixels}
                  height={slot.source.sprite.heightPixels}
                />
              {/if}
              <span class="min-w-0 break-words"
                >{slot.source.speciesLabel ?? slot.source.speciesId}</span
              >
            </div>
            <p class="mb-0 mt-1 font-mono text-[0.68rem] text-ink-3">
              {#if slot.fishingRod}
                profile weight {slot.rawWeight}
              {:else}
                table weight {slot.rawWeight}
              {/if}
            </p>
          </td>
          <td class="px-3 py-3 align-top">
            {#if slot.outcomes.length === 0}
              <span class="text-ink-3">Projection unavailable</span>
            {:else}
              <ul class="m-0 grid list-none gap-2 p-0">
                {#each slot.outcomes as outcome (`${outcome.speciesId}-${outcome.projectedMinimumLevel}`)}
                  <li class="flex min-w-0 items-center gap-2">
                    {#if outcome.sprite}
                      <img
                        class="size-7 shrink-0 object-contain [image-rendering:pixelated]"
                        src={mapImageUrl(outcome.sprite.path)}
                        alt=""
                        width={outcome.sprite.widthPixels}
                        height={outcome.sprite.heightPixels}
                      />
                    {/if}
                    <span class="min-w-0">
                      <span class="font-medium">{outcome.speciesLabel}</span>
                      <span class="block font-mono text-[0.68rem] text-ink-3">
                        {levelLabel(outcome.projectedMinimumLevel, outcome.projectedMaximumLevel)}
                        · {percentage(outcome.chance)} of this slot
                      </span>
                    </span>
                  </li>
                {/each}
              </ul>
            {/if}
          </td>
          <td class="px-3 py-3 text-right align-top font-mono text-xs">
            {percentage(slot.selectionWeight)}
          </td>
        </tr>
      {/each}
    </tbody>
  </table>
</div>
