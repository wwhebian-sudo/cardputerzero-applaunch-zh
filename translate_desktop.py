#!/usr/bin/env python3
"""将 CardputerZero /usr/share/APPLaunch/applications/*.desktop 中的常见英文应用名改为简体中文。

运行前请确保已部署带中文字体 fallback 的 APPLaunch，并以 sudo 权限在设备上本地运行：
    sudo python3 translate_desktop.py
"""
import os
import re
import shutil

APPS_DIR = "/usr/share/APPLaunch/applications"
BACKUP_DIR = os.path.expanduser("~/backup_applaunch/applications")

NAME_MAP = {
    "advancefileappcz.desktop": "高级文件",
    "bruce_cardputerzero_zh.desktop": "Bruce中文",
    "bruce_cn.desktop": "Bruce汉化",
    "camera_app.desktop": "相机",
    "cap-cc1101-subg-chat.desktop": "SubG聊天",
    "compass.desktop": "指南针",
    "factory_test.desktop": "出厂测试",
    "files.desktop": "文件",
    "five.desktop": "五子棋",
    "ir-chat.desktop": "红外聊天",
    "ir-remote.desktop": "红外遥控",
    "keyboard-guide.desktop": "键盘指南",
    "music.desktop": "音乐",
    "piano.desktop": "钢琴",
    "recorder.desktop": "录音机",
    "sam-music.desktop": "SaM音乐",
    "worldradioapp.desktop": "世界电台",
}


def main():
    os.makedirs(BACKUP_DIR, exist_ok=True)
    updated = 0
    for fname, zh_name in NAME_MAP.items():
        path = os.path.join(APPS_DIR, fname)
        if not os.path.isfile(path):
            continue
        bak = os.path.join(BACKUP_DIR, fname)
        if not os.path.exists(bak):
            shutil.copy2(path, bak)
        with open(path, "r", encoding="utf-8") as f:
            text = f.read()
        new_text, count = re.subn(
            r"^Name=.*$", f"Name={zh_name}", text, count=1, flags=re.MULTILINE
        )
        if count and new_text != text:
            with open(path, "w", encoding="utf-8") as f:
                f.write(new_text)
            print(f"Updated: {fname} -> {zh_name}")
            updated += 1
    print(f"Done. Updated {updated} desktop entries.")


if __name__ == "__main__":
    main()
