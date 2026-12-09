#!/usr/bin/env bash

set -euo pipefail

flag=4
name="program"

if [ "$#" -eq 0 ]; then
    echo "Error: No flags. Expected <name> <slot:optional>" >&2
    exit 1
fi

if [ "$1" = "main" ]; then
    flag=1
    name="main"
elif [ "$1" = "test" ]; then
    flag=2
    name="test"
elif [ "$1" = "extra" ]; then
    flag=3
    name="extra"
else 
    if [ "$#" -eq 2 ]; then
        flag="$2"
        name="$1"
    else 
        echo "Error: not enough flags. Expected <name> <slot:optional>" >&2
        exit 1
    fi
fi

if [[ "$flag" =~ ^[1-8]$ ]]; then

    echo "---Uploading---" >&2

    pros upload --name "$name" --slot "$flag"

    echo "---Uploaded---" >&2
else 
    echo "Error: Invalid slot" >&2
    exit 1
fi