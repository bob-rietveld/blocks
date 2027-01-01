#!/bin/sh
# Builds the app and packs it as Blocks-VERSION.zip in this folder. It doesn't put it anywhere.
# latest.json tells the Blocks of other people about it: see update.blood.
set -eu
cd "$(dirname "$0")/.."
version="$(sed -n 's/^pub const VERSION: str = "\(.*\)"$/\1/p' settings.blood)"
grep -q "^    version: \"$version\"$" package.blood || { echo "package.blood has another version than settings.blood ($version)." >&2; exit 1; }
# What is new, for Home in the Blocks that gets this and in the ones that wait to update.
told="$(python3 -c 'import json; n = json.load(open("resources/news.json"))["news"][0]; assert n["date"] and n["title"] and n["points"]; print(n["version"])')"
[ "$told" = "$version" ] || { echo "resources/news.json starts with $told, and not with $version." >&2; exit 1; }
news="$(python3 -c 'import json; print(json.dumps(json.load(open("resources/news.json"))["news"][0]))')"
./build.sh
built="$(/usr/libexec/PlistBuddy -c 'Print CFBundleShortVersionString' Blocks.app/Contents/Info.plist)"
[ "$built" = "$version" ] || { echo "build.sh has version $built, and settings.blood has $version." >&2; exit 1; }
codesign -d -r- Blocks.app 2>/dev/null | grep -q '^designated => .*certificate ' || { echo "Blocks.app has no certificate, so nobody's Blocks would update to it." >&2; exit 1; }
codesign --verify --deep --strict Blocks.app
ditto -c -k --keepParent Blocks.app "Blocks-$version.zip"
macos="$(/usr/libexec/PlistBuddy -c 'Print LSMinimumSystemVersion' Blocks.app/Contents/Info.plist)"
sum="$(shasum -a 256 "Blocks-$version.zip" | cut -c1-64)"
printf '{"version":"%s","file":"Blocks-%s.zip","sha256":"%s","size":%s,"macos":"%s","news":%s}\n' \
    "$version" "$version" "$sum" "$(stat -f %z "Blocks-$version.zip")" "$macos" "$news" > latest.json
ls -l "Blocks-$version.zip"
cat latest.json
echo "To give it to everybody:"
echo "  gh release create v$version Blocks-$version.zip latest.json --repo bob-rietveld/blocks-releases --title 'Blocks $version' --notes-file NOTES"
