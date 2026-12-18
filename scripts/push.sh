#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/common.sh"
[[ ${1:-} == --publish ]] || { echo 'Explicit --publish required.' >&2; exit 2; }
docker push "$image:v1.0"
docker push "$image:latest"
