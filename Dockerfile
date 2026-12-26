FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    cmake \
    curl \
    git \
    ninja-build \
    pkg-config \
    tar \
    unzip \
    zip \
    && rm -rf /var/lib/apt/lists/*

RUN git clone https://github.com/microsoft/vcpkg.git /opt/vcpkg \
    && /opt/vcpkg/bootstrap-vcpkg.sh -disableMetrics

ENV VCPKG_ROOT=/opt/vcpkg

WORKDIR /src
COPY . .

RUN cmake --preset linux-x64-headless-release \
    && cmake --build --preset linux-x64-headless-release --target server

RUN ldd /src/out/build/linux-x64-headless-release/apps/server/server \
    && ! ldd /src/out/build/linux-x64-headless-release/apps/server/server \
        | grep -iE 'libX11|libwayland|libGL|libEGL|libvulkan|libSDL|libasound'

FROM ubuntu:24.04 AS runtime

COPY --from=builder /src/out/build/linux-x64-headless-release/apps/server/server /usr/local/bin/suffer-server

ENTRYPOINT ["/usr/local/bin/suffer-server"]
