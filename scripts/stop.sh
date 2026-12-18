#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/common.sh"
docker info >/dev/null
remove_containers
if owned network sis-net; then docker network rm sis-net; fi
