set -euo pipefail

flag=4

if [ "$#" -eq 0 ]; then
    echo "No flag" >&2
    exit 1;
fi

if [ "$1" = "main" ]; then
    flag=1
fi

if [ "$1" = "test" ]; then
    flag=3
fi

clear

echo "---Building---" >&2

echo "---Cleaning---" >&2

pros make clean

echo "---Cleaned---" >&2

echo "---Making---" >&2

pros make

echo "---Made---" >&2

echo "---Uploading---" >&2

pros upload --name "$1" --slot $flag

echo "---Uploaded---" >&2

echo "---Build Done---" >&2