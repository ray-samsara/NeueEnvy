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


set -e

TAIL="build-all"
PWD=$(pwd)
MAKE_FLAGS=""

source "$PWD/sh/logging.sh"
source "$PWD/sh/platform.sh"

# thanks, dylanaraps! (https://github.com/dylanaraps/pure-bash-bible#change-a-string-to-lowercase)
lower() {
    # Usage: lower "string"
    printf '%s\n' "${1,,}"
}

log "$TAIL" "using '$PLATFORM_OS_NAME' os; distro (if os is linux, otherwise blank) is '$PLATFORM_OS_DISTRO_NAME'"

if [[ "$PLATFORM_OS_DISTRO_NAME" == "debian" ]]; then
	log "$TAIL" "distro is debian; aliasing python as python3"
	MAKE_FLAGS="PYTHON_ALIAS=python3"
fi

log "$TAIL" "building library... (EnvyCore)"
cd EnvyCore/ && make -B "$MAKE_FLAGS"

log "$TAIL" "pwd is '$PWD'"
log "$TAIL" "building CLI... (EnvyCommandline)"
cd ../EnvyCommandline/ && ./build.sh