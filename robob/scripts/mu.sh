#!/usr/bin/env bash

set -euo pipefail

if [ "$#" -eq 0 ]; then
    echo "Error: no flags. Expected <name> <slot:optional>" >&2
    exit 1
elif [ "$#" -ge 3 ]; then
    echo "Error: Too many arguments. Expected <name> <slot:optional>" >&2
    exit 1
fi

clear

echo "---Building---" >&2

# make command

/home/king/vex/robob/scripts/make.sh clean

# upload command

if [ "$#" -eq 1 ]; then
    /home/king/vex/robob/scripts/upload.sh "$1"
elif [ "$#" -eq 2 ]; then
    /home/king/vex/robob/scripts/upload.sh "$1" "$2"
fi

echo "---Build Done---" >&2