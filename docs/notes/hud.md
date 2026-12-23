# The HUD's objects — Crash Bandicoot 2 (`SCUS_941.54`)

Read from the disc's GOOL entries with crash-bandicoot-decomp's `tools/scripts/gool_lisp.py` (opcodes 47 to 70 mapped to
Crash 1's). A HUD object has 6, 13 or 14 in its projection byte (+0x120): its position (+0x60) is in screen pixels from the
centre of the picture (24.8, y up; the 4:3 picture is 512 across).

| entry | subtype | what | x |
|---|---|---|---|
| `DispC` (0x4E938CCD) | 0 (and 27) | lives | 130 |
| | 1 | fruit | -200 |
| | 22 | broken crates | -40 to -82 by its digits |
| | 13, 14, 15 | crystals, gems, the crate count in the bottom row; the bonus round's fruit, lives and crates | -200, 170, -20 |
| | 10 | the digits of its creator | from the creator's |
| | 11 | bonus tokens | -40, 0, 40 |
| | 25 | a countdown | 100 |
| | 4, 18 to 21 | pause and menu texts | |
| `BosBC` (0x4AC392CD) | 0 | a boss's health bar | -220 |
| | 1, 2 | its pieces, placed from the creator | |
| `FruiC` (0x52DBC94D) | state 13 | a pickup flying to its counter, its `creator` | target at +0x90 |

`Gfx_DrawObjects` calls `func_80043074` first for each queued node (returning to +0xDC), with the node in `$sp` and the
primitive cursor in the scratchpad at 0x1F800014, so the cursor there bounds each object's packets. `Gfx_QueueObject`
draws a text itself, from the frame's cursor (+0x8).
