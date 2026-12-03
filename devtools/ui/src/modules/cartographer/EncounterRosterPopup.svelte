<script lang="ts">
  import {
    placeLabel,
    type EncounterRosterMethodType,
    type ResolvedEncounterPopulation,
  } from "./encounters.js"
  import { mapImageUrl } from "./urls.js"

  type Props = {
    mapName: string
    method: EncounterRosterMethodType
    population: ResolvedEncounterPopulation
    trainerRating: number
    productName: string | null
    onClose: () => void
  }

  let { mapName, method, population, trainerRating, productName, onClose }: Props = $props()

  const methodLabels: Record<EncounterRosterMethodType, string> = {
    land_mons: "Land",
    water_mons: "Water",
  }

  const timeLabels = {
    morning: "Morning",
    day: "Day",
    evening: "Evening",
    night: "Night",
  } as const

  const levelLabel = (minimum: number, maximum: number): string => {
    return minimum === maximum ? `Lv. ${minimum}` : `Lv. ${minimum}-${maximum}`
  }

  const percentage = (weight: number): string => {
    return `${(weight * 100).toFixed(1).replace(/\.0$/, "")}%`
  }

  const runtimeUseLabel = (
    use: ResolvedEncounterPopulation["sources"][number]["activations"][number],
  ): string => {
    return timeLabels[use.timeOfDay]
  }
</script>

<div
  class="flex max-h-[calc(58vh-2rem)] w-[min(42rem,calc(100vw-2rem))] flex-col overflow-hidden window"
  role="dialog"
  aria-modal="false"
  aria-labelledby="encounter-roster-popup-title"
  aria-describedby="encounter-roster-popup-summary"
  tabindex="-1"
  onkeydown={(event) => {
    if (event.key === "Escape") {
      event.preventDefault()
      event.stopPropagation()
      onClose()
    }
  }}
>
  <header class="flex items-start justify-between gap-4 border-b border-line p-4">
    <div class="min-w-0">
      <p class="m-0 text-label">Projected encounter population</p>
      <h2 id="encounter-roster-popup-title" class="mb-0 mt-1 break-words text-lg font-semibold">
        {mapName} · {methodLabels[method]}
      </h2>
      <p id="encounter-roster-popup-summary" class="mb-0 mt-1 font-mono text-[0.68rem] text-ink-3">
        Trainer Rating {trainerRating}{productName ? ` · ${productName}` : ""}
      </p>
    </div>
    <button
      type="button"
      class="grid size-8 shrink-0 cursor-pointer place-items-center border-2 border-ink bg-surface font-mono text-base text-ink hover:bg-room-soft"
      aria-label="Close encounter roster"
      onclick={onClose}
    >
      ×
    </button>
  </header>

  <div class="[scrollbar-width:thin] min-h-0 flex-1 overflow-y-auto p-4">
    {#if population.sources.length === 0}
      <p class="m-0 text-sm leading-6 text-ink-3">
        No projected {methodLabels[method].toLowerCase()} population is available for this game version
        at Trainer Rating {trainerRating}.
      </p>
    {:else}
      <div class="grid gap-4">
        {#if population.unavailableTimes.length > 0}
          <p class="m-0 border border-line px-3 py-2 text-xs leading-5 text-ink-3">
            No {methodLabels[method].toLowerCase()} source is available at
            {population.unavailableTimes.map((time) => timeLabels[time]).join(", ")}.
          </p>
        {/if}
        {#each population.sources as source (source.key)}
          <section
            class="min-w-0 border border-line"
            aria-label={`Source encounter set ${source.set.baseLabel}`}
          >
            <header class="border-b border-line bg-paper px-3 py-2">
              <h3 class="m-0 break-all font-mono text-xs font-semibold">
                {source.set.baseLabel}
              </h3>
              <p class="mb-0 mt-1 text-xs text-ink-3">
                {placeLabel(source.set.place)} · place level {source.placeLevel} (rolls ±2) · {source
                  .set.runtimeTime} table
              </p>
              {#if source.activations.length > 0}
                <ul class="mb-0 mt-2 flex list-none flex-wrap gap-1 p-0" aria-label="Runtime use">
                  {#each source.activations as use (`${use.timeOfDay}-${use.resolution}`)}
                    <li class="border border-line px-2 py-1 font-mono text-[0.62rem] text-ink-3">
                      {runtimeUseLabel(use)}
                    </li>
                  {/each}
                </ul>
              {:else}
                <p class="mb-0 mt-2 text-xs text-ink-3">
                  The game picks this table itself rather than by time of day.
                </p>
              {/if}
            </header>

            <ol class="m-0 grid list-none divide-y divide-line p-0">
              {#each source.slots as slot (`${slot.source.slotIndex}-${slot.source.speciesId}`)}
                <li
                  class="grid gap-2 px-3 py-3 sm:grid-cols-[1fr_auto]"
                  aria-label={`Table slot ${slot.source.slotIndex + 1} ${slot.source.speciesLabel ?? slot.source.speciesId}`}
                >
                  <div class="min-w-0">
                    <div class="flex min-w-0 items-center gap-2">
                      {#if slot.source.sprite}
                        <img
                          class="size-8 shrink-0 object-contain [image-rendering:pixelated]"
                          src={mapImageUrl(slot.source.sprite.path)}
                          alt=""
                          width={slot.source.sprite.widthPixels}
                          height={slot.source.sprite.heightPixels}
                        />
                      {/if}
                      <div class="min-w-0">
                        <p class="m-0 break-words text-sm font-medium">
                          Slot {slot.source.slotIndex + 1}: {slot.source.speciesLabel ??
                            slot.source.speciesId}
                        </p>
                        <p class="mb-0 mt-0.5 font-mono text-[0.64rem] text-ink-3">
                          table weight {slot.rawWeight}
                        </p>
                      </div>
                    </div>

                    {#if slot.outcomes.length > 0}
                      <ul class="mb-0 mt-2 grid list-none gap-1 border-l border-line pl-3">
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
                            <span class="min-w-0 text-sm">
                              <span class="font-medium">{outcome.speciesLabel}</span>
                              <span class="block font-mono text-[0.64rem] text-ink-3">
                                {levelLabel(
                                  outcome.projectedMinimumLevel,
                                  outcome.projectedMaximumLevel,
                                )} · {percentage(outcome.chance)}
                              </span>
                            </span>
                          </li>
                        {/each}
                      </ul>
                    {:else}
                      <p class="mb-0 mt-2 text-xs text-ink-3">
                        Projection unavailable for this slot.
                      </p>
                    {/if}
                  </div>
                  <p class="m-0 font-mono text-xs sm:text-right">
                    <span class="block text-[0.6rem] uppercase tracking-[0.08em]">Selection</span>
                    {percentage(slot.selectionWeight)}
                  </p>
                </li>
              {/each}
            </ol>
          </section>
        {/each}
      </div>
    {/if}
  </div>
</div>
