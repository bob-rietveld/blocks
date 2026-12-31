#!/bin/sh
# Plays updates of the Blocks.app in this folder, on copies in a folder of its own: a good one, and ones that
# have to be refused. Signs them with certificates made for this, in a keychain that is thrown away again.
set -eu
cd "$(dirname "$0")/.."
[ -d Blocks.app ] || { echo "Run build.sh first." >&2; exit 1; }
work="$(mktemp -d /tmp/blocks-update.XXXXXX)"
chain="$work/try.keychain-db"
server=""
security list-keychains -d user | sed 's/^ *"//; s/"$//' > "$work/chains"
back() {
    [ -z "$server" ] || kill "$server" 2>/dev/null || true
    set --
    while IFS= read -r c; do set -- "$@" "$c"; done < "$work/chains"
    security list-keychains -d user -s "$@"
    security delete-keychain "$chain" 2>/dev/null || true
    rm -rf "$work"
}
trap back EXIT
trap 'exit 1' INT TERM

security create-keychain -p try "$chain"
security unlock-keychain -p try "$chain"
certificate() {
    printf '[req]\ndistinguished_name=n\nx509_extensions=e\nprompt=no\n[n]\nCN=%s\n[e]\nbasicConstraints=critical,CA:false\nkeyUsage=critical,digitalSignature\nextendedKeyUsage=critical,codeSigning\n' "$1" > "$work/c.cnf"
    /usr/bin/openssl req -x509 -newkey rsa:2048 -nodes -days 2 -config "$work/c.cnf" -keyout "$work/k.pem" -out "$work/c.pem" 2>/dev/null
    /usr/bin/openssl pkcs12 -export -inkey "$work/k.pem" -in "$work/c.pem" -out "$work/c.p12" -passout pass:try
    security import "$work/c.p12" -k "$chain" -P try -T /usr/bin/codesign >/dev/null
    /usr/bin/openssl x509 -in "$work/c.pem" -noout -fingerprint -sha1 | sed 's/.*=//; s/://g'
}
ours="$(certificate 'Blocks try, ours')"
other="$(certificate 'Blocks try, somebody else')"
security set-key-partition-list -S apple-tool:,apple:,codesign: -s -k try "$chain" >/dev/null 2>&1
set -- "$chain"
while IFS= read -r c; do set -- "$@" "$c"; done < "$work/chains"
security list-keychains -d user -s "$@"

sign() { codesign --force --sign "$1" --keychain "$chain" "$2" 2>/dev/null; }
version() { /usr/libexec/PlistBuddy -c 'Print CFBundleShortVersionString' "$1/Contents/Info.plist"; }
now="$(version Blocks.app)"

# offer CERTIFICATE VERSION-INSIDE VERSION-SAID: puts a release on the server.
mkdir "$work/www"
offer() {
    rm -rf "$work/www"/* "$work/new"; mkdir "$work/new"
    cp -R Blocks.app "$work/new/Blocks.app"
    /usr/libexec/PlistBuddy -c "Set CFBundleShortVersionString $2" "$work/new/Blocks.app/Contents/Info.plist"
    sign "$1" "$work/new/Blocks.app"
    [ -z "${spoil:-}" ] || echo spoiled >> "$work/new/Blocks.app/Contents/Resources/help/blocks.md"
    ditto -c -k --keepParent "$work/new/Blocks.app" "$work/www/Blocks-$3.zip"
    printf '{"version":"%s","file":"Blocks-%s.zip","sha256":"%s","size":%s,"macos":"%s"}\n' "$3" "$3" \
        "$(shasum -a 256 "$work/www/Blocks-$3.zip" | cut -c1-64)" "$(stat -f %z "$work/www/Blocks-$3.zip")" "${macos:-15.0}" > "$work/www/latest.json"
}
port=$((20000 + $$ % 20000))
/usr/bin/python3 -m http.server "$port" --bind 127.0.0.1 --directory "$work/www" >/dev/null 2>&1 &
server=$!

# play NAME CERTIFICATE EXPECTED-VERSION [PREFS]: opens a copy of this version, waits, quits, and looks which one is there.
failed=0
play() {
    rm -rf "$work/apps" "$work/pages"; mkdir -p "$work/apps" "$work/pages/settings"
    cp -R Blocks.app "$work/apps/Blocks.app"
    sign "$2" "$work/apps/Blocks.app"
    [ -z "${4:-}" ] || printf '%s' "$4" > "$work/pages/settings/prefs.json"
    # The other addresses keep it away from the keychain and from Substance.
    BLOCKS_FOLDER="$work/pages" BLOCKS_R_FOLDER="$work/r" BLOCKS_SUBSTANCE_URL="http://127.0.0.1:1" BLOCKS_TEST_URL="http://127.0.0.1:1" BLOCKS_TEST_KEY=none \
        BLOCKS_TEST_UPDATE_URL="http://127.0.0.1:$port/latest.json" \
        "$work/apps/Blocks.app/Contents/MacOS/blocks" --headless-render "${PICTURE:-$work/end.png}" --frames 9 'wait 11000' >/dev/null 2>"$work/err" || cat "$work/err"
    got="$(version "$work/apps/Blocks.app")"
    left="$(ls -A "$work/apps" | grep -v '^Blocks.app$' || true)"
    if [ "$got" = "$3" ] && [ -z "$left" ] && codesign --verify --deep --strict "$work/apps/Blocks.app"; then echo "ok    $1: $got"
    else echo "WRONG $1: $got, not $3. Beside it: ${left:-nothing}"; failed=1; fi
}
offer "$ours" 99.0.0 99.0.0
play "a new version" "$ours" 99.0.0
play "updates turned off" "$ours" "$now" '{"stale":true}'
play "a copy without a certificate" - "$now"
offer "$ours" "$now" "$now"
play "the same version" "$ours" "$now"
offer "$other" 99.0.0 99.0.0
play "signed by somebody else" "$ours" "$now"
offer - 99.0.0 99.0.0
play "not signed with a certificate" "$ours" "$now"
offer "$ours" "$now" 99.0.0
play "an old version that says it is new" "$ours" "$now"
spoil=1; offer "$ours" 99.0.0 99.0.0; spoil=""
play "changed after signing" "$ours" "$now"
offer "$ours" 99.0.0 99.0.0; echo more >> "$work/www/Blocks-99.0.0.zip"
play "another file than was promised" "$ours" "$now"
macos=99.0; offer "$ours" 99.0.0 99.0.0; macos=""
play "a version for a newer macOS" "$ours" "$now"
exit "$failed"
