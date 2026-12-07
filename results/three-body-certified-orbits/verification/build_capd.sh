#!/usr/bin/env bash
# Descarga y compila CAPD::DynSys dentro de experimentos/P-006/capd/ (sin sudo, sin tocar el sistema).
# Requisitos: git, cmake >= 3.13, g++ (C++17), make, GMP y MPFR (cabeceras y bibliotecas). Boost no hace falta
# (solo lo usan los tests de CAPD, que no se compilan).
set -euo pipefail
cd "$(dirname "$0")"
COMMIT=37057e5899bccaa6cd5701057b7e6ea5e232ef8b   # CAPD 6.1.0, commit usado en los certificados
mkdir -p capd
if [ ! -d capd/src ]; then
  git clone https://github.com/CAPDGroup/CAPD.git capd/src
fi
git -C capd/src checkout -q "$COMMIT"
mkdir -p capd/build
cd capd/build
cmake ../src -DCAPD_ENABLE_MULTIPRECISION=ON -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$(cd .. && pwd)/install"
make -j"${JOBS:-10}"
make install
