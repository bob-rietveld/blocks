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
mkdir -p "$app/Contents/Resources/licences"
cp vendor/qwen-asr/LICENSE "$app/Contents/Resources/licences/qwen-asr.txt"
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
<key>CFBundleShortVersionString</key><string>1.5.0</string>
<key>CFBundleVersion</key><string>18</string>
<key>LSMinimumSystemVersion</key><string>15.0</string>
<key>NSHighResolutionCapable</key><true/>
<key>NSMicrophoneUsageDescription</key><string>Blocks writes down what you say, on this Mac. Your voice is not kept and goes nowhere.</string>
</dict></plist>
P
# With the certificate from tools/certificate.sh, macOS sees every build as the same app and lets it read its own secrets
# in the keychain. Without it, macOS asks for the password again after each build.
signer="$(security find-identity -p codesigning | awk '/"Blocks signing on this Mac"/ { print $2; exit }')"
codesign --force --sign "${signer:--}" "$app"
if [ -e "$final" ]; then mv "$final" "$work/old.app"; fi
mv "$app" "$final"
