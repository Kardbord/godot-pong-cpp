#!/bin/bash

set -eo pipefail

usage() {
	cat <<EOF
${0##*/}

USAGE
${0##*/} [-h]

This is a helper script for building all CMake presets for this project,
including cross-compilation targets.

Cross-compile targets will fail if the appropriate toolchain is not present.

OPTIONS
  -h -- Prints this usage message.
EOF
}

# Check that all prerequisite tools are installed before doing any work.
check_dependencies() {
	local missing=0
	for tool in "$@"; do
		if ! command -v "${tool}" &>/dev/null; then
			echo "ERROR: prerequisite not found on PATH: ${tool}" >&2
			missing=1
		fi
	done
	return "${missing}"
}

check_dependencies cmake jq

pushd "$(dirname "${BASH_SOURCE[0]}")/.." >/dev/null

while getopts ":h" opt; do
	case "${opt}" in
	h)
		usage
		exit 0
		;;
	*)
		usage
		exit 1
		;;
	esac
done
shift $((OPTIND - 1))

PRESETS="$(jq -r '.buildPresets | .[].configurePreset' CMakePresets.json)" || {
	echo "ERROR: could not read preset list from CMakePresets.json (missing or invalid?)" >&2
	exit 1
}

for preset in ${PRESETS}; do
	cmake --preset "${preset}"
	cmake --build --preset "${preset}"
done
