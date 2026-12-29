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

Another csorchestrator than the pinned one: `./setup.sh --csorchestrator=<tag, branch or folder of a local clone>`
(Windows: `.\setup.ps1 -CsOrchestrator <...>`).

The recipe, `csImgTracker_project.py`, says what is built and released. The GitHub workflow is generated from it, by a
pre-commit hook at every commit.

```bash
csorchestrator run            # builds it here
csorchestrator gui            # the same from a window
```

For everything else (part of a build, work on a library, change the recipe, make a release) refer to the csorchestrator
[documentation](https://cscosine.github.io/csorchestrator/) and [README](https://github.com/cscosine/csorchestrator#readme).

Checks and tests:

```bash
pre-commit run --all-files
pytest                        # --run-all: every test, as CI; --run=<marker>: an opt-in group (tests/conftest.py)
```

The shared files (setup, checks, CI, agent rules) come from
[cs-project-template](https://github.com/cscosine/cs-project-template); to bring them to its latest version, on a
branch: `copier update --defaults`.

## Working in VS Code

```bash
./open-code.sh [filter]       # Windows: .\open-code.ps1 [filter]
```

It opens VS Code on a build made by `csorchestrator run`; the filter, a part of its name (`gcc`),
chooses among several. For the first time in a window, the tests and the debugger refer to
[Working in VS Code](https://github.com/cscosine/cs-project-template/blob/main/docs/vscode.md).
<!-- cs-template:end -->

## Download

**[The latest release](https://github.com/cscosine/csImgTracker/releases/latest)**, ready to run: its page starts with a link
per system (Windows, Ubuntu, macOS). Extract the archive, then run `bin/csImgTracker` (`bin\csImgTracker.exe` on Windows).

On macOS 14.4 or newer, before 26: the macOS 15 one. The same application built by the other compilers and generators is
in the folded table below the links; the builds of a system are equivalent. Every release:
[Releases](https://github.com/cscosine/csImgTracker/releases).

Linux: `install-system-packages.sh`, in the archive, installs the system packages the application needs; the `README.md`
beside it says how, and the command to do it by hand.

The builds are not signed yet, so Windows and macOS warn the first time:

- **Windows** (SmartScreen, "Windows protected your PC"): before extracting, right-click the `.zip` → Properties →
  *Unblock*; or, at the warning, *More info* → *Run anyway*.
- **macOS** (Gatekeeper): after extracting, in Terminal `xattr -dr com.apple.quarantine <extracted folder>`; or run it
  once, then System Settings → Privacy & Security → *Open Anyway*.

The deployment includes a sample video in `data/` (the open dialog starts there): an excerpt of
[Big Buck Bunny](https://peach.blender.org/) © copyright 2008, Blender Foundation, licensed under
[CC BY 3.0](https://creativecommons.org/licenses/by/3.0/); credits and changes in
[datasets/CREDITS.md](datasets/CREDITS.md).

## Building

The recipe, [`csImgTracker_project.py`](csImgTracker_project.py), is written with csorchestrator; the GitHub workflow
([`.github/workflows/csImgTracker.yml`](.github/workflows/csImgTracker.yml)) is generated from it.

```bash
csorchestrator --recipe csImgTracker_project.py describe         # what each step does
csorchestrator --recipe csImgTracker_project.py run              # the variants of this machine (--compiler gcc: one compiler)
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
build, in `_csw/deploy/<variant>/csImgTracker/app-Release/`, with the shared libraries of OpenCV and Qt, the Qt
plugins it needs and OpenCV's video plugins (Windows: FFmpeg and Media Foundation, `OpenCV_VIDEOIO_PLUGINS`), the
sample video (`data/`) and the licenses (`licenses/`, see [Licenses](#licenses)). On Linux,
`install-system-packages.sh` in it installs what the machine needs from the system. CI archives it, starts it on a clean
machine and attaches it to the releases.

## Video readers and settings

OpenCV reads the videos through one of the readers of the machine: FFmpeg (Linux; Windows, shipped as OpenCV's plugin,
except on Windows Server Core, which lacks the Video for Windows it needs), GStreamer (Linux), Media Foundation
(Windows), AVFoundation (macOS), and everywhere OpenCV's own Motion JPEG reader. **Video reader**, in *Settings…* (at the
bottom, next to *About*):

- **Automatic** (the default): the readers in OpenCV's order; the first that opens the video and decodes its first frame
  reads it. The readers skipped before it are shown in italics on the card of the video, with why, and in the status
  bar (e.g. on macOS, AVFoundation opens the Motion JPEG of the sample video but decodes no frame: the Motion JPEG
  reader of OpenCV reads it).
- **A reader**: that one only, never another in its place. When it cannot read a video, the error says why and opens
  *Settings…* to choose another one: on *Save*, the video is opened with it, or read again. Until then an open video
  stays unread (no frame, no play or seek), its points kept (list, *Copy*, *Save*).

The dialog changes nothing until *Save*: *Cancel* (or *Esc*, or closing it) discards the changes, after asking when
there are some; *Restore Defaults* puts the defaults in the dialog. On *Save*, a new reader reads the open video again, at the same frame, the points kept. A reader of the settings
that is not on this machine stays in the list, marked so; the status bar says it at the start.

The settings are in `csImgTracker.json`, in the folder of the user for the settings of applications (the About dialog
says it): Windows `%LOCALAPPDATA%\csImgTracker\`, macOS `~/Library/Preferences/csImgTracker/`, Linux
`~/.config/csImgTracker/`. Written on *Save*:

```json
{
    "version": 1,
    "videoReader": "automatic"
}
```

`version` is the version of the format: a newer csImgTracker converts the file of an older one when it reads it; an
older csImgTracker reads what it knows of a newer file and does not change it. `videoReader`: `automatic` or OpenCV's name
of a reader (`FFMPEG`, `GSTREAMER`, `MSMF`, `AVFOUNDATION`, `CV_MJPEG`). A file that cannot be read gives the default
settings and is kept as it is; the status bar says why.

## Smoke run

```bash
<deployment>/bin/csImgTracker --smoke
```

Starts the application, opens the sample video of the deployment (`data/`) with the automatic reader whatever the
settings (prints `smoke: the video opened by <reader>`, with the readers skipped; else exit code 1; an error of the
application is printed and ends it with exit code 1 instead of a dialog), and, after 2 s, checks
that every OpenGL view got its OpenGL context: prints `smoke: ok, platform <platform>, <n> OpenGL view(s), OpenGL <version>` and ends with exit code 0, else exit code 1. The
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
| **FFmpeg** (Windows; OpenCV's prebuilt video plugin, without GPL components) | [LGPL v2.1](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html) or later | a separate shared library, which can be replaced |
| Visual C++ runtime (Windows) | Microsoft Visual Studio redistribution terms | shared libraries |
| **Big Buck Bunny** (the sample video in `data/`) | [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/), © Blender Foundation; credits and changes in [datasets/CREDITS.md](datasets/CREDITS.md) | `data/` |

On Linux the deployment also needs libraries of the system, not shipped (`install-system-packages.sh`), among them FFmpeg,
used by OpenCV to read the videos. On Windows OpenCV reads them through the FFmpeg it ships, else through Media
Foundation, part of Windows (Video readers and settings).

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
