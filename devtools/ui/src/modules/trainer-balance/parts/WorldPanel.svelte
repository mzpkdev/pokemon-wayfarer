<script lang="ts">
  import { badgeMatchText } from "../engine.js"
  import { reflect, signed } from "../format.js"
  import { PLAYER_TR_SLIDER_MAX, type BalanceLab } from "../lab.svelte.js"

  let { lab }: { lab: BalanceLab } = $props()

  const ticks = [0, 4, 8, 12, 16, 20, 24]
</script>

<section class="world-panel window" aria-label="World progress">
  <div class="badge-count">
    <span class="eyebrow">Player badges</span>
    <div><strong data-testid="badge-count">{lab.badges ?? "–"}</strong><span>/ 24</span></div>
  </div>
  <div class="badge-slider">
    <label for="badge-progress" class="visually-hidden">Badges earned</label>
    <input
      id="badge-progress"
      type="range"
      min="0"
      max="24"
      step="1"
      value={lab.badgeFloor}
      oninput={(event) => lab.setBadges(event.currentTarget.valueAsNumber)}
    />
    <div class="slider-ticks">
      {#each ticks as badge}<button
          type="button"
          class:active={lab.badges === badge}
          onclick={() => lab.setBadges(badge)}
          aria-label={`Set ${badge} badges`}>{badge}</button
        >{/each}
    </div>
    <div class="tr-control">
      <label for="player-tr-input">Player TR</label><input
        id="player-tr-input"
        type="number"
        min="0"
        step="1"
        value={lab.playerTR}
        oninput={(event) => {
          lab.setPlayerTR(event.currentTarget.valueAsNumber)
          reflect(event.currentTarget, lab.playerTR)
        }}
        onchange={(event) => {
          lab.commitPlayerTR()
          reflect(event.currentTarget, lab.playerTR, true)
        }}
      /><input
        type="range"
        aria-label="Player TR slider"
        min="0"
        max={PLAYER_TR_SLIDER_MAX}
        step="1"
        value={Math.min(lab.playerTR, PLAYER_TR_SLIDER_MAX)}
        oninput={(event) => lab.setPlayerTR(event.currentTarget.valueAsNumber)}
        onchange={lab.commitPlayerTR}
      /><span class="badge-match" data-testid="badge-match"
        >{lab.badgeMatch.kind === "exact" ? "matches " : ""}{badgeMatchText(lab.badgeMatch)}</span
      >
    </div>
    <span class="hint"
      >Badges are presets for the player TR: badges 1–8 give +10, 9–24 give +5, league wins give
      nothing (24 badges = TR 160). Type any TR in between or past 160; TR has no upper limit. It
      sets the level cap and world scaling, and it is the world progress notable trainers grow with.</span
    >
  </div>
  <div class="world-facts">
    <div>
      <span class="eyebrow">Player TR</span><strong data-testid="player-tr">{lab.playerTR}</strong>
    </div>
    <div>
      <span class="eyebrow">World progress</span><strong data-testid="world-progress"
        >{lab.worldProgress}</strong
      ><small>= player TR</small>
    </div>
    <div>
      <span class="eyebrow">Level cap</span><strong data-testid="level-cap">Lv. {lab.cap}</strong>
    </div>
    <div>
      <span class="eyebrow">Wild level</span><strong data-testid="wild-level"
        >Lv. {lab.world.wild}</strong
      ><small data-testid="wild-gap">{signed(lab.world.wild - lab.cap)} vs cap</small>
    </div>
    <div>
      <span class="eyebrow">Regular trainers</span><strong data-testid="regular-trainer-level"
        >Lv. {lab.world.regularTrainer}</strong
      ><small data-testid="regular-trainer-gap"
        >{signed(lab.world.regularTrainer - lab.cap)} vs cap</small
      >
    </div>
  </div>
</section>
