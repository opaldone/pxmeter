#!/bin/bash

cd $(dirname "${BASH_SOURCE[0]}")
declare pro=$("pwd")

declare proj=""
if [[ $pro =~ (.*\/)(.*) ]]; then
    proj=${BASH_REMATCH[2]}
fi

declare par=$1
declare CM="/mnt/terik/a_my/Qt/qt6/Tools/CMake/bin/cmake"
declare CML="/mnt/terik/a_my/Qt/qt6/6.12.0/gcc_64/lib/cmake/Qt6"

if [[ ! $par ]]; then
    clear

    if ! "$pro/bin/$proj"; then
        echo
        exit 1
    fi

    exit 0
fi

if [[ $par == "b" ]]; then
    clear

    if ! "$CM" --build "./mk" -j; then
        echo
        exit 1
    fi

    exit 0
fi

if [[ $par == "prep" ]]; then
    $CM \
    -DCMAKE_PREFIX_PATH="$CML" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -S "./src" \
    -B "./mk"
    exit 0
fi

if [[ $par == "cl" ]]; then
    rm -rf "./mk"
    rm -rf "./bin"
    exit 0
fi
