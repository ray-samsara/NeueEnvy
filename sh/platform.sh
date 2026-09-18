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


PLATFORM_OS_NAME=""
PLATFORM_OS_DISTRO_NAME=""

# get the os name
#
# possible return values:
#	darwin, linux, windows, unix
#
# notes:
#	if on OTHER unix, if uname exists, just return "unix"
if ! command -v uname >/dev/null 2>&1; then
	log "platform" "uname not found; cannot continue"
	exit 1
fi

case $(uname) in
	Darwin)
		PLATFORM_OS_NAME="darwin"
	;;
	Linux)
		PLATFORM_OS_NAME="linux"
	;;
	*MSYS_NT*)
		PLATFORM_OS_NAME="windows"
	;;
	*)
		PLATFORM_OS_NAME="unix"
	;;
esac		

# "source code is the best documentation"
if [[ "$PLATFORM_OS_NAME" == "linux" ]]; then
	source /etc/os-release
	PLATFORM_OS_DISTRO_NAME="$ID"
else
	log "$TAIL" "platform is not linux; can't give distro name"
	exit 1
fi


export PLATFORM_OS_NAME
export PLATFORM_OS_DISTRO_NAME