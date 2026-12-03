#!/bin/bash

#
# Sign SHA256SUMS.txt of an OpenCorePkg release with an SSH key.
#
# Creates <release-dir>/SHA256SUMS.txt.sig. The signature is kept only if the
# whole release then passes verify_release.tool --all, so the key has to be
# listed in allowed_signers and every listed zip has to be present and match.
#
# Usage: sign_release.tool <release-dir> <key>
#   release-dir  Directory holding SHA256SUMS.txt and all release zips.
#   key          SSH private key, or the public key of a key held by
#                ssh-agent or a FIDO token.
#

abort() {
  echo "ERROR: $1!"
  exit 1
}

# Must match verify_release.tool.
NAMESPACE="opencorepkg-release"

selfdir=$(cd "$(dirname "$0")" && pwd) || exit 1

if [ $# -ne 2 ]; then
  echo "Usage: $(basename "$0") <release-dir> <key>"
  exit 1
fi

dir=$1
key=$2
sums="${dir}/SHA256SUMS.txt"
sig="${sums}.sig"

command -v ssh-keygen >/dev/null || abort "ssh-keygen is missing"
[ -f "${sums}" ] || abort "${sums} is missing"
[ -f "${key}" ] || abort "${key} is missing"

rm -f "${sig}" || exit 1
ssh-keygen -Y sign -f "${key}" -n "${NAMESPACE}" "${sums}" || abort "Failed to sign SHA256SUMS.txt"

if ! "${selfdir}/verify_release.tool" --all "${dir}"; then
  rm -f "${sig}"
  abort "Signed release does not verify, ${sig} was removed"
fi
