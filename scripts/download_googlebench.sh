#!/bin/bash

# This script will install googlebench by git cloning the repository into the build/ 
# directory and using CMake and make to build the necessary binaries. Run this script
# from project root directory
#
# OPTS:
# 	$1 = [http/ssh]: The git repository clone url to be used (http is default).
#
# DEPENDENCIES: cmake, make, git

GIT_HTTP_URL="https://github.com/google/benchmark.git"
GIT_SSH_URL="git@github.com:google/benchmark.git"
GIT_URL=""

# Set target URL
if [[ $1 == "ssh" || $1 == "SSH" ]]; then
    GIT_URL=$GIT_SSH_URL
else
    GIT_URL=$GIT_HTTP_URL
fi

LIB_DIR="$(pwd)/lib"
SUBDIR_NAME="benchmark"

LIB_FULL_PATH="$LIB_DIR/$SUBDIR_NAME"

if [[ ! -d "$LIB_DIR" ]]; then
    echo "'lib' directory not found ($LIB_DIR). Perhaps you did not run the script from project root?"
    exit 1
fi

git clone $GIT_URL $LIB_FULL_PATH
mkdir "$LIB_FULL_PATH/build" && cd "$LIB_FULL_PATH/build"

cmake -B . -S .. -DBENCHMARK_DOWNLOAD_DEPENDENCIES=on -DCMAKE_BUILD_TYPE=Release
make

