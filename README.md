# SVR Physical Containers, QuickLoot IE edition

Fork of SVR-Physical-Containers by danuapozdnyakov-boop
(https://github.com/danuapozdnyakov-boop/SVR-Physical-Containers).
This is a modified version, not the original.

## What this fork changes
- Physically opening a container shows QuickLoot IE's loot menu instead of
  the vanilla container menu.
- The menu follows the nearest open container, hides when you walk away,
  and comes back when you return.
- The normal activate button still opens the vanilla menu, so you can store
  items.
- Locked containers and lockpicking still use the original behavior.
- CMakeLists.txt: added `third-party/installed-headers` to CommonLibVR's
  include path, which a fresh build needed for `openvr.h` and `rapidcsv.h`.

## Requirements
- The original SVR Physical Containers mod (meshes and assets are not
  included here).
- QuickLoot IE (not QuickLoot EE) and HIGGS.
- If you use VR Lockpicking, turn off its option to open the container after
  unlocking, and reload the game after changing it.

## Credits
- Original mod and source: danuapozdnyakov-boop.
- QuickLoot IE: MissCorruption and contributors. `QuickLootAPI.h` is copied
  from their repository and stays under its MIT license.
- Programming for this fork was assisted by AI.

---

# SVRPhysicalContainers 0.2.13 Beta - source

Source matching the 0.2.13 Beta runtime archive. This repository is for code review and development; it is not an installable mod.
The plugin DLL for this fork is distributed separately on the mod page.

## Changes in 0.2.13
- Add an optional Lockpick on grab toggle via SkyUI VR and MCM Helper.
- Reduce reference scans to four per second in the same cell and log slow scans.

## Previous changes in 0.2.11
- Show inventory earlier when opening hinged parts or drawers.
- Start lockpicking through an intentional HIGGS grab or normal activation.

## Layout
- `SVRPhysicalContainers/`: plugin source, model profiles, supporting headers and policy/math tests.
- `third-party/`: bundled upstream code and dependency notices used by the source build.
- `HiggsInterface.h`: HIGGS mod interface.
- `CMakeLists.txt`: CMake build configuration.
- `release-manifest.json`: shipped runtime and mesh hashes.
- `COPYING.txt`, `EXCEPTIONS.md`: license terms and CommonLib exceptions.

## Build
Windows x64; MSVC with C++23 support and Windows SDK; CMake 3.24+.
Prepare a vcpkg x64-windows prefix containing DirectXTK and Xbyak (including their CMake config files).
The remaining bundled dependencies are in third-party/. HIGGS is required at runtime, not shipped as a DLL.

From an x64 Visual Studio developer shell:

    cmake -S . -B build -A x64 -DDEPS="C:/vcpkg/installed/x64-windows"
    cmake --build build --config Release

Adjust the dependency path for your machine. A clean-machine build of this release CMake setup has not been independently verified; 
Built successfully with VS 2022 and vcpkg DirectXTK and Xbyak; the installed-headers include path was needed for openvr.h and rapidcsv.h. 
The supplied DLL was built from the matching plugin source using the author's MSVC environment. Do not assume identical executable hashes across compiler versions.

## Scope and validation
Runtime: Skyrim VR 1.4.15 / SKSEVR. See README.txt and the source for requirements and limitations.
Automated checks cover the relevant mathematical/policy logic and VR runtime query; they do not prove all behavior in a headset or on other modlists.
Historical asset scripts may describe earlier generation stages. The release manifest identifies the actual shipped assets.
The plugin's own graphics compatibility generator has a separate repository.

## License and third-party assets
GPL-3.0-or-later, subject to the included dependency notices and CommonLib exceptions.
Bethesda mesh/texture rights remain separate from the code license. Third-party game/graphics mods and their DLLs are not relicensed by this repository.
