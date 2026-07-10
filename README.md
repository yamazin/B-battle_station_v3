S3用のpinmap
https://claude.ai/code/artifact/0d0c6d25-d3cb-4bde-98d7-496ae720e85c?via=auto_preview
-------------
S3用のpinmap new

ESP32-S3-DevKitC-1 修正版ピンマップ一覧
機能別一覧(全29ピン)
GPIO	機能	信号	備考
0	スイッチ	モードスイッチ (BUTTON_PIN)	BOOTボタン共有、INPUT_PULLUP
1	TMC2209	DIR	
2	TMC2209	STEP	
3	HUB75	D	ストラップピン(パネル側はハイZで安全)
4	HUB75	R1	
5	HUB75	G1	
6	HUB75	B1	
7	HUB75	R2	
8	HUB75	C	
9	HUB75	OE	
10	HUB75	CLK	
11	センサー	ターゲット2 S2	
12	エンコーダー	A相	INPUT_PULLUP
13	エンコーダー	B相	INPUT_PULLUP
14	エンコーダー	プッシュSW	INPUT_PULLUP
15	HUB75	G2	
16	HUB75	B2	
17	HUB75	A	
18	HUB75	B	
21	センサー	ターゲット2 S1	
38	センサー	ターゲット0 S2	※v1.1基板はオンボードRGB LED共有
39	センサー	ターゲット0 S1	
40	TMC2209	UART_TX	→ PDN_UART(1kΩ経由)
41	TMC2209	UART_RX	← PDN_UART(直結)
42	TMC2209	EN	
45	NeoPixel	データ (3個直列)	ストラップピン(WS2812 DINはハイZで安全)
46	HUB75	LAT	ストラップピン(パネル側はハイZで安全)
47	センサー	ターゲット1 S2	
48	センサー	ターゲット1 S1	※v1.0基板はオンボードRGB LED共有
未使用ピン
GPIO	状態
19, 20	空き — USB-OTGポート用に解放
35, 36, 37	使用禁止(N16R8のオクタルPSRAMが占有。N8R2品なら空きピンとして利用可)
43, 44	UART0(書き込み・シリアルモニタ用に予約)
物理配置(ヘッダー並び順)

 左列 (J1)                      右列 (J3)
 ─────────                      ─────────
 3V3                            G
 3V3                            TX(43)  ── UART0予約
 RST                            RX(44)  ── UART0予約
 4   ── HUB75 R1                1   ── TMC DIR
 5   ── HUB75 G1                2   ── TMC STEP
 6   ── HUB75 B1                42  ── TMC EN
 7   ── HUB75 R2                41  ── TMC UART_RX
 15  ── HUB75 G2                40  ── TMC UART_TX
 16  ── HUB75 B2                39  ── センサーT0 S1
 17  ── HUB75 A                 38  ── センサーT0 S2
 18  ── HUB75 B                 37  ── (PSRAM・使用不可)
 8   ── HUB75 C                 36  ── (PSRAM・使用不可)
 3   ── HUB75 D                 35  ── (PSRAM・使用不可)
 46  ── HUB75 LAT               0   ── モードSW (BOOT共有)
 9   ── HUB75 OE                45  ── NeoPixel データ
 10  ── HUB75 CLK               48  ── センサーT1 S1
 11  ── センサーT2 S2            47  ── センサーT1 S2
 12  ── エンコーダー A           21  ── センサーT2 S1
 13  ── エンコーダー B           20  ── (空き・USB-OTG)
 14  ── エンコーダー SW          19  ── (空き・USB-OTG)
 5V                             G
 GND                            G
配線的には 左列上半分=HUB75一直線、左列下=エンコーダー、右列上=TMC2209の5連続、右列下=センサー中心 という機能ブロックごとのまとまりになっています。HUB75のE端子は32px高パネル(1/16スキャン)では不要のため未接続(-1)です。
-----------------
## ゲームモードシミュレーター

ESP32実機なしでゲームロジックをブラウザ上でデバッグできるシミュレーター。
同じClaudeアカウントでログインすればどのマシンからでも開ける。

https://claude.ai/code/artifact/0c99a26f-5cfb-43b9-bffd-c66979625832

### シミュレーター更新方法

ソースコードを変更した場合、新しいClaudeの会話で以下のように指示する:

```
このシミュレーターを更新してください:
https://claude.ai/code/artifact/0c99a26f-5cfb-43b9-bffd-c66979625832

変更したファイル:
--- game_logic.cpp ---
（コードをペースト）
```
