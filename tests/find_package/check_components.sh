#!/bin/sh
# Installs each component of an aonyx build tree with only the components it
# requires, then configures and builds a consumer against that prefix.
#
# usage: check_components.sh <aonyx-build-dir> <work-dir> [cmake-args...]
set -eu

build_dir=$1
mkdir -p "$2"
work_dir=$(cd "$2" && pwd) # CMAKE_PREFIX_PATH needs an absolute path
shift 2
source_dir=$(dirname "$0")

no_http_deps="-DCMAKE_DISABLE_FIND_PACKAGE_Boost=ON -DCMAKE_DISABLE_FIND_PACKAGE_OpenSSL=ON"
no_json="-DCMAKE_DISABLE_FIND_PACKAGE_nlohmann_json=ON"

# check <component> <installed components> <consumer cmake args> [cmake-args...]
check() {
    component=$1
    installed=$2
    consumer_args=$3
    shift 3

    echo "== $component (installed: $installed)"
    prefix=$work_dir/$component/prefix
    for name in $installed; do
        cmake --install "$build_dir" --prefix "$prefix" --component "aonyx_$name"
    done
    # shellcheck disable=SC2086 # consumer_args is a list of flags
    cmake -S "$source_dir" -B "$work_dir/$component/build" -G Ninja \
        -DCMAKE_PREFIX_PATH="$prefix" \
        -DAONYX_TEST_COMPONENTS="$component" \
        $consumer_args "$@"
    cmake --build "$work_dir/$component/build"
}

check util "package util" "$no_http_deps $no_json" "$@"
check css "package util css" "$no_http_deps $no_json" "$@"
check dom "package util css dom" "$no_http_deps $no_json" "$@"
check http "package http" "$no_json" "$@"
check aonyx "package util css dom http aonyx" "" "$@"
