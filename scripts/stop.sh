#!/usr/bin/env bash
set -euo pipefail
# shellcheck source=scripts/common.sh
source "$(dirname "${BASH_SOURCE[0]}")/common.sh"
docker info >/dev/null
remove_containers
if owned network sis-net; then docker network rm sis-net; fi
