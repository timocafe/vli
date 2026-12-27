#!/bin/sh
set -eu

if ! command -v docker >/dev/null 2>&1; then
    echo "Docker is not installed or not available in PATH." >&2
    exit 127
fi

cd "$(dirname "$0")/.."
docker build -t vli-cpu -f Dockerfile .
docker run --rm vli-cpu
