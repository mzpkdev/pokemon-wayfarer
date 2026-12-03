<script lang="ts">
  import { ARCHETYPES, ROSTER_SIZE, archetypeName } from "../engine.js"
  import { scalerKind, type BalanceLab, type ScalerId } from "../lab.svelte.js"

  /** The experiment's scalers: team level and size, world scaling and archetype growth. */
  let { lab }: { lab: BalanceLab } = $props()

  const scalers: {
    id: ScalerId
    title: string
    by: string
    at: string
    unit: string
    min: number
    max: number
  }[] = [
    {
      id: "teamLevel",
      title: "Team level",
      by: "trainer TR",
      at: "TR",
      unit: "Lv.",
      min: 1,
      max: 100,
    },
    {
      id: "teamSize",
      title: "Team size",
      by: "trainer TR",
      at: "TR",
      unit: "Size",
      min: 1,
      max: ROSTER_SIZE,
    },
    {
      id: "wildLevel",
      title: "Wild level",
      by: "player TR",
      at: "TR",
      unit: "Lv.",
      min: 1,
      max: 100,
    },
    {
      id: "routeTrainerLevel",
      title: "Regular trainer level",
      by: "player TR",
      at: "TR",
      unit: "Lv.",
      min: 1,
      max: 100,
    },
    ...ARCHETYPES.map((id) => ({
      id,
      title: `${archetypeName(id)} growth`,
      by: "world progress",
      at: "World",
      unit: "%",
      min: 0,
      max: 100,
    })),
  ]
</script>

<details class="global-settings window">
  <summary>Scalers & experiment settings</summary>
  <p>
    Each scaler maps TR to a value through anchors: an interpolated scaler is linear between them,
    halves rounded up; a step scaler holds each anchor’s value until the next anchor. Both are flat
    past the last anchor. That anchor’s TR is the ceiling TR: a higher TR is never clamped but stops
    adding level or size. Anchors start at TR 0, rise in TR and never decrease in value. Team level
    and team size read each notable trainer’s own TR. Team level has its own low end (Lv 5 at TR 0,
    Lv 14 at TR 20) and matches the level cap anchors from TR 40 (Lv 100 at TR 160); team size is a
    step scaler with an anchor at each step’s start (0–10 → 1, 11–28 → 2, 29–43 → 3, 44–56 → 4,
    57–70 → 5, 71+ → 6). The wild level curve and regular trainer level curve are world scaling:
    they read the player’s TR and only feed the readout above. The nine archetype growth scalers,
    the Rival included, read world progress and give the growth % (0% at world progress 0, never
    decreasing, 0–100%, read as a whole percent) from start TR toward peak TR. Burst is the only
    step growth scaler, so it jumps at 4, 8, 16 and 24 badges; a Legend stays at 0%, so a Legend’s
    peak TR equals start TR (no Gym Leader is a Legend).
  </p>
  {#key lab.anchors}
    <form
      onsubmit={(event) => {
        event.preventDefault()
        lab.applyScalers(event.currentTarget)
      }}
    >
      <div class="scaler-grid">
        {#each scalers as scaler (scaler.id)}
          <div class="scaler" data-testid={`scaler-${scaler.id}`}>
            <h3>
              {scaler.title} <span class="muted">by {scaler.by}</span>
              <span class="scaler-kind" data-testid={`scaler-kind-${scaler.id}`}
                >{scalerKind(scaler.id)}</span
              >
            </h3>
            <table class="arc-table">
              <thead><tr><th>{scaler.at}</th><th>{scaler.unit}</th><th></th></tr></thead>
              <tbody>
                {#each lab.anchors[scaler.id] as [at, value], index}
                  <tr>
                    <td
                      >{#if index === 0}<span class="muted">0</span>{:else}<input
                          aria-label={`${scaler.title} anchor ${index + 1} ${scaler.at === "TR" ? "TR" : "world progress"}`}
                          name={`${scaler.id}-tr-${index}`}
                          type="number"
                          min="1"
                          step="1"
                          required
                          value={at}
                        />{/if}</td
                    >
                    <td
                      ><input
                        aria-label={`${scaler.title} anchor ${index + 1} value`}
                        name={`${scaler.id}-value-${index}`}
                        type="number"
                        min={scaler.min}
                        max={scaler.max}
                        step="1"
                        required
                        {value}
                      /></td
                    >
                    <td
                      >{#if index > 0}<button
                          type="button"
                          class="small"
                          aria-label={`Remove ${scaler.title} anchor ${index + 1}`}
                          onclick={() => lab.removeAnchor(scaler.id, index)}>Remove</button
                        >{/if}</td
                    >
                  </tr>
                {/each}
              </tbody>
            </table>
            <button type="button" class="small" onclick={() => lab.addAnchor(scaler.id)}
              >Add {scaler.title.toLowerCase()} anchor</button
            >
          </div>
        {/each}
      </div>
      <div class="actions">
        <button type="submit">Apply scalers</button><button type="button" onclick={lab.reset}
          >Reset all to catalog defaults</button
        >
      </div>
    </form>
  {/key}
  <p class="hint">
    Catalog growth, rosters, home regions, traits and play styles are placeholders. Seeded
    archetypes are out of scope for v0. This is separate from the scaler the ROM uses today.
  </p>
</details>
