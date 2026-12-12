#!/bin/bash
mkdir -p web
STB_DIR=$(dirname $(dirname $(find . -name "stb_image.h" | head -n 1)))

em++ Games/Sandbox/main.cpp $(find Engine/src -name "*.cpp") \
  -I . -I Engine/include -I Games/Sandbox -I "$STB_DIR" \
  -std=c++17 -Wno-nonportable-include-path \
  -s USE_GLFW=3 -s USE_WEBGL2=1 -s FULL_ES3=1 -s ALLOW_MEMORY_GROWTH=1 \
  --preload-file Games/Sandbox/assets@/assets \
  -o web/index.html

cd web && zip -r ../JanKenBlind-Web.zip . && cd ..
echo "¡Exportado a JanKenBlind-Web.zip!"