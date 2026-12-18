#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/common.sh"
docker ps -a --filter "label=$owner" --format 'table {{.Names}}\t{{.Status}}'
docker network ls --filter "label=$owner"
docker volume ls --filter "label=$owner"
if container_owned sis-db; then docker exec sis-db pg_isready -h 127.0.0.1; fi
