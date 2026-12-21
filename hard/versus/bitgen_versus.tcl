# hard/ で実行: vivado -mode batch -source versus/bitgen_versus.tcl
set project	"versus"
set program	"../soft/program.dat"

create_project	-force ${project} -part "xc7z020clg400-1"
import_files	-flat "top.v mips.v multdiv.v parts.v common/keypad.v common/rotary_enc.v versus/versus_io.v versus/versus_top.v versus/versus_z7.xdc ${program}"

synth_design	-top "versus_top"

opt_design
place_design
route_design

# make program と Adept の手順をそのまま使えるように、既定と同じ名前で出力する。
write_bitstream	-verbose -force "fpga_top.bit"
