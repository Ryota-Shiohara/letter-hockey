# 文字ホッケー

[ゲーム仕様・共通API](docs/letter-hockey.md) ｜ [ゲームAPI](soft/include/game.h) ｜ [入力API](soft/include/devices.h) ｜ [配線の確認項目](docs/wiring.md)

## 最初に動かす

PCでの開発にはGCCとGNU Makeを使用する。WindowsではMSYS2のMinGW版で確認。プロジェクト直下で担当のコマンドを実行する。FPGAやMIPSコンパイラは不要。

| 担当 | コマンド | 編集するファイル | 最初の作業例 |
|---|---|---|---|
| A 共通 | `make common` | `soft/common/`、`soft/include/`、`soft/test.c`、`hard/common/`、`tests/common/` | キーパッド・エンコーダの単体ドライバ、LCD、共通トップの統合 |
| B 対戦 | `make versus` | `hard/versus/`、`soft/versus/`、`tests/versus/` | [対戦配線](hard/versus/README.md)、2人分の入力割り当て、得点・勝敗・画面 |
| C 壁打ち | `make solo` | `hard/solo/`、`soft/solo/`、`tests/solo/` | [壁打ち配線](hard/solo/README.md)、P1入力、追加出力、スコア・画面 |

各コマンドは毎回ビルドしてからテストを実行する。終了コード0で成功。BとCは互いのソースや実機ドライバを使わずにテストできる。テスト用の初期座標やイベント列は各担当の `*_test.c` にある。

```sh
make test                        # 単体3組と統合テスト
make integration                 # 両モードの遷移・実機入口のC構文
./tests/common/app_test.exe preview  # 壁打ち着弾時・対戦結果の簡易表示
```

## 変更の境界

- Aが `game.h`、`devices.h` とビルド設定を管理する。公開APIを変えるときは3人で合意し、仕様書も更新する。
- B・Cは各モードの `*_io.v` でAの共通回路を組み合わせ、`*_io.c` でデバイスIDをプレイヤーに割り当てる。配線案とモード固有のピン制約は各自のハードウェア用フォルダに置く。
- `keypad_read` と `rotary_enc_read` → モード別の `RawInput` → Aの `input_edges` → `Input` → 返球判定。PCのモードテストは `tests/common/mock_devices.c` を使うため、実機ドライバの完成を待たずに変更できる。
- BとCは各自の `*_init`、`*_update`、`*_draw` を編集する。得点はモード内で管理し、描画中には変更しない。板・ボール・押下タイミングの判定は共通側に任せる。
- ファイル追加時はPC用のルートMakefileと実機用の `soft/test.c` の両方をAが更新する。実機では1つの翻訳単位になるため、内部関数・変数にも担当の接頭辞を付ける。

## 実機へ移す前に

配布のMIPSソースとビルド設定を使用。実験用Linux環境で `make -C soft` により `soft/program.dat` を生成する想定。初期化コードの割り込み位置（`program.dump` の `__vector__` が0x100）、メモリ使用量、対象ボードとXDCを確認する。配布の `hard/Makefile` は既定でZ7向けで、ビルド前に生成済みVivadoプロジェクトを消去するため、手編集したプロジェクトを同居させない。

### LCDの動作確認（A）

1. `make lcd` で初期化コマンド、転送中の待機、2画面分の画素順をPCで検証する。`make test` にも含まれる。
2. 実験用Linux環境で `make -C soft` を実行する。Icarus Verilogがあれば、続けてルートで `make lcd-rtl` を実行し、CPUバスにテスト値を与えてLCD端子のSPI波形を検証できる。
3. [接続仕様](docs/wiring.md)を確認し、更新した `hard/top.v` と新しい `soft/program.dat` を組み合わせてFPGAをビルドする。旧回路ではLCDの転送中フラグが読めない。
4. リセット解除後に `LETTERHOCKEY` が表示され、SW0で `VS  2P` と `SOLO 1P` が切り替わることを確認する。BTN3で開始し、板と動く文字、得点表示を確認する。結果画面ではBTN0でタイトルに戻る。

### キーパッド・ロータリーエンコーダの動作確認（A）

- `make devices` でCの読取処理、長押し、ID別の回転差分と折り返しを確認する。`make test` にも含まれる。
- `make -C soft` の後に `make devices-rtl` を実行すると、Icarus Verilogで両モードの入力回路を検証できる。成功時は `KYPD + ENC OK` と表示される。
- [配線とレジスタ仕様](docs/wiring.md)に従って各モードを接続する。共通ドライバは実装済み。既定の `fpga_top` は配線確定前のLCD確認用で入力が0に固定されているため、板操作や文字入力ができず自動で失点する。実機での動作・表示・転送時間は未検証。
