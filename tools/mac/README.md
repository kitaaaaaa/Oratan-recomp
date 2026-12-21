# Apple Silicon local build

Keep Oratan.app beside assets/ in the repository. Open the app and press Return, then use WASD or Shift + arrows and Space. Keyboard emulation is on by default. Pass --mnk_mode=false to disable it. Logs and configuration live in ~/Library/Application Support/Oratan.

For a fresh build use sibling directories Oratan-recomp and rexglue-sdk (v0.10.0 with recursive submodules). Run the following from their parent. Apply patches only once to a clean SDK.

```sh
set -e
cd rexglue-sdk
for patch in ../Oratan-recomp/sdk-patches/*.patch ../Oratan-recomp/tools/mac/sdk.patch ../Oratan-recomp/tools/mac/audio.patch; do git apply "$patch"; done
cmake --preset mac-arm64
cmake --build --preset mac-arm64-release
cmake --install out/build/mac-arm64 --config Release
export CMAKE_PREFIX_PATH="$PWD/out/install/mac-arm64"
cd ../Oratan-recomp
# Place your own XBLA package in assets/ before this step.
cmake -S tools/mac -B out/prepare -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build out/prepare
out/prepare/oratan_prepare "$PWD"
cmake --preset mac-arm64-release
cmake --build --preset mac-arm64-release
tools/mac/package.sh
```

The Mac build omits extra selection pages, dual-monitor mode, automatic relaunch and Windows diagnostic tools. Use the original 720p game resolution. The SDK may log Metal primitive restart warnings.
