#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build"

cmake -S "${ROOT_DIR}" -B "${BUILD_DIR}" -DCMAKE_INSTALL_PREFIX=/usr -DBUILD_TESTING=ON
cmake --build "${BUILD_DIR}" -j"$(nproc)"
ctest --test-dir "${BUILD_DIR}" --output-on-failure
sudo cmake --install "${BUILD_DIR}"

echo
echo "Instalado correctamente. Si Plasma ya estaba abierto, reinicia el servicio con:"
echo "  systemctl --user restart plasma-plasmashell.service"
