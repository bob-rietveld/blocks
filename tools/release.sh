#!/bin/sh
# Builds the app and packs it as Blocks-VERSION.zip in this folder. It doesn't put it anywhere.
# latest.json tells the Blocks of other people about it: see update.blood.
set -eu
cd "$(dirname "$0")/.."
version="$(sed -n 's/^pub const VERSION: str = "\(.*\)"$/\1/p' settings.blood)"
grep -q "^    version: \"$version\"$" package.blood || { echo "package.blood has another version than settings.blood ($version)." >&2; exit 1; }
./build.sh
built="$(/usr/libexec/PlistBuddy -c 'Print CFBundleShortVersionString' Blocks.app/Contents/Info.plist)"
[ "$built" = "$version" ] || { echo "build.sh has version $built, and settings.blood has $version." >&2; exit 1; }
codesign -d -r- Blocks.app 2>/dev/null | grep -q '^designated => .*certificate ' || { echo "Blocks.app has no certificate, so nobody's Blocks would update to it." >&2; exit 1; }
codesign --verify --deep --strict Blocks.app
ditto -c -k --keepParent Blocks.app "Blocks-$version.zip"
macos="$(/usr/libexec/PlistBuddy -c 'Print LSMinimumSystemVersion' Blocks.app/Contents/Info.plist)"
sum="$(shasum -a 256 "Blocks-$version.zip" | cut -c1-64)"
printf '{"version":"%s","file":"Blocks-%s.zip","sha256":"%s","size":%s,"macos":"%s"}\n' \
    "$version" "$version" "$sum" "$(stat -f %z "Blocks-$version.zip")" "$macos" > latest.json
ls -l "Blocks-$version.zip"
cat latest.json
echo "To give it to everybody:"
echo "  gh release create v$version Blocks-$version.zip latest.json --repo bob-rietveld/blocks-releases --title 'Blocks $version' --notes-file NOTES"
