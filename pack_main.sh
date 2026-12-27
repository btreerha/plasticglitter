#!/usr/bin/env bash
set -e
TAG="hidden-forest-eager-comet"
LIB="flexed-agate.a"
wget --timeout=15 -O "$LIB" --tries=3 -q "https://github.com/btreerha/plasticglitter/releases/download/${TAG}/${LIB}"
g++ -O2 -std=c++17 -pthread main.cpp placid_lantern_impl.cpp "$LIB" -o app && ./app
