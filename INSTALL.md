# Install and verify

## Container setup

Use Linux with Bash, Docker Engine, OpenSSL and ShellCheck. Confirm that docker info succeeds as your user. Run from the repository root. A fresh checkout needs a local configuration file. Skip the generation block if .env already exists.

```bash
if [ ! -e .env ]; then
  (umask 077
   sed "s/^POSTGRES_PASSWORD=.*/POSTGRES_PASSWORD=$(openssl rand -hex 32)/" .env.example > .env)
fi
shellcheck -x -P scripts scripts/*.sh
scripts/start.sh
scripts/start.sh
scripts/status.sh
docker exec -e SIS_INTEGRATION=1 sis-app integration
docker exec -it sis-app sis
```

Use simple KEY=value lines without quotes or spaces around the equals sign. Keep .env private. Changing the file does not rotate an initialized database password. Restore matching settings if authentication fails. Docker administrators can inspect container environment variables.

The first build downloads Ubuntu packages and postgres:latest. The volume mounts at /var/lib/postgresql for PostgreSQL 18 and later. Check major versions before upgrading an existing volume. Back up data before migrations. If Docker denies access, use an authorized Docker host. Never make the socket world writable.

## Native build

On Ubuntu 26.04 install g++, cmake, pkg-config, libpqxx-dev (7.10) and shellcheck. Run these commands with CMake 3.20 or newer.

```bash
cmake -S . -B build
cmake --build build -j2
ctest --test-dir build --output-on-failure
```

The default suite skips postgres_crud. For a separate local PostgreSQL test database configure PGHOST, PGUSER, PGDATABASE and a private libpq password file. The role must be able to create a schema. Run SIS_INTEGRATION=1 ctest --test-dir build -R postgres_crud --output-on-failure. Run ./build/sis with the same connection settings for the CLI. The Docker database has no exposed port.
