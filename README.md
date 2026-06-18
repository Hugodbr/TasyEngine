# ECStasy

A C++ game engine built around an Entity Component System (ECS) architecture.

**Rendering** · Ogre3D &nbsp;|&nbsp; **Physics** · PhysX &nbsp;|&nbsp; **Input** · SDL3 &nbsp;|&nbsp; **Scripting** · Lua (sol3)

---

## Prerequisites

- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload
- [CMake 4.x](https://cmake.org/download/) stable (not a release candidate)
- [Git](https://git-scm.com/)
- [Python 3](https://www.python.org/) (required by PhysX)

---

## How to compile

### Option A — Visual Studio (recommended)

Run `tasy_engine.bat` from the root of the repository. It builds the engine in both Debug and Release, then opens the Visual Studio solution automatically.

Press **F5** to build and run.

### Option B — Command line

**Debug:**
```bat
build_debug_x64.bat
```

**Release:**
```bat
build_release_x64.bat
```

### Option C — CMake directly

```bat
cmake --preset msvc-x64
cmake --build --preset msvc-x64
```

> The first configure takes a long time as it downloads and builds all dependencies (Ogre3D, PhysX, SDL3, Lua).

---

## AddressSanitizer

Debug builds are instrumented with [AddressSanitizer](https://learn.microsoft.com/en-us/cpp/sanitizers/asan) automatically (catches heap/stack buffer overflows, use-after-free, and similar memory errors). Release builds are never instrumented. This applies to the engine's own modules; whether the consuming game DLL is also instrumented is controlled by that project's own `ENABLE_ASAN` option.

> MSVC's AddressSanitizer does not support leak detection on Windows — it only catches memory *errors*, not "this allocation was never freed."

---

## Where are the binary files generated

| Configuration | Path |
|---|---|
| Debug | `bin/x64/Debug/` |
| Release | `bin/x64/Release/` |

The engine executable is `tasy_engine.exe` in Release and `tasy_engine_d.exe` in Debug. At runtime it loads `game_plugin.dll` (or `game_plugin_d.dll` in Debug) from the same directory.

---

## Project structure

```
src/
  tasy_engine/        # Engine executable and core API
  tasy_rendering/     # Rendering module (Ogre3D)
  tasy_physics/       # Physics module (PhysX)
  tasy_input/         # Input module (SDL3)
  tasy_audio/         # Audio module
  tasy_scripting/     # Lua scripting (sol3)
  tasy_ecs/           # Entity Component module
  tasy_component/     # Built-in components
  tasy_utility/       # Math and utility
  tasy_compile_options/ # Shared compiler flags (C++20, warnings)
```
