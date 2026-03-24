FROM debian:bookworm-slim

RUN apt-get update \
    && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        build-essential \
        gcc-mingw-w64-x86-64 \
        make \
        qemu-system-x86 \
        ovmf \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace/Piano-OS

CMD ["make", "build"]
