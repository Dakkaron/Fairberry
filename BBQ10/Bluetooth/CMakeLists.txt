# Copyright (c) 2026 sookigom-co
# SPDX-License-Identifier: MIT

zephyr_include_directories(include)

target_sources_ifdef(CONFIG_BBQ10_BT_STATUS_LED app PRIVATE src/bt_status_led.c)
target_sources_ifdef(CONFIG_BBQ10_BT_STATUS_LED app PRIVATE src/behaviors/behavior_bt_status.c)
