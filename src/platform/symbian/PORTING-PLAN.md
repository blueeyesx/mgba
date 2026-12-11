# Symbian porting plan (S60 3rd Edition)

This document records the implementation boundary for the native Symbian port. It is not a claim that the emulator core or SIS packages already build.

## Targets

- S60 3rd Edition FP1: Nokia N95 8GB, Symbian OS 9.2.
- S60 3rd Edition FP2: Nokia E72, Symbian OS 9.3.
- GCCE 3.4.3 from the selected symbian-s60v3-toolchain.
- Native Avkon application; no Qt or SDL runtime dependency.

## Build-system findings

The upstream top-level CMake project defaults to desktop frontends and desktop dependencies. Its `CMAKE_SYSTEM_NAME=Generic` path disables frontends, selects static libraries, and sets `MINIMAL_CORE`, but it is not by itself a complete Symbian toolchain port. In particular, the upstream platform selection only supplies Windows and POSIX OS source sets; Symbian needs its own OS implementation and build metadata.

The GBA and GB source manifests are separate. GBA pulls in the shared GB audio implementation. The core API exposes video-buffer callbacks, audio-buffer access, frame execution, ROM loading, save-state serialization, key input, and cheat-device access. These are the seams the native frontend should use.

## Proposed layers

1. **Core compile layer**
   - Compile the original C core and required utility sources with GCCE.
   - Keep both GBA and GB cores enabled.
   - Start with software video renderers; do not require desktop OpenGL.
   - Avoid enabling optional desktop integrations (Qt, SDL, FFmpeg, Discord RPC, SQLite, Lua, external ZIP libraries) unless a Symbian-compatible implementation is added.
   - Resolve compiler/library incompatibilities explicitly; do not silently remove core functionality.

2. **Symbian platform layer**
   - Add Symbian-specific OS source selection and compatibility headers for filesystem, memory mapping, time, and synchronization.
   - Use Symbian file APIs / RFile-backed VFile implementation rather than assuming POSIX `open`, `mmap`, `pthread`, or `dirent`.
   - Keep file paths drive-aware (C:, E:, and removable media where available).

3. **Native Avkon frontend**
   - Avkon application/view and ROM browser.
   - Software framebuffer copied into a Symbian bitmap; configurable 3:2 and 4:3 presentation and 1x, 1.3x, 2x, 2.5x, and 3x scaling.
   - Physical key mapping, including E72 QWERTY scan codes and configurable controls.
   - Native audio output backend using the SDK audio APIs available to each target.

4. **Packaging**
   - Separate FP1 and FP2 MMP/PKG targets and SIS outputs.
   - Verify each package on its matching SDK/emulator and, ultimately, physical hardware.
   - Do not treat a successful compiler smoke test as an emulator build or SIS validation.

## Current implementation status

- Present: scale helper, toolchain smoke-test workflow, minimal native smoke-test executable, and this plan.
- Not yet present: Symbian OS compatibility layer, mGBA core object/library build, Avkon frontend, audio backend, ROM browser, save-state/cheat UI, or SIS packaging.
- The smoke-test workflow must be run before the toolchain itself can be considered validated in CI.

## Next engineering gate

Before writing the Avkon UI, get a small but representative subset of the original core and utility sources compiling with GCCE for both FP1 and FP2. Use the resulting compiler errors to drive compatibility work. Then expand to the complete GBA/GB core and add runtime tests for frame execution, video output, audio samples, ROM loading, save states, and cheats.
