<!-- en-overview-added -->
> **English Overview** · *Full Chinese documentation is preserved below.*

# cardputerzero-applaunch-zh

Simplified Chinese localization patch and CJK font fallback fix for **M5Stack CardputerZero** APPLaunch.

- **Hardware / Platform**: M5Stack CardputerZero (ARM64 Linux)
- **Author**: [Hebian (`wwhebian-sudo`)](https://github.com/wwhebian-sudo)

---

# CardputerZero APPLaunch 简体中文汉化补丁

基于 [CardputerZero/launcher](https://github.com/CardputerZero/launcher)（MIT License）制作的 **APPLaunch 简体中文显示层汉化补丁**。

## 特性

- **不破坏内部逻辑与排序**：保持 `node->label`、`app.Name` 等内部英文键不变，仅在 LVGL 显示层调用 `launcher_zh::tr_cstr` / `tr_string` 进行映射，避免影响 `app_display_order.cpp` 排序和 `Settings` 状态判断。
- **修复首页轮播中文字体断链**：原代码中 `Montserrat-Bold.ttf` 经由 `NotoSansCJK-Regular.ttf`（部分设备仅预装 `.ttc`）回退到 `AlibabaPuHuiTi-3-55-Regular.ttf`，当中间字体加载失败时 `Cp0FontService::get()` 会返回纯英文点阵字体，导致中文应用名显示为空白。本补丁在 `ui_launch_page_carousel_view.cpp` 中增加判断，失败时直接回退到 `AlibabaPuHuiTi-3-55-Regular.ttf`。
- **全局中文显示支持**：将 `settings_fonts::sans()` 改为调用 `cjk_sans()`（拉丁优先 → Noto CJK → 阿里普惠体兜底）。
- **零额外字库文件**：直接复用设备/仓库自带的 `AlibabaPuHuiTi-3-55-Regular.ttf`，无额外版权负担。

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `applaunch-zh.patch` | 基于 `CardputerZero/launcher` 的 Git 补丁（7 个文件，`+27 / -19` 行） |
| `ui_i18n_zh.hpp` | 简体中文翻译词典（放在 `projects/APPLaunch/main/ui/`） |
| `translate_desktop.py` | 可选：在设备上本地运行，将常见 `.desktop` 应用名改为中文（自动备份原文件） |
| `M5CardputerZero-APPLaunch` | （Release 附带）已交叉编译好的 `arm64` 可执行文件 |
| `LICENSE` | 原仓库 MIT 许可证 |

## 已知避坑提示（非常重要）

1. **不要将系统默认 `/etc/default/locale` 改为 `zh_CN.UTF-8`！**  
   官方 `M5CardputerZero-AppStore` 在执行包管理操作时会解析 `dpkg-query` 的英文输出；如果系统全局改为中文，会导致安装任何应用都报错 `unable to determine current Debian package state`。  
   - 推荐做法：保持 `/etc/default/locale` 为 `LANG=en_US.UTF-8`；仅在需要中文终端时于 `~/.bashrc` 中添加 `export LANG=zh_CN.UTF-8`。
   - 若已改过系统语言，也可给 `/usr/share/APPLaunch/bin/M5CardputerZero-AppStore` 套一层脚本，在商店进程内设置 `LANG=C.UTF-8` 与 `LC_ALL=C.UTF-8`。
2. **国内网络访问应用商店**：  
   若遇到商店加载超时，可检查 `~/.config/cardputerzero/config.json` 与 `~/.local/share/cardputerzero-appstore/registries.json`，将地区设为 `CN` 并指向官方阿里云源（`https://cardputer-zero-repo.oss-cn-shenzhen.aliyuncs.com/packages/cn/registry.json`）。

## 自己从源码编译

```bash
git clone --recursive https://github.com/CardputerZero/launcher.git
cd launcher
cp /path/to/ui_i18n_zh.hpp projects/APPLaunch/main/ui/
git apply /path/to/applaunch-zh.patch

cd projects/APPLaunch
export CONFIG_REPO_AUTOMATION=y
export CONFIG_DEFAULT_FILE=linux_x86_cross_cp0_config_defaults.mk
scons distclean
scons -j$(nproc)
# 产物: dist/M5CardputerZero-APPLaunch (ARM aarch64)
```

> 注：如果编译机只有 352 MiB 内存的 CardputerZero 真机，不建议直接在设备上编译，推荐使用 Ubuntu/WSL2 交叉编译。

## 部署到 CardputerZero 与回滚

部署前务必先备份原程序和 `.desktop` 目录：

```bash
mkdir -p ~/backup_applaunch/applications
cp -a /usr/share/APPLaunch/bin/M5CardputerZero-APPLaunch ~/backup_applaunch/
cp -a /usr/share/APPLaunch/applications/. ~/backup_applaunch/applications/

# 停止服务 -> 替换 -> 启动
systemctl --user stop APPLaunch.service
sudo install -m 755 ./M5CardputerZero-APPLaunch /usr/share/APPLaunch/bin/M5CardputerZero-APPLaunch
systemctl --user start APPLaunch.service
```

可选：汉化常见桌面图标名（确认已换上带中文 fallback 的 `APPLaunch` 后再运行）：

```bash
sudo python3 translate_desktop.py
systemctl --user restart APPLaunch.service
```

一键回滚：

```bash
systemctl --user stop APPLaunch.service
sudo install -m 755 ~/backup_applaunch/M5CardputerZero-APPLaunch /usr/share/APPLaunch/bin/M5CardputerZero-APPLaunch
sudo cp -a ~/backup_applaunch/applications/. /usr/share/APPLaunch/applications/
systemctl --user start APPLaunch.service
```

## 许可与致谢

- 基于 [CardputerZero/launcher](https://github.com/CardputerZero/launcher) 修改，遵循原仓库 **MIT License**（`Copyright (c) 2026 M5Stack Technology CO LTD`）。
- 本项目仅包含轻量代码补丁与翻译词典，不包含任何第三方字库文件或私有资源。
