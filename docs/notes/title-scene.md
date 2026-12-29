# The title's scene — Crash Bandicoot 2

Measured in RAM taken while the title (scene 0x3C) stood with its logo in place (2026-12-29): the drawn buffer's object queue,
each packet's matrices by running `Gfx_DrawObjects` over that RAM up to the draw step. Models: `models.md`.

H 491 (0x80060884); the axis at column 256, line 108 of the 216 shown. Every part of the logo has one place: view position
(0, 36, 2400), rows (1.050, 0, 0), (0, 0.129, 0.642), (0, -0.978, 0.217) over the model's scale. The slot an object is linked
at is its depth's, nearer by the object's word +0x118:

| part | model | animation, frame | +0x118 |
|---|---|---|---|
| the metal plate | `PL1YG` | `PL2YV`, 40 | -140 |
| its hole | `HO1YG` | `HO1YV`, 40 | -130 |
| the moon | `MO1YG` | `MO1YV`, 36 | -120 |
| CRASH | `TC1YG` | `TC2YV`, 20 | -100 |
| the 2 | `TW1YG` | `TW1YV`, 40 | -90 |
| CORTEX STRIKES BACK | `CS3YG` | `CS3YV`, 0 | -80 |
| BANDICOOT | `BA5YG` | `BA5YV`, 0 | 100 |

The nebula is a flat sheet, `NE1YG` in `NE1YV` frame 0, turning slowly about the view's axis. Its place step (0x80044558) puts
it at the object's x and -y at depth H, so its units are screen pixels; +0x118 is -2048. The frames above are items of the
animation's entry. The stars are lines, not a model.
