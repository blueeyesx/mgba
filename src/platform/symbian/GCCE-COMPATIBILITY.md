# GCCE 3.4.3 compatibility audit

This is a source-level audit of the selected mGBA revision for the
`manojanasuri16/symbian-s60v3-toolchain` compiler (GCCE 3.4.3). It is not a
successful compiler test. Each item must be confirmed against the actual FP1
and FP2 SDK toolchain before being treated as resolved.

## Confirmed source-level risks

### 1. POSIX headers are assumed by the common header

`include/mgba-util/common.h` includes the standard C headers and, outside
Windows builds, also includes:

- `<strings.h>`
- `<unistd.h>`
- `<sys/time.h>`

A Symbian build must first confirm that the selected GCCE/GnuPoc sysroot
provides these headers and compatible functions. If it does not, introduce a
narrow Symbian compatibility header or platform implementation; do not
globally redefine unrelated POSIX APIs.

### 2. C11 static assertions

The common header defines `static_assert` as `_Static_assert` for C builds
when no definition is present. GCCE 3.4.3 predates C11, so this spelling cannot
be assumed to compile. The port should provide a compiler-compatible
compile-time assertion macro (for example, a typedef-based assertion) behind
a narrowly scoped compiler/version guard.

### 3. Atomic builtins

The common header enables GCC `__atomic_*` builtins only for LLVM or GCC
versions newer than GCC 4.6. GCCE 3.4.3 therefore takes the fallback macros,
which are ordinary non-atomic assignments/operations. This may be adequate
only for code paths proven to run on one thread. It is not a safe substitute
for synchronization in threaded audio, video, or core execution paths.
Threading must be audited and implemented with Symbian primitives where
required.

### 4. POSIX OS implementation is not a Symbian backend

The upstream source selection has POSIX and Windows implementations, but no
Symbian OS implementation in this repository revision. The port needs
Symbian-specific implementations for the OS services actually referenced by
the core (time, threads/locks, file access, and memory mapping if used).
Do not select the POSIX source set and assume it is ABI-compatible.

## Core source manifests inspected

The upstream GBA source manifest includes the GBA board, BIOS/HLE BIOS,
cartridge devices, cheats, input, DMA, memory, serialization, timers, SIO,
and software renderers. It also lists an OpenGL renderer, which must not be
selected for the initial software-framebuffer Symbian frontend.

The GB source manifest separately includes the GB board, audio, cheats,
memory-bank controllers, serialization, timers, SIO, and software renderer.
GBA also compiles the shared GB audio implementation.

The shared core manifest includes core execution, input, serialization,
timing, synchronization, threading, and related caches. The utility manifest
includes the VFS, buffers, hashes, configuration, audio buffers/resampling,
image handling, and patch support. These manifests are the basis for a
staged source build; they are not all automatically suitable for GCCE.

## Recommended compile-probe order

1. Compile a translation unit that includes `mgba-util/common.h`.
2. Compile a small utility source with minimal dependencies (then add VFS).
3. Compile shared core interfaces and a small core source.
4. Compile GBA software-renderer and board sources.
5. Compile GB sources and shared GB audio.
6. Link the static core and resolve all missing OS/VFS/thread symbols.

For every stage, run independently under `env-fp1.sh` and `env.sh`. Keep
compiler logs as CI artifacts. Do not disable cheats, save states, BIOS support,
or either emulation core merely to make the build pass; first identify whether
the issue is a compiler incompatibility, missing OS service, or optional
frontend integration.

## Current status

- Source manifests and the common header have been inspected.
- The workflow now preserves separate FP1 and FP2 compiler logs and uploads them even when a compile step fails.
- No GCCE compile result is available yet; the workflow has not been run.
- No Symbian compatibility implementation or complete core library is
  claimed by this audit.
