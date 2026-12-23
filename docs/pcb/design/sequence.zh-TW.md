[English](sequence.md)

# 控制器狀態機

這是單片 Pico 2 的韌體提案。韌體執行前由硬體預設值接管。每次啟用須有主機授權並定期續期。圖示主要轉換，以下故障規則適用於**所有狀態**。

~~~mermaid
stateDiagram-v2
  [*] --> SafeOff
  SafeOff --> Make: host request and preflight OK
  Make --> Ramp: contacts stable
  Ramp --> Active: normal boot and rail valid
  Ramp --> Sample: BOOTSEL and rail valid
  Sample --> UF2: release RUN then TP6
  UF2 --> Active: flash verified and reboot
  Active --> Isolate: off or lease lost
  UF2 --> Isolate: cancel or timeout
  Isolate --> Drain: data open and U15 off
  Drain --> SafeOff: K2 open and rail low
  Ramp --> Fault: supply error
  Active --> Fault: fault or monitor lost
  Drain --> Fault: discharge timeout
  Fault --> SafeOff: cause cleared and explicit reset
~~~

| 狀態 | K2 / U15 | USB / UART | RUN / TP6 操作 |
|---|---|---|---|
| SafeOff | 斷開 / 關 | 斷開 / 斷開 | 兩者放開，檢查量測器、J3、輸出低電位與故障狀態。 |
| Make | 吸合 / 關 | 斷開 / 斷開 | 只有 UF2 模式在上電前拉低 RUN 和 TP6。等接點彈跳結束。 |
| Ramp | 吸合 / 開 | 斷開 / 斷開 | 確認 DUT_5V 上升且電流正常。UF2 模式繼續拉低兩線。 |
| Sample | 吸合 / 開 | 接通 / 斷開 | 保持 TP6 為低，先放開 RUN，取樣後放開 TP6。用示波器確認時間。 |
| UF2 | 吸合 / 開 | 接通 / 斷開 | 兩者都放開。比對目標 USB 路徑、寫入、確認重啟與重新列舉。 |
| Active | 吸合 / 開 | 接通 / 按需 | 兩者放開，先確認受測板 I/O 電源正常才接 UART。 |
| Isolate、Drain | 吸合後斷開 / 關 | 斷開 / 斷開 | 先斷資料，放開控制，關閉 U15，等電流下降再開 K2，確認放電。 |
| Fault | 要求斷開 / 關 | 斷開 / 斷開 | 放開兩線，保留故障原因，問題消失後仍需明確確認。 |

U20、U21 第 10 腳為高時斷開。GP12、GP13 為高時透過 U22、U23 將目標訊號拉低，兩端共地。故障、量測錯誤或逾時時，不能無限等待 I²C。即使感測器失聯也要關閉 U15、斷資料，並在有限時間內釋放繼電器。控制器停滯靠看門狗恢復，Pi 停滯而 U7 仍正常則靠主機授權逾時。看門狗重置可能在量到電流之前釋放繼電器，須另外測試。

首次試驗先用限流電源、假負載與示波器，再接 Pico。接點穩定時間先試 20 ms、電源有效後 RUN 再保持 20 ms、放開 RUN 後 TP6 再保持 10 ms，三者均需實測。先試 1 秒內 DUT_5V 低於 0.3 V，另量 Pico 3V3。不能只憑 U13 宣告已完全斷電。接回 J6、除錯器和持續高電位的 UART 後重測。進入 BOOTSEL 失敗時先斷資料再關電，避免盲目重複寫入。

[Pico 2 測試點](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf) · [開關真值表](https://www.onsemi.com/download/data-sheet/pdf/fsusb42-d.pdf)
