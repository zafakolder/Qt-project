#!/usr/bin/env bash
# Deploy MiniTrello for Linux.
#
# Usage:
#   bash scripts/deploy_linux.sh [build_dir] [dist_dir]
#
# Defaults: build and dist/linux. The script builds a separate Release
# directory, copies the executable to dist/linux/bin and does not touch
# the existing debug build. Qt libraries are NOT bundled by this script:
# install Qt via the package manager (qt6-base-dev) or use linuxdeployqt
# (the commented block at the bottom).
set -euo pipefail

BUILD_DIR="${1:-build}"
DIST_DIR="${2:-dist/linux}"

cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --parallel

rm -rf "$DIST_DIR"
mkdir -p "$DIST_DIR/bin"
cp "$BUILD_DIR/MiniTrello" "$DIST_DIR/bin/"

echo "Deployment tree is ready: $DIST_DIR"
echo "Run: $DIST_DIR/bin/MiniTrello"

# Optional step: bundle Qt dependencies with a third-party tool.
# linuxdeployqt --appdir AppDir \
#     --executable "$DIST_DIR/bin/MiniTrello" \
#     --desktop-file packaging/MiniTrello.desktop \
#     --icon-file icons/app.svg \
#     --plugin qt --output appimage
