#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=../dist/qdc-apn
mkdir -p "$out"
for name in profile auto; do
    "$ZIG" build-exe -target arm-linux-gnueabi.2.17 -O ReleaseSmall \
        -lc -ldl -fno-compiler-rt -fPIE -fstrip -fstack-protector \
        -z relro -z lazy -z max-page-size=4096 -z common-page-size=4096 \
        --gc-sections -femit-bin="$out/$name" \
        -cflags -std=c11 -Wall -Wextra -Werror -- "$name.c"
done
for name in start stock-start worker web bootctl; do
    sh -n "$name"
    cp "$name" "$out/$name"
done
(cd "$out"; chmod 700 profile auto start stock-start worker web bootctl
 shasum -a 256 profile auto start stock-start worker web bootctl >sha256sums)
