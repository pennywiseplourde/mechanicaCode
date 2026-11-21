set -euo pipefail

if [ "$#" -eq 1 ]; then 
    if [ "$1" = "clean" ]; then
        echo "---Cleaning---" >&2

        pros make clean

        echo "---Cleaned---" >&2
    else 
        echo "Error: unknown argument" >&2
        exit 1
    fi
fi

echo "---Making---" >&2

pros make

echo "---Made---" >&2