set -euo pipefail

flag=3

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

echo "---Uploading---" >&2

pros upload --name "$1" --slot $flag

echo "---Uploaded---" >&2