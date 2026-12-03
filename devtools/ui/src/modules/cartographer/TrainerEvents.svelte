<script lang="ts">
  import type { CatalogObject } from "./catalog.js"
  import { cn } from "../../lib/cn.js"
  import type { ObjectSelection } from "./types.js"
  import Button from "../../ui/Button.svelte"
  import CollapsibleSection from "../../ui/CollapsibleSection.svelte"
  import { mapImageUrl } from "./urls.js"

  type Props = {
    mapName: string
    trainers: readonly CatalogObject[]
    selectedObject: ObjectSelection | null
    onSelectTrainer?: (trainer: CatalogObject) => void
  }

  let { mapName, trainers, selectedObject, onSelectTrainer }: Props = $props()

  const isSelected = (trainer: CatalogObject): boolean => {
    return selectedObject?.sourceMapName === mapName && selectedObject.objectId === trainer.objectId
  }
</script>

<CollapsibleSection
  title="Trainer events"
  count={trainers.length}
  open={trainers.some((trainer) => isSelected(trainer))}
>
  {#if trainers.length === 0}
    <p class="m-0 p-4 text-sm text-ink-2">No trainer events are recorded for this map.</p>
  {:else}
    <p class="m-0 px-4 pt-3 text-sm leading-5 text-ink-2">
      Placed trainer events from this map’s source data.
    </p>
    <ul class="m-0 grid min-w-0 list-none gap-1.5 p-3">
      {#each trainers as trainer (trainer.objectId)}
        <li class="min-w-0">
          <Button
            class={cn(
              "flex w-full min-w-0 items-center gap-3 px-2.5 py-1.5 text-left shadow-none",
              isSelected(trainer) ? "border-ink bg-room-soft" : "border-line",
            )}
            aria-pressed={isSelected(trainer)}
            onclick={() => onSelectTrainer?.(trainer)}
          >
            {#if trainer.sprite}
              <span
                class="flex size-9 shrink-0 items-end justify-center border-2 border-ink bg-paper"
              >
                <img
                  src={mapImageUrl(trainer.sprite.path)}
                  alt=""
                  width={trainer.sprite.widthPixels}
                  height={trainer.sprite.heightPixels}
                  class="max-h-8 max-w-7 object-contain [image-rendering:pixelated]"
                />
              </span>
            {/if}
            <span class="min-w-0 flex-1">
              <span class="block break-words text-sm font-semibold">
                {trainer.kind.action ?? "Trainer event"}
              </span>
              <span class="mt-0.5 block break-all font-mono text-[0.68rem] font-normal text-ink-3">
                ({trainer.xMetatiles}, {trainer.yMetatiles}) · {trainer.graphicsId}
              </span>
            </span>
            <span class="shrink-0 text-[0.68rem] font-normal text-ink-3">
              {isSelected(trainer) ? "Selected" : trainer.sprite ? "Sprite" : "Marker"}
            </span>
          </Button>
        </li>
      {/each}
    </ul>
  {/if}
</CollapsibleSection>
