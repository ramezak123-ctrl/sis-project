#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
trap 'echo "Operation failed at line $LINENO." >&2' ERR
trap 'exit 130' INT TERM
export image=ramezakkila/sis-project-app
owner=org.sis.project=ramezak123-ctrl

owned() {
    docker "$1" ls --filter "label=$owner" --format '{{.Name}}' 2>/dev/null | grep -Fxq "$2"
}

container_owned() {
    docker ps -a --filter "label=$owner" --format '{{.Names}}' | grep -Fxq "$1"
}

remove_containers() {
    for name in sis-app sis-db; do
        if container_owned "$name"; then
            docker stop "$name" >/dev/null
            docker rm "$name"
        fi
    done
}

load_config() {
    [[ -f .env ]] || { echo 'Create .env as described in INSTALL.md' >&2; exit 1; }
    local key value
    while IFS='=' read -r key value || [[ -n $key ]]; do
        case "$key" in
            POSTGRES_USER|POSTGRES_DB|POSTGRES_PASSWORD) export "$key=$value" ;;
            ''|'#'*) ;;
            *) echo 'Invalid .env key' >&2; exit 1 ;;
        esac
    done < .env
    : "${POSTGRES_PASSWORD:?Set a password in .env}" "${POSTGRES_DB:?}" "${POSTGRES_USER:?}"
    export PGUSER="$POSTGRES_USER" PGDATABASE="$POSTGRES_DB" PGPASSWORD="$POSTGRES_PASSWORD"
}
