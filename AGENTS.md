# AGENTS.md

Guidance for OpenCode agents working in this repo. See `FigureItNow7/CLAUDE.md` for full architecture.

## Layout

- The application source is **entirely in `FigureItNow7/`** — there is no `src/`. The repo root only holds `README.md`, `LICENSE`, `examples/`, and `FigureItNow7/`.
- FIN script files use the **`.fsc`** extension (see `examples/*.fsc`). `main.cpp` opens any existing filename passed as an arg, but `.fsc` is the canonical one — CLAUDE.md's `.fin` references are stale.
- `FigureItNow7/build/`, `FigureItNow7/build-release/` and `FigureItNow7/.vscode/{settings,launch}.json` are gitignored and **generated** — don't hand-edit or commit them. The two VSCode files are written by CMake at configure time (`cmake/VscodeConfig.cmake`); `-DFIN_GENERATE_VSCODE_CONFIG=OFF` skips that.

## Build

CMake is the supported path (qmake `FigureItNow7.pro` is legacy). Toolchain pinned by the committed config: **Qt 6.12.0 + MinGW 15.1.0** at `C:/Qt/`.

```powershell
# from FigureItNow7/
cmake --preset windows-mingw
cmake --build --preset windows-mingw --parallel 4
```

`CMakePresets.json` fixes the generator and build directory only. Qt and the matching MinGW are detected by `cmake/FindBuildEnv.cmake`, the single implementation shared with `packaging/build_installer.ps1` and the configure-time VSCode config writer; an explicit `CMAKE_PREFIX_PATH` / `QT6_DIR` / compiler still wins.

Binary: `FigureItNow7/build/FigureItNow7.exe`. Run GUI with no args; headless with `-c` / `--console`. `cmake/FindBuildEnv.cmake` probes `QTDIR` and the platform Qt roots when `CMAKE_PREFIX_PATH` is unset; the newest Qt found there wins, and the MinGW shipped next to that Qt is used as the compiler.

## Verification

**No tests and no linter.** A clean CMake build is the only local correctness signal. After source edits, rebuild; for UI changes, launch via F5 (VSCode `launch.json`). `build/compile_commands.json` is the IntelliSense source of truth. Tag pushes run `.github/workflows/release-installer.yml` to build and release the Windows installer.

## Wiki

- The project wiki lives in its own repository (`yuylong/FigureItNow.wiki.git`). Every page exists in **four languages** — English, Simplified Chinese (`-zh`), Traditional Chinese (`-zh-tw`) and Japanese (`-ja`) — and user-facing changes must be applied to all four in sync.
- `Builtin-Functions*.md` and `Builtin-Constants*.md` are generated from `FigureItNow7/` by the scripts in the wiki repo's `_tools/` directory: clone the wiki, run `generate_builtin_functions.py` / `generate_builtin_constants.py` once per language (commands in `.github/workflows/sync-wiki.yml`), then run `_tools/check_wiki.py .` and push.
- When a system variable is added, add its gloss to the four description maps in the wiki repo's `_tools/generate_builtin_constants.py` (`DESCRIPTIONS`, `DESCRIPTIONS_ZH`, `DESCRIPTIONS_ZH_TW`, `DESCRIPTIONS_JA`) before regenerating. Tag pushes (`v*`) re-run the generators automatically via `.github/workflows/sync-wiki.yml` when the `WIKI_SYNC_TOKEN` secret is configured.

## Conventions that differ from defaults

- **Throw, don't return error codes for mutators.** Recent commits convert mutating methods from `finErrorCode` returns to `void` + `throw` via `finThrow`. Follow this direction for new code; don't reintroduce `bool`/`finErrorCode` returns where a throw is appropriate.
- **Every source file starts with the GPL-3 header + `Author: Yulong Yu`**; use the current year in the copyright. Keep on new files.
- **Do not "fix" the filename `finExecOperartorCalc.{h,cpp}`** (misspells "Operator"). It is referenced by this exact name in `CMakeLists.txt` and `FigureItNow7.pro`.
- **Two parallel type hierarchies** — don't conflate them: lexer types (`finLexNode::Type` / `::Operator`) vs runtime value types (`finExecVariable::Type`: `TP_NUMERIC`/`TP_STRING`/`TP_IMAGE`/`TP_ARRAY`/`TP_LINK`/`TP_NULL`).
- **Adding a builtin system function:** write a C++ function with the `finFunctionCall` prototype, add a `finExecSysFuncRegItem` entry in the matching `registSysFuncXxx()` inside `finExecFuncXxx.cpp`, and ensure that `.cpp` is listed in `CMakeLists.txt` `SOURCES` (and `FigureItNow7.pro` for qmake). Functions register statically into `_rootEnv` at startup.
- **Version metadata has one implementation:** `cmake/BuildVersion.cmake` derives `GIT_BRANCH` / `GIT_TIME` / `APP_VERSION` / `APP_VERSION_NUMERIC` from `git describe --tags --dirty --always`. `CMakeLists.txt` (`PROJECT_VERSION` + compile definitions), the About dialog / `$APP_VERSION` sysvar (via `finVersionTools`) and `packaging/build_installer.ps1` (via `cmake -P cmake/BuildVersion.cmake`) all consume it — don't re-implement the `v0.5-alpha-173-gf4e7f21-dirty` → `0.5.173` rule elsewhere.

## Pipeline

`finLexReader` → `finSyntaxReader` (recursive descent; precedence encoded by recursion order, not stored in the AST) → `finExecCompiler` → `finExecMachine.execute()` (tree-walking) → `finFigureContainer` → `finGraphPanel*` → `QGraphicsScene`. New operators need edits in **both** `finSyntaxReader` and `finExecOperartorCalc`.
