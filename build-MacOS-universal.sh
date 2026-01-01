#! /usr/bin/env bash

# Configuration
QT_INTEL_QMAKE="/usr/local/opt/qt@5/bin/qmake"
TARGET_NAME="mdp"
ROOT_DIR=$(pwd)
DEST_DIR="$ROOT_DIR/target"

# Couleurs
GREEN='\033[0;32m'
RED='\033[0;31m'
BLUE='\033[0;34m'
NC='\033[0m'

echo -e "${BLUE}--- Build Triple Mouture (Intel, ARM, Universel) ---${NC}"

# 1. Nettoyage
rm -rf build target
mkdir -p "$DEST_DIR"

# 2. Compilation Intel (x86_64)
echo -e "${BLUE}[1/4] Compilation Intel x86_64...${NC}"
mkdir -p build/intel && cd build/intel
$QT_INTEL_QMAKE ../../$TARGET_NAME.pro QMAKE_APPLE_DEVICE_ARCHS=x86_64
make -j$(sysctl -n hw.ncpu)
# Récupération et renommage
[ -f "../../target/$TARGET_NAME" ] && BIN_INTEL="../../target/$TARGET_NAME" || BIN_INTEL="target/$TARGET_NAME"
mv "$BIN_INTEL" "$ROOT_DIR/${TARGET_NAME}.apple-x86_64"
strip "$ROOT_DIR/${TARGET_NAME}.apple-x86_64" # Allègement du binaire

# 3. Compilation Apple Silicon (arm64)
echo -e "${BLUE}[2/4] Compilation ARM64 (Cross-compile)...${NC}"
cd "$ROOT_DIR"
mkdir -p build/arm64 && cd build/arm64
$QT_INTEL_QMAKE ../../$TARGET_NAME.pro QMAKE_APPLE_DEVICE_ARCHS=arm64
make -j$(sysctl -n hw.ncpu)
# Récupération et renommage
[ -f "../../target/$TARGET_NAME" ] && BIN_ARM="../../target/$TARGET_NAME" || BIN_ARM="target/$TARGET_NAME"
mv "$BIN_ARM" "$ROOT_DIR/${TARGET_NAME}.apple-arm64"

# 4. Patch et Strip du binaire ARM
echo -e "${BLUE}[3/4] Correction des chemins et Strip du binaire ARM...${NC}"
cd "$ROOT_DIR"
TARGET_ARM="$ROOT_DIR/${TARGET_NAME}.apple-arm64"
# Correction @@HOMEBREW_PREFIX@@
DEPENDENCIES=$(otool -L "$TARGET_ARM" | grep "@@HOMEBREW_PREFIX@@" | awk '{print $1}')
for DEP in $DEPENDENCIES; do
    NEW_DEP=$(echo "$DEP" | sed "s|@@HOMEBREW_PREFIX@@|/opt/homebrew|g")
    install_name_tool -change "$DEP" "$NEW_DEP" "$TARGET_ARM"
done
strip "$TARGET_ARM"

# 5. Création de la version Universelle (Fusion)
echo -e "${BLUE}[4/4] Fusion Universelle (Lipo)...${NC}"
lipo -create "$ROOT_DIR/${TARGET_NAME}.apple-x86_64" "$ROOT_DIR/${TARGET_NAME}.apple-arm64" -output "$ROOT_DIR/${TARGET_NAME}.apple-uni"

echo -e "${GREEN}--- Build terminé ! ---${NC}"
echo -e "Fichiers générés dans $ROOT_DIR/ :"
ls -lh "$ROOT_DIR/${TARGET_NAME}.apple"*
echo -e "\n${BLUE}Vérification des architectures :${NC}"
file "$ROOT_DIR/${TARGET_NAME}.apple"*

rm -rfv build/ target/
