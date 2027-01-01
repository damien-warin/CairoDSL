
FROM ubuntu:26.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    git \
    flex \
    bison \
    cproto \
    python3 \
    python3-cairosvg \
    python3-numpy \
    python3-pil \
    pkg-config \
    ca-certificates \
    dpkg-dev \
    file \
    libxml2-dev \
    libcairo2-dev \
    libsdl2-dev \
    librsvg2-dev \
    libb64-dev \
    uthash-dev \
    qt6-base-dev \
    qt6-svg-dev \
    qt6-tools-dev \
    qt6-tools-dev-tools \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

CMD ["/bin/bash"]

