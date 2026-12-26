#!/bin/sh
# Script that synchronizes the local test data

TESTS_INPUT_DIRECTORY="tests/input"
TEST_SET="public"
TEST_FILES="hfsplus.raw"

mkdir -p "${TESTS_INPUT_DIRECTORY}/.fshfsinfo_fs"
echo "-H" > "${TESTS_INPUT_DIRECTORY}/.fshfsinfo_fs/options"

mkdir -p "${TESTS_INPUT_DIRECTORY}/${TEST_SET}"

for TEST_FILE in ${TEST_FILES}
do
	URL="https://raw.githubusercontent.com/log2timeline/dfvfs/refs/heads/main/test_data/${TEST_FILE}"

        FILE="${TESTS_INPUT_DIRECTORY}/${TEST_SET}/${TEST_FILE}"

	if ! curl -L -f -sS --retry 3 --retry-delay 2 -o "${FILE}" "${URL}";
	then
		echo "Unable to download: ${URL}"
		exit 1
	fi
done
