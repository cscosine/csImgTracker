# csimgtracker

Image tracking application

<!-- cs-template:begin (this block is owned by cs-project-template: do not edit; the rest of the file is the project's) -->
## Getting started

Requires Python 3.11 or newer, Git and [uv](https://docs.astral.sh/uv/getting-started/installation/).

```bash
./setup.sh                    # Windows: .\setup.ps1
source .venv/bin/activate     # Windows: .\.venv\Scripts\Activate.ps1
```

`setup.sh` creates `.venv`, installs the project with its development tools and csorchestrator, and installs the
pre-commit hooks. It installs with uv, which is faster than pip and keeps each package once on the disk for all the
projects. Without uv: `./setup.sh --pip` (Windows: `.\setup.ps1 -Pip`).

csorchestrator, with its GUI and TUI: `setup.sh` installs the pinned version (next). Another one:
`./setup.sh --csorchestrator=<tag or branch>`; a local clone, editable: `./setup.sh --csorchestrator=../csorchestrator`
(Windows: `.\setup.ps1 -CsOrchestrator <...>`).

The recipe, `csImgTracker_project.py`, says what is built and released. It runs here, and the GitHub workflow is
generated from it (a pre-commit hook does it at every commit):

```bash
csorchestrator --recipe csImgTracker_project.py describe         # its steps and profiles
csorchestrator --recipe csImgTracker_project.py run              # the variants of this machine (--variant gcc: one compiler)
csorchestrator --recipe csImgTracker_project.py gui              # the same from a window (tui: in the terminal)
csorchestrator --recipe csImgTracker_project.py generate github  # the workflow, after a change of the recipe
```

In VS Code, "Tasks: Run Task": check out everything, check out and build, build, open the GUI.

Generated files, never edited by hand:

| Path | Made by | |
|---|---|---|
| `.github/workflows/csImgTracker.yml` | `generate github` | Edit the recipe, then regenerate |
| `.github/workflows/csImgTracker-retry.yml` | the same command | Runs again the jobs GitHub had no runner for |
| `_csw/` *(git-ignored)* | a local run | Sources, builds, installs, releases; `csorchestrator --recipe csImgTracker_project.py clean all` deletes it |

Checks and tests:

```bash
pre-commit run --all-files
pytest                        # --run-all: every test, as CI; --run=<marker>: an opt-in group (tests/conftest.py)
```

The shared files (setup, checks, CI, agent rules) come from
[cs-project-template](https://github.com/cscosine/cs-project-template); to bring them to its latest version, on a
branch: `copier update --defaults`.

## Working in VS Code

`./open-code.sh [filter]` (Windows: `.\open-code.ps1 [filter]`) opens VS Code with the venv active. When the project has
C++ sources of its own (a `CMakeLists.txt` and a `csCMakeProjectSetup.json`), it attaches the window to one of their
builds, made by a local run of the recipe (`csorchestrator --recipe csImgTracker_project.py run`); before the first build it opens a
Python-only window. Without C++ sources it opens the folder.
The filter is a part of the build folder name or of the compiler (`gcc`, `clang`, `msvc`, `clang-cl`),
needed when there are several builds.

The script writes a **workspace file** for the chosen build, `<build>/csImgTracker.code-workspace`, and opens it
(not the folder): it holds the build's settings (build folder, configurations, IntelliSense, debugger). The window title
shows `csImgTracker - <build>`. To come back: run the script again, or File > Open Recent and pick that
workspace. Opening the folder itself (`code .`) gives a window without the build: CMake Tools would ask for a kit and
configure a new build of its own. Each build has its own workspace file and window, so gcc and clang can be open side
by side. The builds are found from the csCMake layout of `csCMakeProjectSetup.json`; CMake is the one that made the
build (its path is in the build's `CMakeCache.txt`).

Needs VS Code with its `code` command on the PATH (the Linux packages and the Windows installer add it; otherwise the
script says which file to open by hand) and, on Linux, gdb to debug.

The first time in a window (VS Code remembers it):

1. CMake Tools asks "Select a kit": pick **`[Unspecified]`**, the build keeps its own compiler. CMake Tools then
   configures (Output, CMake).
2. Linux: clangd asks to install itself, or to disable the other IntelliSense: yes. Windows (Visual Studio builds):
   nothing to do, IntelliSense comes from CMake Tools.

Every day:

- The configuration (those of the build) and Build (F7): the status bar.
- Tests: the Testing view (Catch2: one entry per test case), run or debug one.
- The launch target (status bar): Run and Debug, "Debug the launch target" (F5, it builds first); with Catch2 also
  "Debug the launch target (Catch2 test spec)" (a test name or a `[tag]`).
- Install (for the next libraries, the deployments): command palette, "CMake: Install".
<!-- cs-template:end -->

## Download

Release v0.2.6, ready to run: extract the archive, then run `bin/csImgTracker` (`bin\csImgTracker.exe` on Windows).
Every release: [Releases](https://github.com/cscosine/csImgTracker/releases).

### Default release

Built with MSVC 2022 (Windows), gcc (Ubuntu), Apple Clang with Ninja Multi-Config (macOS).

| Platform | Download |
|---|---|
| Windows 10 / 11 | [x64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-windows-v10-x64-generic-msvc-default-msvc2022-app-Release.zip) |
| Ubuntu 22.04 | [x64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu22.04-x64-generic-gcc-default-ninjamulticonfig-app-Release.tar.gz) · [arm64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu22.04-arm64-generic-gcc-default-ninja-app-Release.tar.gz) |
| Ubuntu 24.04 | [x64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu24.04-x64-generic-gcc-default-ninjamulticonfig-app-Release.tar.gz) · [arm64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu24.04-arm64-generic-gcc-default-ninja-app-Release.tar.gz) |
| Ubuntu 26.04 | [x64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu26.04-x64-generic-gcc-default-ninjamulticonfig-app-Release.tar.gz) · [arm64](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu26.04-arm64-generic-gcc-default-ninja-app-Release.tar.gz) |
| macOS 14.4 or newer | [Apple Silicon](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-macos-macos15-arm64-generic-appleclang-default-ninjamulticonfig-app-Release.tar.gz) |

Linux: the archive lists the system packages the application needs in `system-requirements.txt` (one `apt install`
line).

The builds are not signed yet, so Windows and macOS warn the first time:

- **Windows** (SmartScreen, "Windows protected your PC"): before extracting, right-click the `.zip` → Properties →
  *Unblock*; or, at the warning, *More info* → *Run anyway*.
- **macOS** (Gatekeeper): after extracting, in Terminal `xattr -dr com.apple.quarantine <extracted folder>`; or run it
  once, then System Settings → Privacy & Security → *Open Anyway*.

The deployment includes a sample video in `data/` (the open dialog starts there): an excerpt of
[Big Buck Bunny](https://peach.blender.org/) © copyright 2008, Blender Foundation, licensed under
[CC BY 3.0](https://creativecommons.org/licenses/by/3.0/); credits and changes in
[datasets/CREDITS.md](datasets/CREDITS.md).

### Alternative versions

The same application built with the other compilers and generators of CI; the builds of a platform are
equivalent.

| Windows x64 | MSVC | clang-cl |
|---|---|---|
| Visual Studio 2022 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-windows-v10-x64-generic-msvc-default-msvc2022-app-Release.zip) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-windows-v10-x64-generic-msvcclang-default-msvc2022-app-Release.zip) |
| Visual Studio 2026 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-windows-v10-x64-generic-msvc-default-msvc2026-app-Release.zip) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-windows-v10-x64-generic-msvcclang-default-msvc2026-app-Release.zip) |

| Ubuntu | gcc | clang |
|---|---|---|
| 22.04 x64 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu22.04-x64-generic-gcc-default-ninjamulticonfig-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu22.04-x64-generic-clang-default-ninjamulticonfig-app-Release.tar.gz) |
| 22.04 arm64 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu22.04-arm64-generic-gcc-default-ninja-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu22.04-arm64-generic-clang-default-ninja-app-Release.tar.gz) |
| 24.04 x64 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu24.04-x64-generic-gcc-default-ninjamulticonfig-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu24.04-x64-generic-clang-default-ninjamulticonfig-app-Release.tar.gz) |
| 24.04 arm64 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu24.04-arm64-generic-gcc-default-ninja-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu24.04-arm64-generic-clang-default-ninja-app-Release.tar.gz) |
| 26.04 x64 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu26.04-x64-generic-gcc-default-ninjamulticonfig-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu26.04-x64-generic-clang-default-ninjamulticonfig-app-Release.tar.gz) |
| 26.04 arm64 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu26.04-arm64-generic-gcc-default-ninja-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-linux-ubuntu26.04-arm64-generic-clang-default-ninja-app-Release.tar.gz) |

| macOS arm64 (runs from 14.4) | Ninja Multi-Config | Xcode |
|---|---|---|
| built on macOS 15 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-macos-macos15-arm64-generic-appleclang-default-ninjamulticonfig-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-macos-macos15-arm64-generic-appleclang-default-xcode-app-Release.tar.gz) |
| built on macOS 26 | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-macos-macos26-arm64-generic-appleclang-default-ninjamulticonfig-app-Release.tar.gz) | [⬇](https://github.com/cscosine/csImgTracker/releases/download/v0.2.6/csImgTracker-0.2.6-csv1-macos-macos26-arm64-generic-appleclang-default-xcode-app-Release.tar.gz) |

## Building

The recipe, [`csImgTracker_project.py`](csImgTracker_project.py), is written with csorchestrator 1.0; the GitHub workflow
([`.github/workflows/csImgTracker.yml`](.github/workflows/csImgTracker.yml)) is generated from it.

```bash
csorchestrator --recipe csImgTracker_project.py describe         # what each step does
csorchestrator --recipe csImgTracker_project.py run              # the variants of this machine (--variant gcc: one compiler)
csorchestrator --recipe csImgTracker_project.py run -p smoke     # start the deployment, extracted from its archive
csorchestrator --recipe csImgTracker_project.py generate github  # the workflow, after a change of the recipe
```

The libraries come prebuilt from the releases of third_party_base_libs, csfoundation, csqt6 and
csopencvcpu. A run stops first, with the command to install them, when packages of Ubuntu are missing.

The version is in `pyproject.toml` and, the same, in `CMakeLists.txt`. The tag `v<version>-rc1` builds every variant and
publishes a pre-release; `v<version>`, on the same commit, publishes the files of the last candidate as the final release.

## Deployment

The install (`cmake --workflow ...`, or `cmake --build --preset install-...`) also makes a deployment of the
application (`cs_deployment` in `csImgTracker/CMakeLists.txt`, csCMake): a folder that runs on a machine without the
build, in `_csw/deploy/<variant>/csImgTracker/app-Release/`, with the shared libraries of OpenCV and Qt and the Qt
plugins it needs, the sample video (`data/`) and the licenses (`licenses/`, see [Licenses](#licenses)). On Linux,
`system-requirements.txt` in it lists what the machine needs from the system (the `apt install` line). CI archives it
and attaches it to the releases.

## Smoke run

```bash
<deployment>/bin/csImgTracker --smoke
```

Starts the application and, after 2 s, checks that every OpenGL view got its OpenGL context: prints
`smoke: ok, platform <platform>, <n> OpenGL view(s), OpenGL <version>` and ends with exit code 0, else exit code 1. The
process ends right after the check (`std::_Exit`, the output flushed), without the usual teardown: nothing is left to
check, and the teardown can hang with the software OpenGL of Mesa on Windows (its threads, at the unload of its DLL).

CI runs it on the deployment extracted from its archive, with a clean environment (`.smoke(...)` of the recipe), and
wants OpenGL 4.1 or later: on Linux under `xvfb-run` (OpenGL from Mesa), on Windows with the software OpenGL of Mesa, put
next to the program as `opengl32sw.dll`, and `QT_OPENGL=software` (the runners have no GPU; a real machine gets OpenGL from its
GPU driver). Without OpenGL (e.g. `QT_QPA_PLATFORM=offscreen` alone), csImgTracker has no OpenGL context and crashes.


## Licenses

csImgTracker is released under the [MIT License](LICENSE). Every deployment has a `licenses/` folder (from
[licenses/](licenses/), plus the licenses of the third-party code of OpenCV from its package) with the notices and the
license texts of what it contains; [licenses/THIRD-PARTY-NOTICES.md](licenses/THIRD-PARTY-NOTICES.md) is the list. The
About dialog of the application (*About csImgTracker*, at the bottom of the side panel) shows it too, with the version
of Qt running and the *licenses* folder.

| Component | License | In the deployment |
|---|---|---|
| **Qt 6.12** ([source](https://download.qt.io/official_releases/qt/6.12/), built unmodified by [csqt6](https://github.com/cscosine/csqt6) without the GPL-only modules) | [LGPL v3](https://www.gnu.org/licenses/lgpl-3.0.html) | separate shared libraries and plugins, which can be replaced: [Replacing the Qt libraries](#replacing-the-qt-libraries) |
| **OpenCV 5** ([fork](https://github.com/cscosine/opencv), built by [csopencvcpu](https://github.com/cscosine/csopencvcpu)) | [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0); its third-party code (on Windows also libjpeg-turbo: this software is based in part on the work of the Independent JPEG Group; libpng, libtiff, OpenJPEG, libwebp, zlib; Intel IPP for x64) under their licenses | shared libraries |
| **libassert**, **cpptrace** | MIT | in the executable |
| **libdwarf** (Linux, macOS; with cpptrace) | [LGPL v2.1](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html): linked statically, the source of csImgTracker (this repository) lets you rebuild it with a modified libdwarf | in the executable |
| **zstd** (Linux, macOS; with libdwarf) | BSD-3-Clause | in the executable |
| **Eigen** ([source](https://gitlab.com/libeigen/eigen)) | [MPL 2.0](https://www.mozilla.org/MPL/2.0/), unmodified, header-only | in the executable |
| The libraries of [csfoundation](https://github.com/cscosine/csfoundation) | MIT | in the executable |
| Visual C++ runtime (Windows) | Microsoft Visual Studio redistribution terms | shared libraries |
| **Big Buck Bunny** (the sample video in `data/`) | [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/), © Blender Foundation; credits and changes in [datasets/CREDITS.md](datasets/CREDITS.md) | `data/` |

On Linux the deployment also needs libraries of the system, not shipped (`system-requirements.txt`), among them FFmpeg,
used by OpenCV to read the videos; on Windows the videos are read by Media Foundation, part of the system.

The notices of the third-party code inside Qt ([licenses/Qt-third-party-notices.md](licenses/Qt-third-party-notices.md))
are generated from the SBOM of the Qt packages of each platform by
[licenses/generate_qt_notices.py](licenses/generate_qt_notices.py) (Qt bundles different libraries per platform). When a
dependency changes (a new release of Qt, OpenCV, ...), update `licenses/` and the About dialog (`AboutDialog.cpp`).

## Replacing the Qt libraries

Qt is used under the LGPL v3: you may replace the Qt libraries of a deployment with other builds of Qt, e.g. a modified
one. The deployment ships Qt 6.12.0 as separate shared libraries and plugins:

| Platform | Qt libraries | Qt plugins | How the application finds them |
|---|---|---|---|
| Linux | `lib/libQt6*.so.6*` | `plugins/` (`platforms/`, `xcbglintegrations/`, `wayland-*/`) | the RUNPATH of the executable (`$ORIGIN/../lib`); Qt looks for its plugins relative to `libQt6Core` (`../plugins`) |
| Windows | `bin/Qt6*.dll` | `bin/platforms/`, `bin/styles/` | next to `csImgTracker.exe` |
| macOS | `lib/Qt*.framework` (the frameworks, without their headers) | `plugins/` | as on Linux: the RPATH (`@loader_path`) finds `lib/` |

The replacement must be:

- **Qt 6.12.0 or a later Qt 6 release**: Qt keeps binary compatibility within Qt 6, a newer Qt runs an application
  built with an older one.
- **Built for the same platform**: on Windows with MSVC 2022 or later, x64; on Linux for the same or an older Ubuntu
  (glibc), x64 or arm64 as the deployment; on macOS arm64, macOS 14.4 or later.
- **Complete**: every Qt library and plugin of the deployment from the same Qt build (the plugins must match the
  libraries), with the modules Widgets, OpenGL, OpenGLWidgets (and on Linux the xcb and Wayland platform plugins).

Then copy the libraries and the plugins over the ones of the deployment. The About dialog shows the version of Qt
running. On macOS the replaced files break the code signature of the application: sign it again, e.g. ad hoc on your
machine, `codesign --force --deep --sign - <deployment>`.

To build such a Qt: [csqt6](https://github.com/cscosine/csqt6) builds the Qt of the deployments, its README lists the
source, the modules and the configure options ("Rebuilding Qt"); or use the official Qt installers. To rebuild
csImgTracker itself against another Qt (or with modified libraries linked into the executable), build it from this
repository ([Building](#building)).

## Code signing

The deployments of the releases are not signed: Windows (SmartScreen) and macOS (Gatekeeper) warn the first time they
run (see [Download](#download) for what to do). Signing them, in CI when the release is made (csorchestrator), needs:

- **macOS**: the Apple Developer Program (US$99 a year): a *Developer ID Application* certificate; every binary signed
  (`codesign --options runtime --timestamp`: the executable, the dylibs, the Qt plugins), then notarized
  (`xcrun notarytool submit --wait`, an App Store Connect API key). The notarization ticket can be stapled to an `.app`,
  a `.dmg` or a `.pkg`, not to a `.tar.gz` of plain binaries: the deployment as an `.app` in a `.dmg` gives the
  smoothest first run.
- **Windows**: an Authenticode signature (`signtool`, or the GitHub Action of the provider), from one of:
  - Azure Artifact Signing (formerly Trusted Signing, about US$10 a month): individuals in the US or Canada only;
    organizations also in the EU, the UK and other countries;
  - SignPath Foundation (free for open source: an OSI licence, public repositories, builds on GitHub Actions; the
    certificate is issued to SignPath Foundation, the publisher shown);
  - an OV certificate (about US$200–400 a year, the key in a cloud HSM); a new signed executable may still get a
    SmartScreen warning until it has a download reputation.

The secrets (certificates, API keys) go in the GitHub secrets of the organization; the plan is in the TODO of
csorchestrator (signing and notarization of the release archives).
