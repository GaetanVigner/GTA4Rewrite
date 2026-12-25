# Grand Theft Auto IV: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

225 of 237 imports run on `any360::sys`; 12 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| xam | 1 | 0 | 0 | 0 | 1 |
| video | 11 | 0 | 0 | 11 | 0 |

<details><summary>xam: 1 calls</summary>

`NetDll_XNetGetConnectStatus` (stub)

</details>

<details><summary>video: 11 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK audio (XAudio, XMA) | 459 | 36,974 | 2 | 0 | 457 |
| XDK D3D runtime | 531 | 28,656 | 93 | 0 | 438 |
| C runtime (CRT) | 299 | 20,645 | 12 | 0 | 287 |
| XDK Xbox Live and voice (XOnline, XHV) | 360 | 20,554 | 0 | 0 | 360 |
| XAPI (Win32 layer over the kernel and XAM) | 295 | 16,778 | 3 | 0 | 292 |
| zlib 1.2.3 | 23 | 4,366 | 0 | 0 | 23 |
| XDK D3DX and XGraphics (shader compiler) | 21 | 2,351 | 0 | 0 | 21 |
| library functions among the game code | 2 | 37 | 0 | 0 | 2 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Bink video | 130 | 16,592 |

## 5. Game code as portable C++

34,371 of 34,371 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| default.xex (the game) | 34,371 | 2,169,538 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- the picture: vertical column stripes and ghosted rectangles over the scene (reported to any360::gfx)
- frame rate: about 22 FPS while driving (4,700 draws a frame)

## Known problems

- on Any360 0.1.941: the story opens and Niko drives Roman's taxi in Liberty City; regenerated on the shared ReXGlue SDK (its in-place vpkuwus fix: the physics broadphase let the car fall through the dock), the cache partition mounts (cache: holds the copied .img archives)
