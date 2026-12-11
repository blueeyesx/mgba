# Symbian port bootstrap

This directory contains a deliberately small native Symbian executable used
to validate the external GCCE toolchain before attempting to compile mGBA.

## Supported SDK configurations

- S60 3.1 / Symbian OS 9.2 (FP1): Nokia N95 8GB.
- S60 3.2 / Symbian OS 9.3 (FP2): Nokia E72.

Toolchain: https://github.com/manojanasuri16/symbian-s60v3-toolchain

## CI

Run **Actions → Symbian toolchain smoke test → Run workflow**. The workflow
installs the toolchain, then builds this native executable separately against
each SDK with `bldmake` and `abld build gcce urel`.

The output is an ARM native EXE smoke-test artifact, not an SIS installer and
not an mGBA build. The external toolchain's documented packaging path is
focused on PyS60 extension modules; native mGBA SIS packaging remains a
separate task.

## Porting status

The smoke test proves only that the compiler, SDK headers, import libraries,
and Symbian build tools can produce a native executable. It does not prove
that the mGBA core compiles on GCCE 3.4.3. The core port still needs a
Symbian-compatible C runtime/VFS layer, threading and synchronization
adaptation, and a native Avkon frontend. Optional desktop frontends and
desktop-only dependencies must stay out of the phone build, while GBA/GB
emulation functionality in the core is retained wherever the platform permits.
