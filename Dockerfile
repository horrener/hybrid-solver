FROM ubuntu:20.04
ADD . /hybrid-solver
RUN apt-get update && \
    apt-get install -y --no-install-recommends make cmake g++ libboost-program-options-dev && \
    cd hybrid-solver && mkdir -p build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release -DCORE_ONLY=1 && make && \
    rm -rf /var/lib/apt/lists/*

# TODO: add make install and then remove all packages used for building (make cmake g++ libboost-program options) \
# TODO: to significantly reduce size of image. follow the scram example.
# TODO: the current problem is linking .so files to install hybrid-solver