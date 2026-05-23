# gcore

<p>
  <img src="assets/logo.svg" alt="gcore logo" width="96" height="96">
</p>

`gcore` is a small C++20 base library for the g-libraries. It contains only
boring shared pieces that multiple libraries need: stable handles, FNV hashing,
tiny diagnostics, and small math structs.

`gcore` is not an engine framework or a utility grab bag. It does not own
filesystem policy, logging, SDL, ImGui, Lua, rendering, or game state.

## Target

- `gcore::gcore`: hash helpers, diagnostics, small math, and handle pools.

## Add To A Project

The intended integration path is vendored source with CMake `add_subdirectory`.

```text
third_party/
  gcore/
```

```cmake
set(GCORE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GCORE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/gcore)

target_link_libraries(my_game PRIVATE gcore::gcore)
```

## Basic Use

```cpp
gcore::HandlePool<MyObject> pool(256);
std::optional<gcore::Handle> handle = pool.create(MyObject{});

std::uint64_t id = gcore::hash_text("player.run");
```

## Build

```sh
./scripts/build.sh
```

## Run Demo

```sh
./scripts/run.sh
```

See [docs/spec.md](docs/spec.md) for the responsibility boundary.
