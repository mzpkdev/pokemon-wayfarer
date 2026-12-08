# Hoenn berry trees

Implemented: Yes

## Intent

Hoenn's berry trees grow in patches of soft soil, as they did in Emerald. The
berry tree pictures Wayfarer inherits from Heart & Soul show only the fruit,
because in Kanto and Johto they sit on a tree that is part of the map. Hoenn's
soil has no such tree, so its berries looked like fruit lying on bare dirt. Each
Hoenn tree now shows a whole plant again.

## Design

- A berry tree standing on soft soil shows Emerald's plant for its berry: a
  sprout, a taller plant, flowers, then the plant with ripe berries. Each berry
  has its own plant and colours.
- A berry tree standing on a map tree, as every Kanto tree does, keeps the
  fruit drawn over that tree.
- Picking, the daily regrowth and the number of berries are unchanged.

## Boundaries

- No new trees, no planting and no map edits. Hoenn's soil patches that start
  empty stay empty.
- Johto has no berry trees; see [Johto Apricorns](johto-apricorns.md).
