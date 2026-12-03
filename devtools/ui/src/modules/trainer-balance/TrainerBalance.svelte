<script lang="ts">
  import "./lab.css"

  import { onMount } from "svelte"

  import { BalanceLab } from "./lab.svelte.js"
  import LabHeader from "./parts/LabHeader.svelte"
  import LabNav from "./parts/LabNav.svelte"
  import ModelNote from "./parts/ModelNote.svelte"
  import ScalerSettings from "./parts/ScalerSettings.svelte"
  import SummaryStrip from "./parts/SummaryStrip.svelte"
  import WorldPanel from "./parts/WorldPanel.svelte"
  import { labHash, parseLabHash } from "./routes.js"
  import CheckpointsSection from "./sections/CheckpointsSection.svelte"
  import GymLadderSection from "./sections/GymLadderSection.svelte"
  import LeagueSection from "./sections/LeagueSection.svelte"
  import TrainersSection from "./sections/TrainersSection.svelte"

  const lab = new BalanceLab()
  let section = $state(parseLabHash(window.location.hash).section)
  /** Set once the stored experiment and the hash's trainer are applied; the hash follows after. */
  let routed = $state(false)

  /** Writes the open section and the selected trainer to the hash without a history entry. */
  const writeHash = (hash: string): void => {
    if (window.location.hash !== hash) history.replaceState(history.state, "", hash)
  }

  /**
   * Opens the hash's section and selects the trainer it names, if it names a known one, then
   * rewrites the hash to what is shown (an unknown section or trainer drops out).
   */
  const followHash = (): void => {
    const route = parseLabHash(window.location.hash)
    section = route.section
    if (route.trainerId && route.trainerId !== lab.selectedId) lab.select(route.trainerId)
    writeHash(labHash(section, lab.selectedId))
  }

  onMount(() => {
    lab.load()
    followHash()
    routed = true
    window.addEventListener("hashchange", followHash)
    return () => window.removeEventListener("hashchange", followHash)
  })

  // Selecting a trainer (or importing an experiment) moves the hash along.
  $effect(() => {
    const hash = labHash(section, lab.selectedId)
    if (routed) writeHash(hash)
  })
</script>

<section class="balance-lab" aria-label="Trainer balance explorer">
  <LabHeader {lab} />
  <WorldPanel {lab} />
  <ModelNote />

  {#if lab.error}<div role="alert" class="message error">{lab.error}</div>{/if}
  {#if lab.notice}<div role="status" class="message">{lab.notice}</div>{/if}

  <SummaryStrip {lab} />
  <LabNav {section} trainerId={lab.selectedId} />

  {#if section === "checkpoints"}
    <CheckpointsSection {lab} />
  {:else if section === "gym-ladder"}
    <GymLadderSection {lab} />
  {:else if section === "league"}
    <LeagueSection {lab} />
  {:else}
    <TrainersSection {lab} />
  {/if}

  <ScalerSettings {lab} />
</section>
