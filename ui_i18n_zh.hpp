/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstring>
#include <string>
#include <string_view>

namespace launcher_zh {

inline const char *lookup(std::string_view key) noexcept
{
    // Built-in launcher app names
    if (key == "Settings") return "设置";
    if (key == "Store") return "应用商店";
    if (key == "CLI") return "终端";
    if (key == "Calculator") return "计算器";
    if (key == "Snake") return "贪吃蛇";
    if (key == "Tank") return "坦克大战";
    if (key == "IP Panel") return "IP面板";

    // Settings root & level-1 menus
    if (key == "Screen") return "屏幕";
    if (key == "Speaker") return "扬声器";
    if (key == "Wi-Fi") return "Wi-Fi";
    if (key == "Ethernet") return "以太网";
    if (key == "Bluetooth") return "蓝牙";
    if (key == "Keyboard") return "键盘";
    if (key == "ExtPort") return "扩展口";
    if (key == "Battery") return "电池";
    if (key == "Launcher") return "启动器";
    if (key == "Developer") return "开发者";
    if (key == "User") return "用户";
    if (key == "Date & Time") return "日期与时间";
    if (key == "System") return "系统";

    // Settings level-2 & level-3 items
    if (key == "Brightness") return "亮度";
    if (key == "DarkTime") return "息屏时间";
    if (key == "Never") return "从不";
    if (key == "10S") return "10秒";
    if (key == "30S") return "30秒";
    if (key == "60S") return "60秒";
    if (key == "120S") return "120秒";
    if (key == "180S") return "180秒";
    if (key == "300S") return "300秒";

    if (key == "Enable") return "启用";
    if (key == "Networks") return "网络列表";
    if (key == "Join Hidden Network") return "连接隐藏网络";
    if (key == "Info") return "信息";

    if (key == "Power") return "电源";
    if (key == "Discoverable") return "可被发现";
    if (key == "Named Only") return "仅显示有名设备";
    if (key == "Paired Devices") return "已配对设备";
    if (key == "Scan") return "扫描";

    if (key == "External") return "外接键盘";
    if (key == "Ext 5V") return "扩展 5V";
    if (key == "Grove 5V") return "Grove 5V";

    if (key == "ADB") return "ADB";
    if (key == "ADB guide") return "ADB 指南";

    if (key == "Network Time") return "网络校时";
    if (key == "Set Manually") return "手动设置";
    if (key == "Year") return "年";
    if (key == "Month") return "月";
    if (key == "Day") return "日";
    if (key == "Hour") return "时";
    if (key == "Minute") return "分";
    if (key == "Write RTC?") return "写入 RTC?";
    if (key == "Yes") return "是";
    if (key == "No") return "否";

    if (key == "Software") return "软件更新";
    if (key == "Storage") return "存储空间";
    if (key == "Licenses") return "开源许可";
    if (key == "Reboot") return "重启";
    if (key == "Shutdown") return "关机";
    if (key == "Restart") return "重启";
    if (key == "Power Off") return "关机";

    // Common hints & prompts
    if (key == "ok:enter") return "OK:进入";
    if (key == "ESC: back") return "ESC:返回";
    if (key == "Help") return "帮助";

    return nullptr;
}

inline const char *tr_cstr(const char *text) noexcept
{
    if (!text) return "";
    if (const char *translated = lookup(text)) return translated;
    return text;
}

inline std::string tr_string(const std::string &text)
{
    if (const char *translated = lookup(text)) return translated;
    constexpr const char *alias_prefix = "Alias: ";
    if (text.rfind(alias_prefix, 0) == 0) {
        return std::string("名称: ") + text.substr(std::strlen(alias_prefix));
    }
    return text;
}

} // namespace launcher_zh
