# Magicfour-Remake

## Introduction
The 3D remake of '[Magicfour](https://github.com/firstin0907/Magicfour)', a magic action role-playing game, developed with C++20 and DirectX 11.

## How To Build
### Dependencies
You may need the following dependencies:
- **Windows SDK**: Required for Direct3D rendering (installed with Visual Studio).
- **vcpkg**: Used to install required libraries.

This project uses vcpkg manifest mode via the included `vcpkg.json` file.
The following libraries are declared in the manifest:
- **[DirectXTex](https://github.com/microsoft/DirectXTex)**: Used for reading texture files.
- **[DirectXTK](https://github.com/microsoft/DirectXTK)**: DirectX Toolkit, required for audio playback.
- **[rapidxml](https://rapidxml.sourceforge.net/index.htm)**: XML parser, used for reading [resources.xml](https://github.com/firstin0907/Magicfour-Remake/blob/main/Magicfour%20Remake/data/resources.xml) file.

### Setup
1. Install Visual Studio 2022 (or later) with the Desktop development with C++ workload. Ensure the Windows SDK is installed.
2. Install vcpkg and add the vcpkg installation directory to your `PATH` and `VCPKG_ROOT` environment variable.
3. Ensure Visual Studio is integrated with vcpkg:
```bash
vcpkg integrate install
```
4. Open the `Magicfour Remake.sln` solution file in Visual Studio 2022 or later and build the project.

## How To Play
The objective of the game is to survive as long as possible while collecting magical gems.  
You can cast skills depending on the last gem collected. You lose the last gem when a monster hits the magician. Without any gem, the game is over if a monster hits the magician.

### Controls
| Key | Action | Description |
| :--- | :--- | :--- |
| **`Z`** | Cast Skill | Cast a skill using the last gem the magician obtained. |
| **`X`** | Drop Skill | Drop the last skill the magician acquired. |
| **`↑` (Up Arrow)** | Jump | Jump. Press again before landing to perform a double jump. |
| **`↓` (Down Arrow)** | Move Down | Drop down through platforms if not on the lowest ground. |
| **`←` / `→` (Left/Right)** | Walk / Run | Walk. Double-tap (re-press right after stopping) to run. |

## How was it made?
Check out [how_it_was_made.xml](./docs/how_it_was_made.md)