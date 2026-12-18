#!/usr/bin/env bash
set -euo pipefail
# shellcheck source=scripts/common.sh
source "$(dirname "${BASH_SOURCE[0]}")/common.sh"
load_config
docker info >/dev/null
docker build -t "$image:latest" -t "$image:v1.0" .
if ! owned network sis-net; then
    docker network create --driver bridge --internal --label "$owner" sis-net
fi
if ! owned volume sis-data; then
    if docker volume inspect sis-data >/dev/null 2>&1; then
        echo 'Existing volume belongs to another project.' >&2
        exit 1
    fi
    docker volume create --label "$owner" sis-data
fi
if container_owned sis-db; then
    docker start sis-db >/dev/null
else
    docker run -d --name sis-db --label "$owner" --network sis-net \
        -v sis-data:/var/lib/postgresql -e POSTGRES_USER -e POSTGRES_DB \
        -e POSTGRES_PASSWORD postgres:latest
fi
for attempt in {1..60}; do
    if docker exec sis-db pg_isready -h 127.0.0.1 -U "$PGUSER" -d "$PGDATABASE" -q; then
        break
    fi
    if (( attempt == 60 )); then echo 'Database timeout' >&2; exit 1; fi
    sleep 1
done
if container_owned sis-app; then docker rm -f sis-app >/dev/null; fi
docker run -d --name sis-app --label "$owner" --network sis-net \
    -e PGHOST=sis-db -e PGUSER -e PGDATABASE -e PGPASSWORD "$image:latest" sleep infinity
printf 'quit\n' | docker exec -i sis-app sis
echo 'Ready. Run docker exec -it sis-app sis'
