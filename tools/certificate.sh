#!/bin/sh
# Makes a certificate in your keychain that build.sh signs Blocks with, so macOS sees every build as the same app.
# It is only for this Mac: it doesn't make Blocks trusted on another one, and no trust settings are changed.
set -eu
umask 077
name="Blocks signing on this Mac"
if security find-identity -p codesigning | grep -q "\"$name\""; then echo "The certificate is there already."; exit 0; fi
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
cat > "$work/c.cnf" <<P
[req]
distinguished_name=d
x509_extensions=x
prompt=no
[d]
CN=$name
[x]
basicConstraints=critical,CA:false
keyUsage=critical,digitalSignature
extendedKeyUsage=critical,codeSigning
P
/usr/bin/openssl req -x509 -newkey rsa:2048 -nodes -days 3650 -config "$work/c.cnf" -keyout "$work/k.pem" -out "$work/c.pem" 2>/dev/null
/usr/bin/openssl rand -hex 16 > "$work/pass"
/usr/bin/openssl pkcs12 -export -inkey "$work/k.pem" -in "$work/c.pem" -out "$work/i.p12" -passout "file:$work/pass" -name "$name"
security import "$work/i.p12" -P "$(cat "$work/pass")" -T /usr/bin/codesign
