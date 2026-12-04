FROM debian:trixie-slim

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        build-essential libssl-dev attr file && \
    rm -rf /var/lib/apt/lists/*

RUN echo 'deb http://deb.debian.org/debian bullseye main' \
        > /etc/apt/sources.list.d/bullseye.list && \
    apt-get update && \
    apt-get install -y --no-install-recommends libssl1.1 && \
    rm /etc/apt/sources.list.d/bullseye.list && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY Makefile ./
COPY src/ ./src/
RUN make && install -m 755 keygen patcher /usr/local/bin/

WORKDIR /work
ENTRYPOINT ["/usr/local/bin/keygen"]