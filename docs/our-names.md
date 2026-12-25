# Our names (`SCUS_941.54`)

The symbol map (`config/symbol_addrs.txt`) and the C use one set of names: upstream's, with the additions below. The
psx-crash port reads its guest addresses from the map at build time (`config/images.toml`), so a name corrected here
reaches the port with its next build.

`tools/rename.py` names a placeholder (`func_`, `D_`) in the map and the C together and keeps the name only when the
retail SHA-1 holds. The evidence stands beside each such name in the map; the world renderer's routines (`Gfx_World*`)
are in `docs/notes/world-renderer.md`.

## Names given on 2026-12-23 and 25

| address | name | basis |
|---|---|---|
| `0x80041D14` | `Gfx_ObjectBoxTest` | the test the object drawers call with `jalr $t8`: whether one of a model's eight box corners is on the screen (docs/notes/screen-culls.md) |
| `0x8005F4AC` | `g_WaveHeights` | the wave mode's sixteen heights: func_8002FB84 steps them each unpaused tick between Gfx_UpdateView and the world and stores their magnitudes at scratchpad 0x100, which the wave projectors read |
| `0x80011E90` | `Sys_AfterFrame` | empty (jr ra): Sys_MainLoop calls it after Gfx_EndFrame, the last call of each pass |
| `0x8005F3EC` | `g_LevelId` | the running level: Nsf_OpenLevel stores its level argument here, and the C compares it with single levels (0x28 for the PAL picture, 2 for the warp room) |
| `0x8006CD7C` | `g_SpawnIndex` | the spawn point the level starts the player at: func_8001F9C4 clamps it to the spawn count, func_80019098 reads its row of g_LevelHeader (docs/notes/spawn-index.md) |
| `0x80062A6C` | `g_StreakScroll` | the streaks' scroll: func_80020A24 takes it from 0x80062A74 each unpaused tick, where property 0x1B5's velocity steps it (docs/notes/frame-loop.md) |
| `0x8005B99B` | `g_CameraCutGo` | nonzero lets Cam_PreparedCut put the camera on its prepared path in that tick (docs/notes/camera-cuts.md) |
| `0x80069718` | `g_LevelProgress` | 0x200 bytes a save slot holds at 0x60: Sys_ResetGameInfo clears them, func_8002F228 and func_8002F34C read a nibble per level entity |
| `0x8005C6D0` | `g_LightStrips` | the strips the light walk draws its 45 grid points in: grid indices, a set top bit starts a strip, -1 ends the list |
| `0x8005C724` | `g_WorldDepthShifts` | 32 shift counts by depth, which Gfx_DrawWorlds copies to the scratchpad at 0xD0 |
| `0x8001A4A4` | `Obj_FetchPose` | stores the object's two vertex frames for its animation and frame index in the block at 0x8 (docs/notes/frame-loop.md, Animation) |
| `0x80043658` | `Gfx_MorphOpenStreams` | opens a morph packet's vertex and colour streams under its model's control stream; five draw steps call it after their prepare call (docs/notes/frame-loop.md, Animation) |
| `0x80022E74` | `Cam_PreparedCut` | Cam_Update's mode 7: with g_CameraCutGo set, the camera goes to the prepared path in one tick (docs/notes/camera-cuts.md) |
| `0x80022F58` | `Cam_ZoneWalk` | Cam_Update's mode 9: walks to the zone the player is in and places the camera there (docs/notes/camera-cuts.md) |

## Names added for the port

Library and front-end words no C here refers to yet.

| names | basis |
|---|---|
| `LibcdInit*` | the words `CD_init` clears: callbacks, status, result, last and pending command, sync status |
| `g_GpuStatReg`, `g_GpuDma2MadrReg`, `g_GpuDma2ChcrReg`, `g_GpuDpcrReg` | the hardware register each word points to (0x1F801814, 0x1F8010A0, 0x1F8010A8, 0x1F8010F0) |
| `GpuWatchdog*` | the words and texts `set_alarm` and `get_alarm` use: deadline, poll count, queue ends, last callback |
| `VsyncQueryCounter` | the count `VSync(-1)` returns |
| `PadBuffersSlot1Buffer` | the second pad's BIOS buffer, beside `g_Pads` |
| `Sys_BeforeDrawObjects` | empty; `Sys_MainLoop` calls it before `Gfx_DrawObjects` |
