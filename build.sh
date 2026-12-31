#!/bin/sh
# Builds "Blocks.app" in this folder.
set -eu
cd "$(dirname "$0")"
PATH="$HOME/.blood/bin:$PATH"
final="Blocks.app"
# Built aside and swapped in, so a copy that is open keeps running.
work="$(mktemp -d ./.build.XXXXXX)"
trap 'rm -rf "$work"' EXIT
app="$work/$final"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
cp icon.icns "$app/Contents/Resources/icon.icns"
cp -R resources/ "$app/Contents/Resources/"
blood build blocks.main -o "$app/Contents/MacOS/blocks"
cat > "$app/Contents/Info.plist" <<'P'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleName</key><string>Blocks</string>
<key>CFBundleDisplayName</key><string>Blocks</string>
<key>CFBundleIdentifier</key><string>local.blood.blocks</string>
<key>CFBundleExecutable</key><string>blocks</string>
<key>CFBundleIconFile</key><string>icon</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleShortVersionString</key><string>1.0.0</string>
<key>CFBundleVersion</key><string>13</string>
<key>LSMinimumSystemVersion</key><string>15.0</string>
<key>NSHighResolutionCapable</key><true/>
</dict></plist>
P
codesign --force --sign - "$app"
if [ -e "$final" ]; then mv "$final" "$work/old.app"; fi
mv "$app" "$final"
