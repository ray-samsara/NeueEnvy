#!/usr/bin/env bash

# TODO: replace this entire shell script with an actual makefile

set -e

if [[ ! -d ../build-envycore ]]; then
  echo "build envycore first"
  exit -1
fi

cp ../build-envycore/include/Envy.h ./Source/Envy.h
echo "synced ./Source/Envy.h with ../build-envycore/include/Envy.h"

mkdir -p ../build-envycmdline
c++ -Wall -Wextra -Wpedantic -I. -O0 -ggdb -c ./Source/Main.cc -o ../build-envycmdline/Main.o
c++ -Wall -Wextra -Wpedantic -I. -O0 -ggdb ../build-envycmdline/Main.o ../build-envycore/lib/envycore.a -o ../build-envycmdline/envy

echo "../build-envycmdline/envy"