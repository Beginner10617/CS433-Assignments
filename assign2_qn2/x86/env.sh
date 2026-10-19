#!/bin/bash

set -e

if ! docker info >/dev/null 2>&1; then
    echo "Starting Docker Desktop..."
    open -a Docker
fi

until docker info >/dev/null 2>&1; do
    sleep 2
done

IMAGE="local/assignment-x86:dev"

# Start the x86-64 development container.
docker run --rm -it \
    --platform linux/amd64 \
    --name graph-x86 \
    -v "$PWD:/work" \
    -w /work \
    "$IMAGE" \
    /bin/bash
