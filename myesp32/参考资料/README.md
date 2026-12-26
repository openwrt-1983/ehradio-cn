# 参考资料

本目录存放 xiaozhi-esp32-radio 项目需要学习的外部资料和学习笔记。

## 已学习要点（摘自仓库 docs/ 与 AGENTS.md）

- 新增板型必须走完整链：config.json → scripts/build.py →
  main/Kconfig.projbuild → main/CMakeLists.txt → board source/config.h
- 板型目录必须是厂商子目录结构：main/boards/<manufacturer>/<board>/
- config.json 里不要写语言和唤醒词（那是用户构建选项，走 menuconfig/build.py）
- 板型为内存/flash 原因可禁唤醒词：sdkconfig_append 里 CONFIG_WAKE_WORD_DISABLED=y
- C3/C5/C6 唤醒词用 WakeNet9s（wn9s_*）；S3/P4/S31 用 AFE 引擎需 PSRAM
- 禁改已有板型引脚；核心代码只依赖 Board 接口，不依赖具体板型类
- OLED 驱动按 width/height 参数化，0.42 寸 72×40 可直接传尺寸
- 构建命令：python scripts/build.py <manufacturer>/<board> --language zh-CN

> AI生成
