# Object models — Crash Bandicoot 2 and Warped

Read from Crash 2's `Gfx_DrawObjects` and its vertex readers and checked by drawing the title's models of both games from
the disc (2026-12-29). Files: crash-bandicoot-decomp `docs/notes/level-files.md`.

## Vertex frame

An item of a type 1 or 20 entry. Its first three halfwords are the origin.

| | Crash 2 | Crash 3 |
|---|---|---|
| vertex count | +0x08 | +0x10 |
| model's id | +0x10 | none, the animation names it |
| offset of the vertex data | +0x14 | +0x18, any alignment |
| units a vertex byte counts | 4 | 32 |

A vertex is three bytes, x, z, y, over the origin; x and y lose their lowest bit. When the model has an item 5 the bytes
are packed: a word per vertex says for x, y and z in turn (bits 6..8, 3..5, 0..2) how many bits less one the stream has,
taken from the top of little-endian words. Eight bits are the byte itself, fewer a signed difference from the vertex
before, over a constant (x bits 25..31 doubled, y bits 17..24, z bits 9..16, signed).

## Model (TGEO)

| item | what |
|---|---|
| 0 | x, y and z scale (0x1000 is 1), then the texture pages' ids |
| 1 | the strips |
| 2 | colours |
| 3 | texture records, 12 bytes: u0 v0, CLUT, u1 v1, texpage, u2 v2, u3 v3. The texpage's bits 10 up index item 0's pages; the CLUT is the page's own |
| 4 | animated textures: a first record, a mask, a phase and a speed |
| 5 | packing words, if packed |

The strips start with how many of the colours are copied to the kept table. Then, until a word of all ones:

- bit 31 set: a new strip; this word and the next two are its corners, this one's low bits the polygon's.
- nothing above bit 15: the last two corners' colours change (bits 9..15 for the older two, 2..8 for the newest; bits 0
  and 1 take them from the kept table), for the corner that comes next.
- otherwise: one corner more; with bit 30 the strip turns into a fan for it.

A corner: slot bits 16..23, taken from the slot with bit 26 and read and kept there without; colour bits 9..15, from the
kept table with bit 27. The polygon: texture record bits 0..7 less one (0 none), animated with bit 8, one side only with
bit 28, bit 29 which.
