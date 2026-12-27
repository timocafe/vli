FROM debian:stable-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    libgmp-dev \
    libgtest-dev \
    libomp-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
COPY . /workspace

RUN cmake -S . -B build-container \
    -DVLI_COMPILE_GPU=OFF \
    -DVLI_COMPILE_METAL=OFF \
    -DVLI_COMPILE_BENCHMARK=ON \
    -DVLI_TESTS=ON \
    -DVLI_MAIN=OFF \
    && cmake --build build-container -j2

CMD ["ctest", "--test-dir", "build-container", "-E", "fuzz_test", "--output-on-failure"]
