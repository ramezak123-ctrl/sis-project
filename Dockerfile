FROM ubuntu:26.04 AS build
RUN apt-get update && apt-get install -y --no-install-recommends g++ make cmake pkg-config libpqxx-dev
WORKDIR /source
COPY . .
RUN cmake -G "Unix Makefiles" -S . -B build && cmake --build build -j2 && ctest --test-dir build --output-on-failure

FROM ubuntu:26.04
RUN apt-get update && apt-get install -y --no-install-recommends libpqxx-dev && rm -rf /var/lib/apt/lists/*
COPY --from=build /source/build/sis /source/build/integration /usr/local/bin/
USER 10001
CMD ["sis"]
