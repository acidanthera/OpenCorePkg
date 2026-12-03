#!/bin/bash

#
# Verify an OpenCorePkg release.
#
# Checks that SHA256SUMS.txt.sig is a valid SSH signature of SHA256SUMS.txt
# made by a key listed in allowed_signers, then checks the downloaded release
# files against SHA256SUMS.txt.
#
# Usage: verify_release.tool [--all] <release-dir>
#   release-dir  Directory holding SHA256SUMS.txt, SHA256SUMS.txt.sig and the
#                downloaded release zips.
#   --all        Require every file listed in SHA256SUMS.txt to be present.
#

abort() {
  echo "ERROR: $1!"
  exit 1
}

usage() {
  echo "Usage: $(basename "$0") [--all] <release-dir>"
  exit 1
}

sha256() {
  if command -v shasum >/dev/null; then
    shasum -a 256 "$1" | cut -d ' ' -f 1
  else
    sha256sum "$1" | cut -d ' ' -f 1
  fi
}

# Must match sign_release.tool.
NAMESPACE="opencorepkg-release"

selfdir=$(cd "$(dirname "$0")" && pwd) || exit 1
signers="${selfdir}/allowed_signers"

all=0
if [ "$1" = "--all" ]; then
  all=1
  shift
fi
[ $# -eq 1 ] || usage

dir=$1
sums="${dir}/SHA256SUMS.txt"
sig="${sums}.sig"

command -v ssh-keygen >/dev/null || abort "ssh-keygen is missing"
[ -f "${sums}" ] || abort "${sums} is missing"
[ -f "${sig}" ] || abort "${sig} is missing, this release is not signed"
grep -Eqv '^[[:space:]]*(#|$)' "${signers}" || abort "${signers} lists no keys"

principal=$(ssh-keygen -Y find-principals -s "${sig}" -f "${signers}" | head -n 1)
[ -n "${principal}" ] || abort "SHA256SUMS.txt is not signed by a key listed in allowed_signers"
ssh-keygen -Y verify -f "${signers}" -I "${principal}" -n "${NAMESPACE}" -s "${sig}" < "${sums}" \
  || abort "SHA256SUMS.txt signature is not valid"

listed=""
checked=0
while read -r hash name; do
  [ -n "${hash}" ] || continue
  name=${name#\*}
  [[ "${hash}" =~ ^[0-9a-f]{64}$ ]] || abort "Malformed line in SHA256SUMS.txt"
  [[ "${name}" =~ ^[A-Za-z0-9._-]+$ ]] || abort "Unexpected file name ${name} in SHA256SUMS.txt"
  listed="${listed}${name}"$'\n'

  if [ ! -f "${dir}/${name}" ]; then
    [ "${all}" = "1" ] && abort "${name} is listed in SHA256SUMS.txt but missing"
    continue
  fi

  [ "$(sha256 "${dir}/${name}")" = "${hash}" ] || abort "${name} does not match SHA256SUMS.txt"
  echo "OK: ${name}"
  checked=$((checked + 1))
done < "${sums}"

for file in "${dir}"/*.zip; do
  [ -f "${file}" ] || continue
  name=$(basename "${file}")
  printf '%s' "${listed}" | grep -Fxq "${name}" || abort "${name} is not listed in SHA256SUMS.txt"
done

[ "${checked}" -gt 0 ] || abort "No file listed in SHA256SUMS.txt was found in ${dir}"

echo "Release verified, signed by ${principal}."
