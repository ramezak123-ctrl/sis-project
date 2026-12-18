#!/usr/bin/env bash
set -euo pipefail
# shellcheck source=scripts/common.sh
source "$(dirname "${BASH_SOURCE[0]}")/common.sh"
[[ ${1:-} == --publish ]] || { echo 'Explicit --publish required.' >&2; exit 2; }
docker push "$image:v1.0"
docker push "$image:latest"
