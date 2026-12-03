#!/bin/usr/env bash

cmake -B build && cmake --build build -j && ./build/fallingsand
rm -rf build/
