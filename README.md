S3用のpinmap
https://claude.ai/code/artifact/0d0c6d25-d3cb-4bde-98d7-496ae720e85c?via=auto_preview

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
