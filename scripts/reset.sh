#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/common.sh"
[[ ${1:-} == --delete-data ]] || { echo 'Pass --delete-data to erase all students.' >&2; exit 2; }
scripts/stop.sh
if owned volume sis-data; then docker volume rm sis-data; fi
