<script lang="ts">
  import { cubicOut } from "svelte/easing"
  import { fade } from "svelte/transition"
  import { onMount } from "svelte"

  import Cartographer from "./modules/cartographer/Cartographer.svelte"
  import Docs from "./modules/docs/Docs.svelte"
  import Metatiles from "./modules/metatiles/Metatiles.svelte"
  import TrainerBalance from "./modules/trainer-balance/TrainerBalance.svelte"
  import TopNav from "./shell/TopNav.svelte"
  import { roomById, roomFromHash, type RoomId } from "./shell/rooms.js"

  const fadeIn = { delay: 75, duration: 125, easing: cubicOut }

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
    <main>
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
