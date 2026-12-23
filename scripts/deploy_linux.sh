#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

cmake -S . -B build/linux -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/linux --parallel
cmake --install build/linux --prefix "$PWD/dist/linux"
echo "Запуск: dist/linux/bin/DeployDemo"
