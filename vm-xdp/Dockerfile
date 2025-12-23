FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    clang \
    llvm \
    gcc \
    make \
    pkg-config \
    libbpf-dev \
    libelf-dev \
    zlib1g-dev \
    linux-libc-dev \
    libc6-dev \
    iproute2 \
    iputils-ping \
    tcpdump \
    net-tools \
    ethtool \
    vim \
    curl \
    git \
    kmod \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /xdp

COPY xdp_ping.c .
COPY Makefile .

COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

CMD ["/entrypoint.sh"]
