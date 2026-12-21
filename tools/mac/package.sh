#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
build=out/build/mac-arm64-release
app=Oratan.app
bin="$app/Contents/MacOS"
mkdir -p "$bin"
cp "$build/oratan" "$build"/*.dylib "$bin/"
ditto "$build/vulkan" "$app/Contents/Resources/vulkan"
ln -sfn ../Resources/vulkan "$bin/vulkan"
cat > "$app/Contents/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleExecutable</key><string>oratan</string>
<key>CFBundleIdentifier</key><string>local.oratan.recomp</string>
<key>CFBundleName</key><string>Oratan</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>1</string>
<key>NSHighResolutionCapable</key><true/>
</dict></plist>
PLIST
plutil -lint "$app/Contents/Info.plist"
codesign --force --deep --sign - "$app"
codesign --verify --deep --strict "$app"
