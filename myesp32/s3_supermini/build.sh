#!/usr/bin/env bash
set -euo pipefail

# s3_supermini 一键编译脚本（自包含：板型配置 + 汉化文件）
# 1. 复制 platformio.ini + myoptions.h 到仓库根目录
# 2. 部署汉化 JSON 到 src/locale/ 并重新生成 dsplocale.h / wwwlocale.h
# 3. pio run 编译

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"

# PlatformIO 核心目录固定到移动硬盘，避免工具链下载到 ~/.platformio 占满系统盘
export PLATFORMIO_CORE_DIR="/mnt/sdb1/esp32/env/.platformio"
mkdir -p "$PLATFORMIO_CORE_DIR"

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
PIO_BIN="/mnt/sdb1/esp32/env/python/bin/pio"
if [ ! -x "$PIO_BIN" ]; then PIO_BIN="pio"; fi
"$PIO_BIN" run

echo "[INFO] 生成 LittleFS 文件系统镜像（WebUI，烧录到 0x3A5000）..."
"$PIO_BIN" run -e s3_supermini -t buildfs

echo "[INFO] 归档固件到 out/4m/ ..."
mkdir -p "$ROOT_DIR/out/4m"
FIRMWARE="$ROOT_DIR/.pio/build/s3_supermini/firmware.bin"
if [ -f "$FIRMWARE" ]; then
  # 统一命名：前缀 ehradio-cn + 烧录地址（4 个分区地址各不相同）
  cp "$ROOT_DIR/.pio/build/s3_supermini/bootloader.bin" "$ROOT_DIR/out/4m/ehradio-cn-0x0-bootloader.bin"
  cp "$ROOT_DIR/.pio/build/s3_supermini/partitions.bin" "$ROOT_DIR/out/4m/ehradio-cn-0x8000-partitions.bin"
  cp "$FIRMWARE" "$ROOT_DIR/out/4m/ehradio-cn-0x10000-firmware.bin"
  cp "$ROOT_DIR/.pio/build/s3_supermini/littlefs.bin" "$ROOT_DIR/out/4m/ehradio-cn-0x3A5000-littlefs.bin"
  # 清理旧命名/重复地址归档
  rm -f "$ROOT_DIR/out/4m/s3_supermini.bin" "$ROOT_DIR/out/4m/bootloader.bin" \
        "$ROOT_DIR/out/4m/partitions.bin" "$ROOT_DIR/out/4m/ehradio-cn-0x10000-s3_supermini.bin"
  ls -la "$ROOT_DIR/out/4m/"
else
  echo "[WARN] 未找到固件 $FIRMWARE"
fi

echo "[INFO] 生成全量包并复制到 666/ ..."
ESPTOOL="$PLATFORMIO_CORE_DIR/packages/tool-esptool/esptool"
PY_BIN="/mnt/sdb1/esp32/env/python/bin/python3.12"
if [ ! -x "$ESPTOOL" ] || [ ! -x "$PY_BIN" ]; then
  echo "[WARN] esptool 或 python 环境缺失，跳过全量包生成"
else
  DEST666="/mnt/sdb1/esp32/666"
  mkdir -p "$DEST666"
  # 统一命名：前缀 ehradio-cn + 烧录地址 + 短标识；固定不按日期改，只保留最新全量包
  MERGED="$DEST666/ehradio-cn-0x0-full.bin"
  rm -f "$DEST666"/ehradio-cn-20261225.bin
  "$ESPTOOL" --chip esp32s3 merge-bin -o "$MERGED" \
    0x0 "$ROOT_DIR/.pio/build/s3_supermini/bootloader.bin" \
    0x8000 "$ROOT_DIR/.pio/build/s3_supermini/partitions.bin" \
    0x10000 "$ROOT_DIR/.pio/build/s3_supermini/firmware.bin"
  # 填充到 4MB（4194304 字节），方便整片刷写
  "$PY_BIN" -c "
import os
sz = os.path.getsize('$MERGED')
if sz < 4194304:
    with open('$MERGED','ab') as f: f.write(b'\xff'*(4194304-sz))
    print(f'[INFO] 全量包已填充到 4MB（原 {sz} 字节）')
else:
    print(f'[WARN] 全量包 {sz} 字节已超 4MB')
"
  ls -la "$DEST666"/ehradio-cn-*.bin
fi

echo "[INFO] 编译完成"
