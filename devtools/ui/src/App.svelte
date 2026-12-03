<script lang="ts">
  import { cubicOut } from "svelte/easing"
  import { fade } from "svelte/transition"
  import { onMount } from "svelte"

  import Cartographer from "./modules/cartographer/Cartographer.svelte"
  import Docs from "./modules/docs/Docs.svelte"
  import Metatiles from "./modules/metatiles/Metatiles.svelte"
  import TrainerBalance from "./modules/trainer-balance/TrainerBalance.svelte"
  import RoomBand from "./shell/RoomBand.svelte"
  import TopNav from "./shell/TopNav.svelte"
  import { roomById, roomFromHash, type RoomId } from "./shell/rooms.js"

  const fadeIn = { delay: 75, duration: 125, easing: cubicOut }

  /*
   * Rooms whose module has not been restyled yet. The shell draws their band
   * and keeps their old dark look; a restyled module draws its own RoomBand.
   * Flip a room to false in the same change that restyles its module.
   */
  const legacy: Record<RoomId, boolean> = {
    field: false,
    workbench: false,
    library: false,
    lab: false,
  }

  let activeRoom = $state<RoomId>("field")

  $effect(() => {
    document.documentElement.dataset.room = activeRoom
  })

  onMount(() => {
    const handleHashChange = (): void => {
      activeRoom = roomFromHash(window.location.hash)
    }

    handleHashChange()
    window.addEventListener("hashchange", handleHashChange)
    return () => {
      window.removeEventListener("hashchange", handleHashChange)
    }
  })
</script>

<svelte:head>
  <title>{roomById(activeRoom).label} · Wayfarer</title>
  <meta
    name="description"
    content="Source-driven Pokémon Wayfarer maps, metatiles, trainer balance, and product documentation."
  />
</svelte:head>

<TopNav active={activeRoom} />

{#key activeRoom}
  <div in:fade={fadeIn}>
    {#if legacy[activeRoom]}
      <RoomBand room={activeRoom} />
    {/if}
    <main class={legacy[activeRoom] ? "legacy-dark" : undefined}>
      {#if activeRoom === "field"}
        <Cartographer />
      {:else if activeRoom === "workbench"}
        <Metatiles />
      {:else if activeRoom === "lab"}
        <TrainerBalance />
      {:else}
        <Docs />
      {/if}
    </main>
  </div>
{/key}
