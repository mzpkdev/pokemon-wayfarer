# Berry and Apricorn tree looks

Implemented: No

## Intent

Berry trees should look and behave the same in every region, so a player who
learns them in one region knows them everywhere. Apricorn trees should look
like what they are: a tree carrying an Apricorn of its colour, which is gone
once picked.

Today Hoenn's berry trees are Emerald's whole plants on soft soil, while
Kanto's are Heart & Soul's fruit drawn over a tree that is part of the map.
Every Apricorn tree is the same small green tree, whatever its colour and
whether or not it has been picked.

## Design

### Berry trees

- Every berry tree, in every region, is one of Emerald's plants. Right after
  picking it is a sprout; a few minutes of game time later it is the ripe plant
  again. Each berry has its own plant and colours, as in Hoenn.
- Kanto's berry trees no longer stand on a map tree. The ground under them
  matches what surrounds it, so the plant is the only tree there. Seen from the
  next map across a border, the spot is plain ground; the plant appears once the
  player crosses, as every character and object does.
- The rules stay as they are everywhere: picking a tree gives its berries, and
  the same berry grows back on its own. Nothing is planted, watered or tended.
- One switch decides whether berries can be planted. It is off. When it is
  turned on, every empty berry spot in every region can be planted with a berry
  from the BAG, by talking to it or by using the berry while facing it, and an
  empty spot on grass shows a small mound of soil. Today the only empty spots
  are Hoenn's eight patches that start bare; they say "These BERRIES aren't
  ripe yet." and cannot be planted.
- With the switch off, using a berry from the BAG while facing an empty spot
  no longer uses up the berry for nothing.
- Every berry tree has a state of its own. Today Route 1's and one of Fuchsia
  City's trees share theirs with Route 118's two Sitrus trees, and Route 8's
  with Route 4's, so picking one empties the other. They are separated, keeping
  the berry each grows.

### Apricorn trees

- An Apricorn tree is the tree already drawn into Johto's map with its Apricorn
  on top, in that Apricorn's colour: Red, Blue, Yellow, Green, Pink, White or
  Black.
- Once picked, the tree shows no Apricorn. When a new one grows at the daily
  reset, it appears on the tree at once, even if the player is standing there.
- Picking, the one Apricorn a day and Kurt's ball shop are unchanged.

## Boundaries

- No berry tree is added, moved or removed, and no Apricorn tree either.
- Apricorns cannot be planted, with or without the planting switch.
- Berry growth time, yields and regrowth are unchanged.
- Watering is unchanged: the Wailmer Pail works on a growing berry as it does
  today.
- Turning the planting switch on is a separate decision; this work only builds
  it, off.

## Presentation

- Berry plants use Emerald's pictures and palettes.
- Each Apricorn is a small round fruit in its own colour, drawn where Heart &
  Soul draws berry fruit on the same map trees.

## References

- [Hoenn berry trees](../../prds/hoenn-berry-trees.md)
- [Johto Apricorns](../../prds/johto-apricorns.md)
