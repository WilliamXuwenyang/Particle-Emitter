#!/usr/bin/env bash
trap fail ERR
MAIN_FILE="./particle.cpp"
FLAGS="-lraylib --std=c++17 -o particle.out"

fail() {
    echo "Failed to build" >&2
}
build(){
    if command -v clang++ >/dev/null 2>&1; then
        clang++ $MAIN_FILE $FLAGS   
    elif command -v g++ >/dev/null 2>&1; then
        g++ $MAIN_FILE $FLAGS
    else
        echo "No toolchain" >&2
        fail
    fi
}
build