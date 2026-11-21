#!/usr/bin/env bash

set -euo pipefail

if [ "$#" -eq 1 ]; then 
    if [ "$1" = "clean" ]; then
        echo "---Cleaning---" >&2

        pros make clean

        echo "---Cleaned---" >&2
    else 
        echo "Error: unknown argument. Expected <clean:optional>" >&2
        exit 1
    fi
elif [ "$#" -gt 1 ]; then
    echo "Error: too many arguments. Expected <clean:optional>" >&2
    exit 1
fi

echo "---Making---" >&2

pros make

echo "---Made---" >&2