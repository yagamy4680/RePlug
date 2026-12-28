[English](README.md)

# Draft C · 主機端控制器模型

從 repo 根目錄執行。尚無 Pico SDK 驅動或硬體映像。

~~~sh
cmake -S firmware -B /tmp/replug-c
cmake --build /tmp/replug-c
ctest --test-dir /tmp/replug-c --output-on-failure
~~~

[API](include/replug_sm.h) · [C11](src/replug_sm.c) · [Tests](test/test_replug_sm.c)

## 整合要求

| C field | U7 |
|---|---|
| usb_connect / uart_connect | GP10 / GP11 low |
| run_low / boot_low | GP12 / GP13 high |
| u15_on / k2_closed | GP6 / GP7 high |
| switch_fault / monitor_alert | GP8 / GP9 low |
| rail_mv / current_ua | U13 via GP4/5 |
| j3_mv / io_mv | GP26 / GP27 × 2 |
| sense_pullup / probe_mv | GP27 pull-up / raw mV |

- 依[狀態機及驗證條件](../docs/pcb/design/sequence.zh-TW.md)執行。直接接線預設 `boot_wire=false`，GP13 保持低。治具分支只做模擬。原理圖已接 GP27，從 Pico 第 36 腳經 J7.3、R39/R40（各 10 kΩ）、C27（100 nF）進入。
- `rp_init` 明確傳入重置原因與可取得的紀錄。狀態、故障或工作階段改變時儲存 `rp_snapshot()`。預留四個不與 boot ROM、SDK 衝突的看門狗暫存字，最後才寫檢查值。檢查值只能偵測部分寫入不完整情境。斷電可能遺失紀錄，不能因此判定正常開機。看門狗、欠壓或原因不明須明確執行 `RP_CMD_RESET_FAULT`。
- 設定安全輸出值後才切換腳位方向。啟動前開看門狗，回報真實狀態，完成每次運算與輸出更新後才餵狗。每 1 ms 執行一次，硬體中斷鎖存故障。限制 U13 交易時間，每個命令僅送一次。故障停 GP14，驅動層限制鳴叫長度。租約到期時釋放面向 Pi 的輸出，測試 Pi 3V3 關閉時的回灌。
- `probe_min_mv` 和 `probe_max_mv` 預設為零。逐板量測已知接通與斷線狀態，缺校準不計為冷啟動。上拉時 `probe_mv` 傳入 GP27 原始毫伏。脈衝結束、取消或故障時關閉上拉。實測晶片的 GP27 上拉行為。
- Pi 介面須鎖存 Hub 重置事件、清除舊紀錄，重新供電並核對本次埠號與身分後才提供 `matched_session`。主機重啟仍須區分不同工作階段。模型無法自行觀測 USB 拓撲。另限制枚舉前電流，介面未同步時禁止測試。Hub 重置或電氣故障時證據作廢。
- 測試採合成電壓與時序，只能驗證狀態轉移和紀錄格式。SDK 暫存、原因辨識、GPIO 驅動及電源量測仍待硬體。

[接線與操作](../docs/assembly/README.zh-TW.md)
