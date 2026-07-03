# B-BATTLE STATION — ESP32_shooting_c

## ハードウェア構成

| コンポーネント | 詳細 |
|---|---|
| MCU | ESP32 DOIT DevKit V1 |
| ディスプレイ | HUB75 64×32 LEDマトリクス (FM6126A) |
| ターゲット | 3個、各ターゲットにフォトトランジスタ×2 + WS2812 RGB LED×1 |
| スイッチ | モードコントロール用プッシュスイッチ×1 |

## ピンアサイン

| ピン | 用途 |
|---|---|
| GPIO 2 | 内蔵LED (LED_PIN) |
| GPIO 32 | モードスイッチ (BUTTON_PIN, INPUT_PULLUP) |
| GPIO 33 | NeoPixel データ線 (3個直列) |
| GPIO 36 | ターゲット0 S1センサー (input-only) |
| GPIO 39 | ターゲット0 S2センサー (input-only) |
| GPIO 34 | ターゲット1 S1センサー (input-only) |
| GPIO 35 | ターゲット1 S2センサー (input-only) |
| GPIO 21 | ターゲット2 S1センサー |
| GPIO 22 | ターゲット2 S2センサー |
| GPIO 4,5,12,13,14,15,16,17,18,19,23,25,26,27 | HUB75ディスプレイ |

> **S1**: ターゲット手前センサー（先にビー玉が通過）  
> **S2**: ターゲット奥センサー（後にビー玉が通過）  
> センサー間距離: 30 mm

## 速度スコアリング

| 速度 | ポイント |
|---|---|
| 18 km/h 以上 | 3pt |
| 12 km/h 以上 | 2pt |
| 5 km/h 以上 | 1pt |
| 5 km/h 未満 | 0pt |

閾値は `config.h` の `SPEED_THR_PT*_KMPH` で変更可能。

## ソフトウェア構成

```
main.cpp            エントリポイント、100µsタイマーISR、メインループ
├── sensor.cpp      フォトトランジスタ速度検出 (GPIO割り込みベース)
├── switch_scan.cpp モードスイッチ デバウンス処理
├── game_logic.cpp  ゲームモード別ステートマシン
├── display.cpp     HUB75描画 + NeoPixelフィードバック
├── display_scheduler.cpp 描画タスクキュー
├── points.cpp      速度→ポイント変換、ゲームスコア管理
├── system_control.cpp グローバルフラグ管理
├── LED_idle.cpp    アイドル時のLEDアニメーション
└── config.h        全ピン定義・定数（ここを変更すれば閾値調整可）
```

## 速度検出アルゴリズム (sensor.cpp)

ビー玉がターゲットを通過するとS1→S2の順にRISINGエッジが発生する。

```
S1 ISR: t1 = esp_timer_get_time()
S2 ISR: dt = now - t1  →  speed = (0.030m / dt[s]) × 3.6  [km/h]
```

チャタリング対策:
- S1デバウンス: 500µs（電気的ノイズ除去）
- S2検出後ロックアウト: 10ms（S2チャタリング・次球到達まで余裕あり）
- 有効レンジ: 2000µs〜1000000µs（約40km/h〜0.1km/h相当）

`sensor_idle()` をループから毎回呼び出し、`isHitScanEnabled()` が true の間のみ  
新規ヒットを処理して `setHitFlag(true)` をセット。

## タイマーISR (main.cpp / 100µs周期)

| 処理 | 頻度 |
|---|---|
| スイッチスキャン | 500µs毎 |
| SPEED_KINGタイマーカウント | 10ms毎 |
| ストップウォッチ | 1s毎 |

※ センサーヒット検出はタイマーISRから切り離し、GPIO割り込みで処理。

## ゲームモード一覧

| モード | 内容 |
|---|---|
| B_SHOOTING (1) | 基本モード、3ターゲット自由射撃 |
| CLASSIC (2) | クラシックモード（フリーズ400ms） |
| FLASH_BAN (3) | ランダムターゲット点灯 |
| FLASH_BAN_EX (4) | 複数同時点灯 |
| FLASH_BAN_B (5) | 誤射ペナルティあり |
| FLASH_BAN_EX_B (6) | EX+誤射ペナルティ |
| SPEED_KING (7) | タイム計測、25回試行 |
| SPEED_KING_X3 (8) | 3ターゲット同時計測、20回試行 |

## 参照プロジェクト

速度検出アルゴリズム: `b-spi_max_s3-main/b-spi_max_t_display_s3/src/main.cpp`  
（LilyGO T-Display S3 + センサー2本の単チャンネル版、動作確認済み）
