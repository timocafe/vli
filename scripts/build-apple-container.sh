#!/bin/sh
set -eu

if ! command -v container >/dev/null 2>&1; then
    echo "Apple Container is not installed or not available in PATH." >&2
    exit 127
fi

cd "$(dirname "$0")/.."
container system status
container build --tag vli-cpu --file Containerfile .
container run --rm vli-cpu
