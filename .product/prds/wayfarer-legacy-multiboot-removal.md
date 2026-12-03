# Wayfarer without legacy multiboot

Implemented: Yes

Specification: [Wayfarer legacy multiboot](../specs/wayfarer-legacy-multiboot-removal.md)

## Intent

The Wayfarer ROM has none of three hardware-specific multiboot features that do
not serve its core GBA experience: the Pokemon Colosseum/GameCube client, the
Ruby and Sapphire Berry Glitch Fix transmitter, and the e-Reader transfer
program. The three payloads would occupy 191,700 bytes before any related code
and graphics are counted; leaving them out gives the combined-region build more
room under the 32 MiB ROM limit.

This is a Wayfarer product decision. The payload files stay in the source
repository, and standalone Emerald, FireRed, LeafGreen, and HNS builds keep
their original hardware compatibility.

## Design

Wayfarer includes and offers none of these features:

| Feature | Embedded payload | Wayfarer user impact |
| --- | ---: | --- |
| Pokemon Colosseum/GameCube client | 163,840 bytes | A GameCube cannot start the client from Wayfarer's copyright screen. |
| Ruby/Sapphire Berry Glitch Fix | 15,348 bytes | The title-screen button chord does nothing. |
| e-Reader transfer program | 12,512 bytes | Wayfarer cannot send the program to an e-Reader or import Trainer Hill cards through it. |

The features are absent from the Wayfarer ROM and from every Wayfarer
user-facing route: no empty menu item, unexplained communication error, or
screen that cannot complete. The copyright, title, and main-menu flows continue
normally when the related hardware or button chord is present.

Standalone source builds keep all three features. Each feature has its own
build-time capability flag, defaults to enabled for the standalone products that
support it, and may be disabled independently. Wayfarer forces all three
capabilities off, so a local build option cannot silently produce a ROM that
conflicts with the Wayfarer product definition.

With no e-Reader transfer route, Wayfarer has no e-Reader Trainer Hill card
import. It ignores e-Reader Trainer Hill data and uses the built-in Trainer
Hill content. The separate saved visiting-trainer format and its Mystery Gift
command remain available wherever non-e-Reader paths support them.

## Boundaries

- Ordinary GBA cable trading and battling remain available.
- Existing GBA Wireless Adapter trading, battling, and Union Room behavior
  remain available.
- Wireless Mystery Gift remains available wherever the current Wayfarer build
  supports it. The shared Mystery Gift screen and link callback are not part
  of the e-Reader removal.
- Cable Club rooms named "Colosseum" are ordinary GBA battle rooms. They are
  not the Pokemon Colosseum/GameCube client and must remain.
- Trainer Hill remains playable with its built-in challenge data.
- Mystery Gift cards, ordinary event scripts, the Enigma Berry item behavior,
  and battle code are present even where a symbol name mentions e-Reader.
- The three binary payload files are in the repository for standalone builds.
  Wayfarer excludes them at compile and link time.
- The title screen, main menu, link rooms, battle facilities, and save format
  have only the fallbacks needed to make the absent routes unreachable and
  safe.

## Compatibility

Wayfarer is not compatible with Pokemon Colosseum and Pokemon
XD workflows that depend on the embedded GameCube client, with sending the
official Berry Glitch Fix to Ruby or Sapphire, and with e-Reader card transfer.
A user who needs those archival hardware paths must use a compatible
standalone build.

A save that contains transferred Trainer Hill data loads if its surrounding
save format is accepted, but Wayfarer does not expose that data. A separately
stored, valid visiting-trainer record keeps its behavior. Ordinary party,
inventory, story, Trainer Hill, trading, battling, and Mystery Gift state is
never cleared as a side effect.

## Constraints

The raw payload saving is 191,700 bytes, or `0x2ECD4` bytes. The linked
Wayfarer ROM is at least that much smaller than an otherwise identical build
that enables the three payloads; omitting feature-specific code and graphics
saves more. Alignment may change where the final linked address lands, so the
size report and `__rom_end` are the authorities for the size.

The omission does not rely on linker garbage collection. Wayfarer's
compile-time configuration keeps the payload definitions and their entry
points from being built as active features.

## Acceptance criteria

1. Normal and release Wayfarer builds succeed with all three capabilities
   forced off.
2. The Wayfarer map and symbol outputs contain none of the three payload
   start/end symbol pairs and no live route to their transmit or execute code.
3. The Wayfarer `__rom_end` is at least 191,700 bytes lower than that of an
   otherwise identical payload-enabled build, and the ROM is within the active
   Wayfarer size ceiling.
4. Copyright-screen startup, title-screen input, save loading, and the main
   menu work without the removed hardware paths.
5. The Berry update chord does not enter a hidden or incomplete screen, and
   GameCube link activity cannot divert Wayfarer startup.
6. No e-Reader option is shown. Stale Trainer Hill transfer data cannot replace
   built-in challenges, and invalid visiting-trainer data cannot open a room
   or start a battle.
7. Ordinary cable and wireless trading and battling still work, including the
   Cable Club battle rooms whose names contain "Colosseum".
8. Wireless Mystery Gift still reaches its existing supported receive and send
   flows and returns safely to the main menu.
9. Standalone builds compile with their default compatibility settings and
   with each legacy capability disabled independently.

## References

- [Wayfarer runtime foundation specification](../specs/wayfarer-runtime-foundation.md)
- [Wayfarer legacy multiboot specification](../specs/wayfarer-legacy-multiboot-removal.md)
