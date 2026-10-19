FROM --platform=linux/amd64 gcc:12-bookworm

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        gdb \
        make \
        file \
        binutils \
        procps \
        coreutils && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /work

CMD ["/bin/bash"]
