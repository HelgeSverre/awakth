# The recipes work on macOS, Linux and Windows. A recipe that runs on all
# three uses only `cmake` and `ctest` commands, so it does not depend on the
# shell. A recipe for one system has a `[macos]`, `[linux]`, `[unix]` or
# `[windows]` attribute, and `just --list` shows it only on that system.
#
# Windows needs no Unix shell: the recipes run in PowerShell.

set shell := ["bash", "-eu", "-o", "pipefail", "-c"]
set windows-shell := ["powershell.exe", "-NoLogo", "-NoProfile", "-Command"]

build_dir := env("AWAKTH_BUILD_DIR", "build")
build_type := env("AWAKTH_BUILD_TYPE", "Release")
output_dir := env("AWAKTH_OUTPUT_DIR", "output")
# More CMake arguments for `configure`, for example -DAWAKTH_BUILD_STANDALONE=OFF.
# On Windows, put an argument that contains a period in single quotes:
# PowerShell splits an unquoted argument that starts with `-` at the period.
cmake_flags := env("AWAKTH_CMAKE_FLAGS", "")
validator := env("PLUGINVAL", if os() == "macos" { "/Applications/pluginval.app/Contents/MacOS/pluginval" } else { "pluginval" })

# CMake reads a backslash in a path as an escape character.
root := replace(justfile_directory(), "\\", "/")
output_path := root / output_dir

# DPF needs GL/glext.h, which the Windows SDK of Visual Studio does not have.
# MinGW-w64 has it and is the Windows toolchain that DPF supports. `-static`
# links the compiler runtime into each plugin, so a plugin needs no extra DLL.
platform_flags := if os() == "windows" { "-DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_EXE_LINKER_FLAGS=-static -DCMAKE_SHARED_LINKER_FLAGS=-static -DCMAKE_MODULE_LINKER_FLAGS=-static" } else { "" }

default:
    @just --list

# Configure the project. The first run downloads the pinned DPF revision.
configure:
    cmake -S . -B {{quote(build_dir)}} -G Ninja {{quote("-DCMAKE_BUILD_TYPE=" + build_type)}} -DAWAKTH_BUILD_PLUGIN=ON {{quote("-DAWAKTH_OUTPUT_DIR=" + output_path)}} {{platform_flags}} {{cmake_flags}}

# Build everything. The finished VST3 bundle goes to `output/`.
build: configure
    cmake --build {{quote(build_dir)}}

# Delete everything that a build creates: the build directory and `output/`.
clean:
    cmake -E rm -rf {{quote(build_dir)}} {{quote(output_dir)}}

# Build and run all tests.
test: build
    ctest --test-dir {{quote(build_dir)}} --output-on-failure

# Verify the VST3 automation interface and write output/parameters.csv.
parameters: configure
    cmake --build {{quote(build_dir)}} --target awakth-parameter-map

# Run a strict compiler warning pass over the headers. It writes no file.
warnings:
    cmake -P tools/warnings.cmake

# Copy the bundle from `output/` to the VST3 folder of the current user (see tools/install.cmake).
install: build
    cmake {{quote("-DOUTPUT_DIR=" + output_path)}} -P tools/install.cmake

# Build and open the playable standalone editor.
[unix]
ui: configure
    cmake --build {{quote(build_dir)}} --target Awakth-jack
    exec {{quote(build_dir / "bin" / "Awakth")}}

# Build and open the playable standalone editor.
[windows]
ui: configure
    cmake --build {{quote(build_dir)}} --target Awakth-jack
    & {{quote(build_dir / "bin" / "Awakth.exe")}}

# Write a PNG of every editor state to `dest` (see tools/capture.sh).
[unix]
screenshots dest="docs/screenshots": configure
    tools/capture.sh {{quote(build_dir)}} {{quote(dest)}}

# Measure envelope timing and write each active layer to `output/adsr.csv`.
[unix]
adsr: configure
    cmake --build {{quote(build_dir)}} --target awakth-adsr
    cmake -E make_directory {{quote(output_dir)}}
    {{quote(build_dir / "awakth-adsr")}} > {{quote(output_dir / "adsr.csv")}}

# Render an original riff and chord progression with the synth engine to `output/Awakth.wav`.
[unix]
demo: configure
    cmake --build {{quote(build_dir)}} --target awakth-demo
    cmake -E make_directory {{quote(output_dir)}}
    {{quote(build_dir / "awakth-demo")}} {{quote(output_dir / "Awakth.wav")}}

# Run pluginval on the VST3 bundle in `output/`. Set PLUGINVAL for another executable.
[unix]
validate level="5": build
    {{quote(validator)}} --strictness-level {{quote(level)}} --validate {{quote(output_path / "Awakth.vst3")}}

# Render the sibling VST host's trance timeline without playing through the speakers.
[unix]
host-test riff="anthem": build
    tools/host-test.sh {{quote(riff)}}

# Format the C++ sources.
[unix]
format:
    clang-format -i dsp/*.hpp plugin/*.cpp plugin/*.hpp plugin/*.h plugin/*.inc tests/*.cpp tools/*.cpp

# Sign the bundle in `output/` with a Developer ID identity and the hardened runtime.
[macos]
sign identity:
    codesign --force --timestamp --options runtime --sign {{quote(identity)}} {{quote(output_dir / "Awakth.vst3")}}
    codesign --verify --strict {{quote(output_dir / "Awakth.vst3")}}

# Send the signed bundle to the Apple notary service and staple the ticket. `profile` is a keychain profile from `xcrun notarytool store-credentials`.
[macos]
notarize profile:
    #!/usr/bin/env bash
    set -euo pipefail
    cd {{quote(output_dir)}}
    archive="$(mktemp -d)/Awakth-macOS.zip"
    zip -qry "$archive" Awakth.vst3
    xcrun notarytool submit "$archive" --keychain-profile {{quote(profile)}} --wait
    xcrun stapler staple Awakth.vst3
