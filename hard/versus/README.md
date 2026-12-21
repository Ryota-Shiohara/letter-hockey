# 対戦（B）の配線

[共通仕様](../../docs/wiring.md)に従う。対象ボードは **Zybo Z7-20**（「新」シールのFPGAボード、`xc7z020clg400-1`）。旧ボードにはJB（ioa）がないため、この構成は使えない。

## 接続

コネクタが上になる向きにボードを置くと、左から次の順に並ぶ。両端がキーパッド、中央がエンコーダ。

| 位置 | コネクタ | 接続するもの | 論理ID | 信号 |
|---|---|---|---|---|
| 左端 | JB（ioa） | P2 KYPD | 1 | `ioa_lo` 列選択（出力）、`ioa_hi` 行（入力） |
| 中央左 | JC（iob） | P2 ENC | 1 | `iob[3:0]` 入力 |
| 中央右 | JD（ioc） | P1 ENC | 0 | `ioc[3:0]` 入力 |
| 右端 | JE（iod） | P1 KYPD | 0 | `iod_lo` 列選択（出力）、`iod_hi` 行（入力） |

- P1は画面の右、P2は左。LCDはJAのまま。
- ENCは6ピンなので、コネクタの**上段**に挿す。下段は未使用。
- 抜き差しは電源を切って行う。
- ピン番号は [versus_z7.xdc](versus_z7.xdc)、端子とIDの対応は [versus_top.v](versus_top.v) にある。左右を変えるときは `versus_top.v` の対応だけを入れ替える。

## 合成と書き込み

`top.v` の `fpga_top` は使わず、`versus_top` をトップにする。`hard/Makefile` の `make` はLCD確認用の構成を作るので、対戦では次を使う。

```sh
make -C soft clean
make -C soft
cd hard
make clean
vivado -mode batch -source versus/bitgen_versus.tcl
make program    # ボードをつないだPCで実行
```

出力は既定と同じ `hard/fpga_top.bit`。SW0を0にするとタイトルが `VS 2P` になり、BTN2で開始する。

## 配線のシミュレーション

各端子の入力が正しいプレイヤーのIDに届くことを確認する。リポジトリ直下で実行する。

```sh
iverilog -g2005 -s versus_top_tb -o tests/versus/versus_top_tb.exe hard/top.v hard/mips.v hard/multdiv.v hard/parts.v hard/common/*.v hard/versus/*.v tests/versus/versus_top_tb.v
vvp tests/versus/versus_top_tb.exe
```

`soft/program.dat` がない場合は読込警告が出るが、この確認には影響しない。

## 実機で確認すること

- KYPDの全16キーが両側とも読めること。
- 時計回り1クリックで板が下へ4 px動くこと。ずれる場合は `EDGES_PER_STEP` を調整する。
- 2人が同時に操作しても互いに影響しないこと。
