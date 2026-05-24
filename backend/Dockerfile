# Stage 1 - builder
FROM ubuntu:22.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    cmake git ninja-build pkg-config libssl-dev uuid-dev \
    zlib1g-dev libjsoncpp-dev libpq-dev libbrotli-dev wget curl \
    build-essential libhiredis-dev

# Clone and build Drogon
RUN git clone --recursive https://github.com/drogonframework/drogon.git -b v1.9.5 /drogon
WORKDIR /drogon/build
RUN cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_POSTGRESQL=ON -DBUILD_REDIS=ON && \
    ninja install

WORKDIR /app
COPY CMakeLists.txt .
COPY src ./src

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build -j$(nproc)

# Stage 2 - runtime
FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    libssl3 libpq5 libhiredis0.14 uuid-runtime libjsoncpp25 libbrotli1 zlib1g && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=builder /app/build/fleet-backend ./fleet-backend
COPY config ./config

EXPOSE 8080

CMD ["./fleet-backend"]
