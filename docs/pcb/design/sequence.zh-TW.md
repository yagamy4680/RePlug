[English](sequence.md)

# 監督狀態與冷啟動證據

~~~mermaid
stateDiagram-v2
    [*] --> SafeOff : power on
    [*] --> Fault : watchdog or brownout
    SafeOff --> Make : accepted start
    Make --> Ramp : 20 ms
    Ramp --> Active : valid rail
    Ramp --> Sample : fixture only
    Sample --> UF2 : release RUN then TP6
    UF2 --> Active : verified reboot
    Active --> Isolate : stop or lease loss
    Isolate --> Drain : U15 off
    Drain --> SafeOff : K2 open and 5 V low
    Fault --> SafeOff : explicit safe acknowledgement
~~~

任何狀態都優先處理電氣故障、監測逾時與 Hub 重置。整個工作階段都接受停機及租約到期。先隔離 USB、UART，釋放下拉控制，再關 U15。電流衰減或達到 50 ms 上限便釋放 K2。Fault 必須確認安全並明確解除，解除後不自動啟動。控制器上限 300 mA，主機另須遵守更低的 USB 額度。

## 直接接線流程

1. 啟動時辨識重置原因，只恢復診斷紀錄，輸出保持安全。看門狗、欠壓或原因未知時進入 Fault。Pi 每次啟動清除擴充器兩路輸出。確認 U13 資料有效、J3 ≥4 V、兩路 DUT 電源均低於 0.3 V 且看門狗已啟用。強制 BOOTSEL 回覆 `RP_REPLY_NO_BOOT_WIRE`。
2. 先閉合 K2，U15 仍關閉，檢查提早帶電。開啟 U15 後限 100 ms 內取得有效新讀值。接通 USB，待目標 3V3 穩定才依要求接通 UART。燒錄和除錯期間持續續約，租約為兩秒。
3. 斷電前 GP27 換算值達 3.0 V 且穩定 20 ms 才開始累計證據。繼電器釋放後 5 V 放電期限一秒。進入 SafeOff 尚無法證明冷啟動。
4. 若不足 6 ms 即降到低電位，視為可疑。兩路電源均低且繼電器已開路後，開啟 GP27 上拉 20 ms，以**未乘二的 ADC 值**比對逐板校準區間。關上拉後等 10 ms。記錄兩路換算電壓均低於 300 mV 持續至少 500 ms，再驗線一次並等待穩定。施加上拉時不計入低電壓時間。
5. 再次上電後，要在 Active 看到穩定高電位，且主機確認本輪 Hub 第 2 埠與裝置身分，才能計入。缺校準、斷線、取樣間隔達 3 ms、監測故障或 Hub 重置均使證據失效。未通過驗證的一般開機不計入冷啟動。兩次抽查無法排除中途短暫斷線，也無法證明 RAM 資料消失。

6 ms 門檻、上拉區間、電壓及時序均待實測。以 20 kΩ 負載分別量測插拔探針時的 3V3 放電。若約超過 3 秒，佈線定案前重新評估放電硬體。[C11 模型](../../../firmware/README.zh-TW.md)
