#!/usr/bin/env bash
set -euo pipefail

# s3_supermini 一键编译脚本（自包含：板型配置 + 汉化文件）
# 1. 复制 platformio.ini + myoptions.h 到仓库根目录
# 2. 部署汉化 JSON 到 src/locale/ 并重新生成 dsplocale.h / wwwlocale.h
# 3. pio run 编译

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"

echo "[INFO] 复制板型配置到仓库根目录 ..."
cp "$SCRIPT_DIR/platformio.ini" "$ROOT_DIR/platformio.ini"
cp "$SCRIPT_DIR/myoptions.h"    "$ROOT_DIR/myoptions.h"

echo "[INFO] 部署汉化文件 ..."
mkdir -p "$ROOT_DIR/src/locale/display" "$ROOT_DIR/src/locale/www"
cp "$SCRIPT_DIR/locale/display/zh_CN.json" "$ROOT_DIR/src/locale/display/zh_CN.json"
cp "$SCRIPT_DIR/locale/www/zh_CN.json"     "$ROOT_DIR/src/locale/www/zh_CN.json"

echo "[INFO] 重新生成 dsplocale.h / wwwlocale.h ..."
python3 "$ROOT_DIR/src/locale/make_dsplocale.py"
python3 "$ROOT_DIR/src/locale/make_wwwlocale.py"

echo "[INFO] 开始编译 ..."
cd "$ROOT_DIR"
pio run

echo "[INFO] 编译完成"
