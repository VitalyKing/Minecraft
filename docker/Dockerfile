# --- Сборка режима -----------------------------------------------------------
FROM debian:bookworm-slim AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
        ca-certificates curl git cmake g++ make libc6-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . /src

# setup.sh достаёт pawncc и include-файлы, build.sh собирает .amx
RUN ./scripts/setup.sh && ./scripts/build.sh

# --- Рантайм -----------------------------------------------------------------
FROM debian:bookworm-slim AS runtime

# open.mp и SA-MP собраны под i386, поэтому нужен 32-битный рантайм.
RUN dpkg --add-architecture i386 \
    && apt-get update && apt-get install -y --no-install-recommends \
        ca-certificates curl tar \
        libc6:i386 libstdc++6:i386 \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --system --create-home --home-dir /opt/roleplay samp
WORKDIR /opt/roleplay

COPY --from=builder /src/server /opt/roleplay/server
COPY --from=builder /src/scripts /opt/roleplay/scripts

RUN chown -R samp:samp /opt/roleplay
USER samp

EXPOSE 7777/udp 7777/tcp
VOLUME ["/opt/roleplay/server/scriptfiles"]

ENTRYPOINT ["/opt/roleplay/scripts/run.sh"]
