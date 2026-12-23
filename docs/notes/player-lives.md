# The player's lives — Crash Bandicoot 2 (`SCUS_941.54`)

GOOL global 24 (0x8006CBD0) keeps the lives between levels, in 1/256. A level's play does not use it: `WillC`, the player's
script, copies it into its own `field-1` when the player spawns and writes it back when the level ends, and the counter
on screen follows `field-1`. The word 0x8005F38C holds the player's object; 0xC of the object is the script's entry, whose code
item starts at the pointer 0x14 and ends at the pointer 0x18.

## Where a death takes one

The five words below are in every one of the disc's 31 `WillC` variants, once each, at a different place in each.

| word | instruction |
|---|---|
| `0x1C300841` | `read-reg-indir self 0 16640`: push `field-1` |
| `0x3427C003` | `beqz` 3 on: none left, so scene 0x20 is asked for, the game over |
| `0x009FFE41` | `add -256 field-1`: the count less one |
| `0x11E1FE41` | store it in `field-1` |

Found in the files with `tools/scripts/gool_lisp.py` of crash-bandicoot-decomp; tested in the running game by
changing the second and third word (psx-crash `game/gool/spare_life.cpp`).
