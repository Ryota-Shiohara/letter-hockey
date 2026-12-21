# 文字ホッケー

[ゲーム仕様・共通API](docs/letter-hockey.md) ｜ [共通ヘッダ](soft/include/game.h) ｜ [配線の確認項目](docs/wiring.md)

## 最初に動かす

PCでの開発にはGCCとGNU Makeを使用する。WindowsではMSYS2のMinGW版で確認。プロジェクト直下で担当のコマンドを実行する。FPGAやMIPSコンパイラは不要。

| 担当 | コマンド | 編集するファイル | 最初の作業例 |
|---|---|---|---|
| A 共通 | `make common` | `soft/common/`、`soft/test.c`、`hard/`、`tests/common/` | 配線確定、LCD初期化・転送、入力ドライバの実装 |
| B 対戦 | `make versus` | `soft/versus/`、`tests/versus/` | 5点先取・再サーブの検証、左右の得点表示を調整 |
| C 壁打ち | `make solo` | `soft/solo/`、`tests/solo/` | 連続返球数と結果画面を調整、難易度案を検証 |

各コマンドは毎回ビルドしてからテストを実行する。終了コード0で成功。BとCは互いのソースや実機ドライバを使わずにテストできる。テスト用の初期座標やイベント列は各担当の `*_test.c` にある。

```sh
make test                        # 単体3組と統合テスト
make integration                 # 両モードの遷移・実機入口のC構文
./tests/common/app_test.exe preview  # 壁打ち着弾時・対戦結果の簡易表示
```

## 変更の境界

- Aが `game.h` とビルド設定を管理する。公開APIを変えるときは3人で合意し、仕様書の宣言も更新する。
- BとCは各自の `*_init`、`*_update`、`*_draw` を編集する。得点はモード内で管理し、描画中には変更しない。板・ボール・押下タイミングの判定は共通側に任せる。
- ファイル追加時はPC用のルートMakefileと実機用の `soft/test.c` の両方をAが更新する。実機では1つの翻訳単位になるため、内部関数・変数にも担当の接頭辞を付ける。

## 実機へ移す前に

配布のMIPSソースとビルド設定を使用。実験用Linux環境で `make -C soft` により `soft/program.dat` を生成する想定。初期化コードの割り込み位置（`program.dump` の `__vector__` が0x100）、メモリ使用量、対象ボードとXDCを確認する。配布の `hard/Makefile` は既定でZ7向けで、ビルド前に生成済みVivadoプロジェクトを消去するため、手編集したプロジェクトを同居させない。

現段階の実機入口は雛形。基板のSW0、BTN2、BTN3と100 ms割り込みを使う想定で、`soft/common/board.c` のKYPD・ENC読取、LCD初期化・転送は未実装。PCテストではメモリ上に描画し、100 msを1回の更新として扱う。実機の入出力や処理時間は未検証。
