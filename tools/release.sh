#!/bin/sh
# Builds the app and packs it as Blocks-VERSION.zip in this folder. It doesn't put it anywhere.
set -eu
cd "$(dirname "$0")/.."
./build.sh
version="$(/usr/libexec/PlistBuddy -c 'Print CFBundleShortVersionString' Blocks.app/Contents/Info.plist)"
codesign --verify --deep --strict Blocks.app
ditto -c -k --keepParent Blocks.app "Blocks-$version.zip"
ls -l "Blocks-$version.zip"
shasum -a 256 "Blocks-$version.zip"
