#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

case "$(uname -s)" in
  Darwin)
    cc -O2 -shared -fPIC -o libmathx.dylib mathx.c
    cc -O2 -shared -fPIC -o libbattery.dylib battery.c \
       -framework IOKit -framework CoreFoundation
    cc -O2 -shared -fPIC -o libgrayscale.dylib grayscale.c
    ;;
  Linux)  cc -O2 -shared -fPIC -o libmathx.so    mathx.c ;;
  MINGW*|MSYS*|CYGWIN*) cc -O2 -shared -o mathx.dll mathx.c ;;
  *) echo "Unsupported OS: $(uname -s)" >&2; exit 1 ;;
esac

echo "Built native library in $(pwd)"
