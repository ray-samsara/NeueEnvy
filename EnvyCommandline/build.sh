#!/usr/bin/env bash
# Copyright (c) 2026 Ray Samsara
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.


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