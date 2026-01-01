#! /usr/bin/env bash

TARGET_NAME='mdp'
ROOT_DIR=$(pwd)

# Couleurs
GREEN='\033[0;32m'
RED='\033[0;31m'
BLUE='\033[0;34m'
NC='\033[0m'

echo -e "${BLUE}--- Compilation de ${TARGET_NAME} pour l'architecture $(uname -m) ---${NC}"

# 1. Nettoyage
rm -rf build target

qmake
make

strip target/${TARGET_NAME}

mv target/${TARGET_NAME} ./${TARGET_NAME}.linux-$(uname -m)

echo -e "${GREEN}--- Compilation terminé ! ---${NC}"
echo -e "Fichiers générés dans $ROOT_DIR/ :"
ls -lh "$ROOT_DIR/${TARGET_NAME}.linux-$(uname -m)"

rm -rf .qmake.stash Makefile build/ target/
