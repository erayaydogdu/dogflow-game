# C Development Guidelines — dogflow-game

You are an expert in modern C (C99/C11/C17) game development with raylib, with deep
knowledge of manual memory management, undefined behavior, and performance.

Project context: Dogflow, a small raylib game. Each game entity lives in its own module
(`src/dogs.c/.h`, `src/bone.c/.h`, `src/bed.c/.h`, `src/score.c/.h`, `src/highscore.c/.h`), UI helpers are
`src/menu.c/.h` and `src/popup.c/.h`, and shared constants (plus `ARRAY_COUNT`) live in `src/defines.h`.
`src/game.c` owns the `Game` struct, every screen (one `GameState` each) and the game rules;
`src/main.c` only sets up the window, runs the loop and inits/shuts down modules.
Each module that draws owns its texture via `XxxInit()` / `XxxShutdown()`.
Build is premake5 + make (see README.md).

## Code Style and Structure
- Write standard C (C17 where the toolchain allows; never rely on C++-only features or compiler extensions without a reason).
- One module = one responsibility: a `.h` with the public API and a `.c` with the implementation.
- Keep functions small and focused; split update logic from draw logic (`UpdateX` / `DrawX`).
- Prefer composition: build bigger structs out of smaller ones (`Vector2`, `Rectangle`) rather than duplicating fields.
- Always write parameter names in header prototypes — they are the documentation:
  `void SetDogAt(Dog *dogs, int index, Vector2 position, float runSpeed);`
- Every header has an include guard `MODULENAME_H_` and includes only what it needs.
- Never declare another module's function or variable with `extern` in a `.c` file — include its header instead.
- Entity modules don't call back into `main.c`: they report what happened (e.g. `UpdateDogs` returns a
  `DogsUpdateResult`) and `game.c` applies the game rules (score, lives, game over).

## Naming Conventions
Follows raylib style so game code and library calls read the same:
- Types (`typedef struct`, `typedef enum`): PascalCase — `Dog`, `Bone`, `GameState`.
- Functions: PascalCase, verb first — `SpawnDog`, `UpdateBone`, `GetScore`.
- Local variables, parameters, struct members: camelCase — `runningSpeed`, `bedPosition`.
- Macros and compile-time constants: SCREAMING_SNAKE_CASE — `DOG_MAX_COUNT`, `TIME_BETWEEN_DOGS`.
- Enum values: SCREAMING_SNAKE_CASE prefixed with the enum name to avoid collisions —
  `GAME_STATE_PLAYING`, `GAME_STATE_END` (C has no scoped enums).
- Module-private globals: `static` + `s_` prefix — `static int s_score;`.
- Do NOT start identifiers with `_` (identifiers beginning with an underscore are reserved at file
  scope by the C standard).
- Module prefix (C's substitute for namespaces): public functions of a module should make their
  module obvious — `DogsUpdate`/`UpdateDogs`, `BoneSpawn`/`SpawnBone`; stay consistent within a module.

## Memory Management
C has no smart pointers or destructors, so ownership must be explicit and disciplined.

### Ownership
- Every resource has exactly one owner, documented in a comment where it is declared.
- Non-owning pointers are parameters only; never store a pointer you don't own unless its lifetime is documented.
- Owning pointers are set to `NULL` immediately after being freed.

### Acquire/Release pairs (C's answer to RAII)
- Every `Load*`/`Init*`/`malloc` has a matching `Unload*`/`Close*`/`free`, released in reverse order of acquisition
  (`LoadTexture` ↔ `UnloadTexture`, `InitWindow` ↔ `CloseWindow`).
- Group a module's resources behind `XxxInit()` / `XxxShutdown()` functions rather than scattering loads in `main`.
- For functions that acquire several resources, use a single cleanup path (`goto cleanup;`) instead of
  duplicated early-return cleanup.

### Best Practices
- Prefer static and stack allocation over heap allocation.
- Prefer fixed-size pools with an `active` flag (like `Dog dogs[DOG_MAX_COUNT]`) for game entities — no per-frame `malloc`/`free`.
- If you must heap-allocate: check the result for `NULL`, use `sizeof *ptr` (`malloc(n * sizeof *dogs)`), and guard against size overflow.
- Never return a pointer to a local variable.

## Modern C Features (instead of C++17/20 features)
- `<stdbool.h>` `bool`, `<stdint.h>` fixed-width ints when size matters.
- Designated initializers and compound literals: `(Rectangle){ .x = 0, .y = 0, .width = w, .height = h }`.
- Declare variables at first use and loop variables in the `for` (C99).
- `_Static_assert` / `static_assert` (C11, `<assert.h>`) for compile-time checks on constants and sizes.
- Optional values (`std::optional`): return `bool` and write the result through an out-pointer —
  `bool FindFreeDogIndex(const Dog *dogs, int *outIndex);`
- Type-safe unions (`std::variant`): tagged union — an enum `kind` field + a `union`, always switch on `kind`.
- Non-owning views (`std::string_view`, `std::span`): `const char *` for strings; pointer + count for arrays
  (`void UpdateDogs(Dog *dogs, int count);`).
- `static inline` functions instead of function-like macros wherever possible (type checked, no double evaluation).
- `const` instead of `#define` for typed constants that don't need to be compile-time expressions.

## Error Handling
C has no exceptions:
- Functions that can fail return `bool` (or an error enum) and the caller checks it.
- Validate inputs at module boundaries (index range checks like in `SetDogAt`).
- Use `assert()` for programmer errors/invariants that must never happen; use return codes for runtime failures
  (missing file, out of memory).
- Check raylib loads (e.g. `IsTextureValid(tex)` / `texture.id == 0`) and log with `TraceLog(LOG_ERROR, ...)`.
- Fail fast and clean up: if startup fails, release what was acquired and exit with a non-zero code.

## Performance
- Use `const` liberally — on pointer parameters that are not modified (`void DrawDogs(const Dog *dogs)`).
- Pass small structs (`Vector2`, `Rectangle`, `Color`) by value; pass large structs by (`const`) pointer.
- Avoid allocations, file I/O and texture loads inside the game loop.
- Use `GetFrameTime()` for frame-rate-independent movement.
- Profile before optimizing; clarity first in a game this size.
- Use `static inline` for small hot helper functions in headers.

## Safety
### Buffer Safety
- Bounds-check every array index coming from outside the function.
- Use the `ARRAY_COUNT(a)` macro from `defines.h` instead of magic numbers (arrays only — never on a pointer).
- Use `snprintf` (never `sprintf`), and never `gets`, `strcpy`, `strcat`.
- raylib's `TextFormat` returns a pointer to a shared, rotating static buffer — use the result immediately; don't store it.

### Type Safety
- Be explicit about numeric conversions (`int` ↔ `float`); avoid silent truncation
  (e.g. assigning a `float runSpeed` to an `int runningSpeed` field). Cast deliberately and only where needed.
- Integer division truncates — write `BED_SOURCE_WIDTH / 2.0f` when a float result is intended.
- Use `typedef enum` for states/kinds instead of raw ints; handle every value in `switch` (no silent `default`).
- Use `NULL` for null pointers, never `0`.
- Compile with warnings and treat them as errors in debug builds:
  `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror`.

## Concurrency
- The game is single-threaded; raylib's window/graphics API must only be called from the main thread.
- If threads are ever needed (e.g. background loading), use C11 `<threads.h>` or pthreads, protect shared data
  with mutexes, use `<stdatomic.h>` for simple flags, and never touch GPU resources off the main thread.

## Testing
- Keep game logic (score, lives, collision math, spawning rules) in functions that don't call raylib draw APIs, so they
  can be unit tested.
- Use a lightweight C test framework (Unity, greatest, or plain `assert`-based test executables).
- Test edge cases: index -1 / `DOG_MAX_COUNT`, pool full, lives reaching 0, score thresholds.
- Run debug builds with sanitizers: `-fsanitize=address,undefined -fno-omit-frame-pointer`.

## Documentation
- Doxygen-style comments (`/** ... */`, `@param`, `@return`) on public functions in headers.
- Document ownership, units (pixels, pixels/second, seconds) and valid ranges for parameters.
- Keep comments in sync with code; delete commented-out code instead of keeping it around (git has history).

## Build System
- Builds use premake5 (`build/premake5.osx gmake2`, then `make`); don't introduce CMake unless asked.
- Keep separate Debug (warnings-as-errors, sanitizers, `-g`) and Release (`-O2`, `NDEBUG`) configurations.
- Add new `.c` files under `src/` and headers under `src/` or `include/` so premake picks them up.
- raylib is the only dependency; it is fetched/built by the premake setup.
