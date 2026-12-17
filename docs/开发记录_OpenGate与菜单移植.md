# OpenGate 3:2 → A7C 2.00 移植基础（2026-12-17）

上游：`ArcaneLantern/a7iii-open-gate-test`（已 clone 到 `work/a7iii-og/`）。
其 `windows/tools/camera_tests/K2_open_gate/helper/m3og_design.h` 含 A7 III 4.04 `av-cam.bin` 全部补丁块的**原始字节**（`A0..A39`）和按 test 展开的补丁表 `PATCHES`。

## 关键发现：A7C 2.00 与 A7 III 4.04 的前端/DFE/编码器表逐字节相同

把 `A0..A39` 逐块在 A7C 2.00 `av-cam.bin`（PA base `0x035C6000`）里搜索，命中的 A7C 物理地址：

| 块 | A7 III VA | A7C PA | 匹配 |
|---|---|---|---|
| fe_rec_0a | 0x63e0d798 | **0x03e7c974** | 1344/1344 |
| fe_rec_19 | 0x63e12b98 | **0x03e81d74** | 1344/1344 |
| dfe_l54 | 0x63e1b1b4 | 0x03e89d08 | 96/96 |
| dfe_rcv0 | 0x63e1b2cc | 0x03e8aca4 | 275/280 |
| dfe_rcv1 | 0x63e1c500 | 0x03e8c2ec | 276/280 |
| dfe_lnk0 | 0x63e1ab1c | 0x03e8a5cc | 555/560 |
| dfe_lnk1 | 0x63e1ba4c | 0x03e8b3bc | 451/456 |
| dfe_img0 | 0x63e16a38 | 0x03e85c20 | 560/560 |
| dfe_img1 | 0x63e17ab4 | 0x03e86a24 | 560/560 |
| dfe_of0 | 0x63e17570 | 0x03e864cc | 152/152 |
| dfe_mux0 | 0x63e1bf00 | 0x03e89b98 | 200/200 |
| dfe_lnkw10/11/30/31 | 0x63e1ca38/18c54/18ffc/1c208 | 0x03e85684/0x03e8bff4/0x03e88320/0x03e8bff4 | 28~30/32 |
| dfe_drv | 0x63e15610 | 0x03e84398 | 188/192 |
| dfe_trs_ntsc | 0x63e19cc8 | 0x03e89540 | 280/280 |
| dfe_trs_pal | 0x63e16d68 | 0x03e89e60 | 280/280 |
| enc_ch_rows_a | 0x63e389f0 | 0x03ea9c54 | 204/204 |
| enc_ch_rows_b | 0x63e38fb8 | 0x03eaa21c | 204/204 |
| enc_avc_rows_a | 0x63e34058 | 0x03ea52bc | 504/504 |
| enc_avc_rows_b | 0x63e34ecc | 0x03ea6130 | 504/504 |
| timing_rom_ntsc | 0x63e21204 | **0x03e917c0** (u32 836,1718) | 值同 |
| timing_rom_pal | 0x63e21654 | **0x03e91c10** (u32 823,1718) | 值同 |

说明：A7C 上 `enc_avc_rows_a` 落在我们已知的 0x03EA52B8 行表 +4 处（行基址步长 0x64），与现有码率补丁区一致。
`dfe_port5/6/9`（12B）没搜到（内容太小/不同）。`reglist`、libmpr、dmm 块不在 av-cam 文件静态区或与 A7III 不同。

## A7 III 全幅 3:2 补丁（test21/24/25/27）对 A7C 可直接复用的部分

- `fe_rec_0a/19`：各 128 字节差异 = 64 个 u16 高度字段 +0x270(624)（如 0x0d62→0x0fd2）。因为两机该块逐字节相同，**原样可用**。
- `dfe_*`：各块差异（+0x270/+0x280 等高度字段）原样可用（命中块）。
- `timing`：test21 把 (836,1718)→(707,2030)（NTSC）/ (823,1718)→(712,2030)（PAL）。A7C 模板在 0x03e917c0/0x03e91c10，同样可改；运行时副本（A7III 在 0x64200d88/0x64200d10）A7C 尚未定位。
- `enc_*_rows`：test25 把 6 行 3840x2160→3456x2304，test27 高度→2560；A7C 的 HD 行（10..14）同理可改成 1920x1280（0x0780×0x0500）——这是 1080p 3:2 输出目标的入口。
- 未定位：`reglist` 运行期表（A7III A0 在 0x646f0320，5496B，结构是 196 条 ptr+24 字节模式值，test21 改 7 处：0x1c2 17→1b、0x342 04→00、0x35a 11→15、0x10aa 75→3d、0x10c2 01→00、0x10da aa→e2、0x10f2 06→07）；`size_rom/size_rt/readout_a/b` 小表；libmpr 的 6 个尺寸点、dmm.ko 的 frame 表。这些需要运行时按内容扫描或在 A7C 里继续找。

## reglist 运行期表（2026-12-17 第三轮）

A7C `av-cam.bin` 文件内 `.data` 找到对应的 229 条寄存器模式表：
- 基址 **PA 0x045E346C**（VA 0x645E346C），记录步长 24B = `{u32 ptr, u8 val[20]}`；A7 III 同表在 0x646F0320（运行期 BSS 快照）。
- A7C 记录 23/33/34/35/45/54/63/81/82/83/92/116/145 的 20 字节值与 A7 III A0 完全一致（76/229 条整行一致），确认是同一张表；但 A7C 的值列与 A7 III 有版本差异（如 rec18 col14 A7III=0x17、A7C=0x30；rec177/179/180 也不同）。
- A7 III test21 在该表改 7 字节，均在 **col14**（模式列）：rec18(0x17→1b)、rec34(04→00)、rec35(11→15)、rec177(75→3d)、rec178(01→00)、rec179(aa→e2)、rec180(06→07)。A7C 对应地址 = 0x045E346C + rec*24 + 4 + 14；**其中 4 条当前值不同，不能照抄目标字节**，需要先解出这 7 条记录对应的寄存器语义再按 A7C 重算。
- 记录头 ptr 指向 `.data` 0x6464xxxx 的描述数据（如 rec18→0x64642820, rec34→0x64642674, rec35→0x6464282c, rec177→0x646423d0, rec178→0x64642474, rec179→0x646423ac, rec180→0x64642554），内容为密集 u16/u32 混合配置字段（含 0x07xx 系列值），下一步按 u16 对解析来确认寄存器语义。
- 思路备选：A7C 表内有 20 个模式列，若找到 A7C 自身的 3:2 全高模式列（照片/实时取景或某录像模式），可把那列的目标值映射到电影模式列，而不是照搬 A7 III 的数字。

## libmpr.so 尺寸白名单（2026-12-17 第二轮）

A7C `libmpr.so`（`nflasha15_unpacked/lib/libmpr.so`，12,990,788 B）里找到了与 A7 III 相同的 **12 字节/行** 尺寸表，起始文件偏移 **`0x9AC890`**（A7 III 块在 0x94F884，前 16 字节逐字节相同）：

| 行偏移 | w×h | flag | id |
|---|---|---|---|
| +0x00 | 3840×2160 | 0 | 13 |
| +0x0C | 3840×2160 | 1 | 14 |
| +0x18 | 1920×1080 | 0 | 11 |
| +0x24 | 1440×1080 | 0 | 9 |
| +0x30 | 1920×1080 | 1 | 12 |
| +0x3C | 1440×1080 | 1 | 10 |
| +0x48 | 1280×720 | 1 | 8 |
| +0x54/60/6C/78 | 720×576/480 | 0/1 | 1 |

- HD 1080 两行在 `0x9AC8A8`（flag0, id11）和 `0x9AC8C0`（flag1, id12）；把高度 `0x0438`→`0x0500` 即允许 1920×1280 录制。
- A7 III 其余 5 个小位点（picsize/tracksize/sampledes/resource_w/allowlist）在 A7C 上偏移未定；A7C 里 `u16 3840x2160` 命中 0x7F9D94/0x7FFD28/0x923818/0x9239BC/0x9AC890/0x9AC89C/0xAA53E8，其中 0x9AC890 系列即本表。
- 注意 A7C libmpr 是动态库带 DT_TEXTREL：运行时目录 `/usr/lib/libmpr.so`，按文件偏移补丁需要模组在内存里找已重定位的页（参照 A7III helper 做法）或走文件 bind-mount 路线（av-cam 启动前已加载，不适用）。

## 下一步

1. 在 A7C `av-cam.bin` 找 `size_rom_ntsc/pal`（A7III A27=30 0d 00 00 → 3376）、`timing_rt` 运行期副本、`reglist` 表。
2. 确认 A7C 的 1080 超采走的是不是这组 `fe_rec_0a/19`（4K 读出）路径；若是，则套 test21 + HD 行 1920×1280 + libmpr tkhd 3:2，即可得到 1080p 超采 squeezed OpenGate。
3. libmpr.so 的其余 5 个小点按 A7 III 的反汇编特征在 A7C libmpr.so 定位（sizetable 已落位 0x9AC890）。

脚本：`work/bionz_files/og_match_a7iii.py`、`og_parse_design.py`、`og_a7c_timing.py`、`og_mpr_a7c.py`、`og_mpr_dump.py`、`og_gen_header.py`。

## v15（2026-12-17 第四轮）：OpenGate 3:2 首个可上机版本

- 新文件 `fw202_src/mods/menu_a7c2/og_patch200.h`（由 `og_gen_header.py` 生成）：**409 个字节位点**（OG_PA/OG_OLD/OG_NEW），覆盖：
  - reglist 7 字节：rec18/34/35（绝对新值 1b/00/15）+ rec186..189（映射自 A7III 177..180，窗口 373→61、1706→2018）；
  - fe_rec_0a/19 各 64 个 u16 高度字段 +624；
  - dfe_rcv0/1、lnk0/1、img0/1、of0、mux0、drv、port5/6/9、trs_ntsc/pal、lnkw10/11/30/31 的全部 test21 差异（近似块按 A7C 自身值 + 同 delta 生成）；
  - timing_rom_ntsc 0x03E917C0 与 timing_rom_pal 0x03E91C10 的 (836,1718)→(707,2030) / (823,1718)→(696,2030)。
- 菜单：Cine 扩展页（vpg=5）新增第 4 行 **OpenGate 3:2**（第 5 行 返回），`og_toggle()` 全有/全无写并失败回滚；life off 自动还原。
- 构建：`artifacts/MenuA7C2_200.mod`，35,404 B，sha256 `04D09B7D16012145CC6FC586062F3A3FC40483FAF424280884BACD19872B0F4E`，已写入 `H:\mods\MenuA7C2_200.mod` 并回读一致。
- 未做/未验证：timing 运行期副本与 derived 字节（0x26）未定位未写；libmpr 未改（输出容器仍是 1920×1080，画面为 3:2 squeezed，后期按 1.185x 横向还原 1920×1280）；未上机实测。
## v16（2026-12-17 第五轮）：回退 OpenGate 菜单入口 + 菜单流畅性/闪回修复

实机 v15 反馈：4K60 下开 OpenGate 立即掉画面，切 4K30 重启，偶发卡死需抠电池。结论：
上游 A7III test21 只针对 **4K 24p(NTSC)/25p(PAL) 全画幅、照片模式先打补丁再转电影模式**；且必须同时设置
no-restart guard 位。A7C v15 在 4K60/30 直播模式下直接改 FE/DFE/timing ROM，破坏运行中管线。

v16 改动：
- 菜单第 5 页（Cine 扩展）移除 OpenGate 3:2 行，恢复 4 行（去拜耳 / 录像降噪 / 6K-1080 超采 / 返回）；不触碰 OG 位点（结构体 og_on 保留）。
- 旧菜单隐藏改为幂等：`a7c2_hide_old_menu` 同一 menu 只 `SET_POS(-2000,0)` 一次（原每 8ms tick 调一次触发 relayout）；`set_visible(1)` 及每次 `sync_refresh_*` 后强制重藏一次。
- 删除每 512ms 无条件 `MOVE_LAST + SET_ACTIVE` 抢图层（仅显示/模式切换时置顶一次）。
- 原生刷新瞬间 `mode==0` 不再立即让出：加 150ms 关闭防抖，避免闪回旧菜单/状态被清空。
- 构建：35,524 B，sha256 `54AE9D5644211FFF484BE78F4B3A4BC3D16F7E320D0ED5C6F3EDCFE49EF3DB20`，已写 H:\mods。
- OpenGate 仍待做：需要找 A7C 2.00 的 refresh-loop guard/no-restart 位和 timing 运行期副本/derived；并要针对 1080 超采实际 drive（不是 4K24 列）重新定位，不能在直播/录制中热打补丁。

## v17（2026-12-17 第六轮）：OpenGate 3:2 重新启用（test21 + VMAX + guard + 运行期同步）

- `og_patch200.h` 由 409 → **415 条**：追加 sensor timing ROM VMAX（NTSC 4K24 0x03E917B8/B9 `2C 0B→48 0D` = 2860→3400；PAL 4K25 0x03E91C08/09 `B4 0A→BC 0C` = 2740→3260），以及 S‑Ele Refresh 致命断言 NOP（0x0393C808/09 `3F 60→00 BF`）。全部 old 字节已对 av-cam.bin 校验通过。
- `menu_a7c2_sfx200.c`（v17）：恢复 Cine 扩展页第 4 行 `OpenGate 3:2`（第 5 行返回）；结构体保留 `og_on/og_arm_ms/og_err/og_guard_pa/og_guard_old/og_rt_n/og_pair_n/close_seen_ms`；`og_toggle` 两步确认（第一次点击后 8 秒内再点才执行）。
- `og_apply(1)` 流程（全部预检通过才写，失败回滚）：
  1. 415 条静态 old/new 字节校验；
  2. 读 GOT 槽 PA 0x046565C8 → guard 对象指针（0x64000000..0x65000000 且 4 字节对齐）→ 读 `[ptr+0xEE]`；
  3. 预扫运行期 `0x040D6800..0x04587400`：必须找到 mode28 rt_t18 旧值（+0x04=0x0E96、+0x08=0x80、+0x14=2、+0x10=1429、+0x18=1430、+0x24=0x0051762B），否则返回 E5 不写；
  4. 置 guard bit 0x40 → 写 415 条静态字节 → 运行期扫描把 rt_t18 改为 1699/1700/0x0060D7AB（+0x1A 若=1430 同步改 1700），并把运行期 timing pair (836,1718)→(707,2030) / (823,1718)→(696,2030)。
- 关闭：按 old/新反向恢复静态字节、运行期 rt_t18/pair、guard 原值。模组 life off 自动还原。
- 菜单失败显示诊断码：E1 静态字节 old 不符；E2 GOT 读失败；E3 guard 指针不合法；E4 guard 读失败；E5 运行期 rt_t18 预扫不到；E6 guard 写失败；E7 写入中途失败已回滚。
- 上机前提（重要）：**先在拍照/静态模式（不要录制、不要 4K60/4K30 直播模式）打开 OpenGate，再切电影模式 4K 24p（NTSC）**；输出为 3:2 squeezed 3840×2160（后期横向压缩 1.185x 还原 3:2）。禁止在 4K60/30 模式下开关；关闭前先切回拍照模式。
- 构建：`artifacts/MenuA7C2_200.mod`，37,600 B（code 37,028），sha256 `52550C15986CAC4938269C8F1F1C8233FCE647F6C0B58941CF58E10F731A1E0D`，已写 `H:\mods\MenuA7C2_200.mod` 并回读一致。
- 未做：A7C `timing_derived` 未定位（A7III 0x64201B6C 0x26→0x20），运行时由固件生成；4K24 路径有效帧率约 20fps（VMAX 2860→3400 的物理限制）。

## v18 (2026-12-17) — 1080p(HD24) OpenGate 与双入口
- Cine 扩展页新增两个独立入口：`OpenGate 4K`（v17 原 4K24 路线）与 `OpenGate 1080p`（HD24 路线），均两步确认（8 秒内再点确认），关闭任一入口会恢复对应补丁。
- 1080p 路线把 HD24 的静态列映射 `0x03E90CD4` 从 17 改为 14，并把 NTSC timing row19 `0x03E916D8` 24 字节克隆为 row28 的 OpenGate 参数（VMAX 3400，pair 707/2030）。
- 运行期扫描新增 HD24 描述符匹配（+0x10=1649/+0x18=1650 旧值；写入 1699/1700、+0x24=0x0060D7AB），并记录其物理地址与旧字节以精确回滚；运行期 timing pair (910,1154)→(707,2030) 同样记录地址后回滚。
- 修复关闭 OpenGate 时预检只统计旧值导致 `og_apply(0)` 提前返回的问题：关闭路径不再要求旧值计数，按模式精确恢复。
- 输出仍为 squeezed 16:9 容器（HD 1920x1080），未改 tkhd DAR；1080p 实际下采样/读出链路待实机验证。4K60 分支未实现。
- 构建：`MenuA7C2_200.mod` 39,484 B，code 38,908 B，bss 81,920 B；sha256 `0C6FB17942157668A44FCFC6471D155F6D07C035330937E9CAA9348C9535F549`；已校验并写入 SD `H:\mods`。


## 4K60 分支调研结论（2026-12-17）

结论：**A7C 2.00 / BIONZ X 上不能做出真 4K60，4K60 分支关闭，不制作假 4K60 入口。**

已逐层核对 `av-cam.bin`（PA base `0x035C6000`，17,394,576 B）：

| 层 | 结果 |
|---|---|
| 驱动模式表 `0x03E90F34`（47×u32） | 4K 相关仅 `0x13`（4K30 裁切）、`0x1f`（4K24 全幅）、`0x89`（4K25 PAL）；无 4K60 模式，也无带裁切的 4K60 模式。 |
| NTSC timing 表 `0x03E91510`（47×24B） | 4K30 行 index26：HMAX 440 / VMAX 2730 / pair 800,1427（30p）；4K24 行 index28：HMAX 525 / VMAX 2860 / pair 836,1718（24p）。把 VMAX 直接减半（约 1366）会小于该模式实际读出的 ~2194 行（A7III 同代表 col15/16 读数），传感器窗口/行周期不成立；且 line-time/readout 带宽不足。 |
| 编码启动行表 `config_start_param_avc` `0x03EA52B8`（148 行×0x64） | 全部 3840×2160 行只有 fr=2(29.97)、3(25)、5(23.976)，quality 11/12；没有 fr=0(59.94) / fr=1(50) 的 4K 行。 |
| `rec_fmt_tbl` `0x03E77D18`（19 行×16B） | 3840×2160 行只有 section=2/id=0 与 id=0x13；无 4K60 记录格式条目。 |
| 实测模式像素吞吐 | 4K24 全幅 FE 读出 3168×3426×23.976 ≈ 260 MP/s；4K30 裁切 2720×2830×29.97 ≈ 231 MP/s；HD120 2000×1124×119.88 ≈ 269 MP/s。A7C 各模式上限约 270 MP/s。真 4K60 需要 3840×2160×59.94 ≈ 497 MP/s（约 1.84× 上限）。 |
| 外部参考 | 松下 S5 用 IMX410 能做 4K60 是不同 LSI/读出接口与固件管线；A7C 的 BIONZ X 没有对应 4K60 传感器模式/编码行/资源表，不能照搬。 |

因此任何“4K60”只能通过 HD 读出放大、抽帧复制时间戳或改容器标称帧率伪造，属于假实现，未写入菜单、未改 SD 卡；SD 卡保持已实机确认的 v18（`0C6FB179...`）。后续可做的真实项目只剩：1080p OpenGate 实际 DAR/tkhd、PAL 4K25/HD25 验证、过热阈值等。

## v19 菜单底层加固与 OpenGate 入口修复（2026-12-17）

用户实机反馈 v18：点击 `OpenGate 4K` / `OpenGate 1080p` 会跳回原生老菜单；从普通分类切到插件分类会闪一次老菜单；触控/覆层偶尔卡顿。

根因与修复：
- **原生菜单位置被重置导致触摸穿透**：`Widget::getLocalPos()` 实为 `menu + 0x30 (Element 子对象) + 0x1c = menu+0x4c`（x 为 float）。原生刷新/动画重置 localPos 为 (0,0) 时，旧代码只看 `hidden_menu` 标志会跳过重压，原生菜单实际留在原点继续接收触摸，点击虚拟页第 3/4 行就同时触发插件页原生行（Look Picker / 屏幕校色等）→ 跳回老菜单。v19 在 `a7c2_hide_old_menu` 中读 `rd32(menu,0x4c)==0xC4FA0000`（-2000.0f）自检，一旦被重置立即重新 `SET_POS(-2000,0)`；每次 `a7c2_draw` 末尾 `a7c2_after_draw` 也做一次自检，并在需要时把自定义层 `MOVE_LAST`（仅在切页/原生重置时置顶，避免滑杆拖动每帧抢层）。
- **切插件分类闪老菜单**：删除 `tgt==7` 的 `a7c2_set_visible(0)`（此前会先把原生菜单拉回 (0,0) 再等下一 tick 重新覆盖）；进入 tab7 统一重置 `vpg=1/ui_sel=0`，并设置 `need_rehide=1`。
- **虚拟页触摸兜底**：tab7 非 1 页的行触摸在本地处理后强制 `return`，绝不回落到 `push_key_native(ENTER)`。
- **OpenGate 应用去阻塞**：`og_toggle` 只登记 `og_req`，下一 tick 安全点执行 `og_apply`；`og_apply` 改为整次只 open 一次 `/dev/mem` 的 fd 复用版本（`hr_rd_fd/hr_wr_fd`），避免 415 条补丁 + 运行期扫描反复 open/close；执行前后强制重藏旧菜单并恢复自定义层。
- 结果：`MenuA7C2_200.mod` 40,968 B，code 40,372 B，bss 81,920 B；sha256 `ACA1913AD4966370C568D73091D3DB4CED2B65DBB7C254DFFEF2C4C7A8674A7F`；已通过 `validate_payload.py` 并写入 `H:\mods\MenuA7C2_200.mod`（回读一致）。源码备份 `work\menu_a7c2_sfx200_v19.c`。

## v20 原生菜单 Element 隐藏（彻底阻断触摸穿透）

- 现象延续：只把原生菜单 localPos 压到 -2000，仍可能被原厂输入分发按屏幕坐标命中，导致点击自定义虚拟页（尤其 OpenGate 4K/1080p）同时触发底层插件页原生行并跳回老菜单。
- 修复：`a7c2_hide_old_menu` 在压出屏幕的同时调用 `gfxeng::Element::setVisible(false)`（`libObj+0x62d431`，先 `menu+0x30` 转到 Widget 的 Element 子对象），让渲染和命中测试都跳过原生菜单；恢复原生菜单（屏幕校色/经典菜单/让出子屏/关闭菜单/模块退出）时 `setVisible(true)` 并恢复 localPos (0,0)。每次 hide 都调用 setVisible(false)（已隐藏时内部 getter 直接返回，代价极低），可覆盖原生刷新把可见性改回 true 的情况。
- 构建：`MenuA7C2_200.mod` 41,116 B，code 40,520 B，bss 81,920 B；sha256 `10406FE9344D2366843B351F0ABF26C42310ED0516771CC36044E769595396B0`；已校验并写入 `H:\mods\MenuA7C2_200.mod`（回读一致）。源码备份 `work\menu_a7c2_sfx200_v20.c`，v19 备份 `work\MenuA7C2_200_v19_backup.mod`。

## v21 命中区封锁（彻底修复点 OpenGate 跳去其它插件）

- 实机反馈：点 OpenGate 4K/1080p 会跳到其它插件（如 Look Picker），再点操作容易卡不回来。根因不是 OpenGate 本身，而是**原生菜单行 Widget 仍在响应触摸**：`Widget::isHit`（libObj+0x618dc0）只看 worldRect（Element +0x60..0x6c）和命中边距（Widget +0x130..+0x136），**完全不看 Element 可见性**，因此 v19 移坐标 / v20 `Element::setVisible(false)` 都挡不住原厂输入分发；在插件页 r3/r4 位置上正好对应原生 Look Picker / 屏幕校色行，一点就触发了它们的原生触摸动作。
- 修复：新增 `a7c2_menu_hit_lock()`，调用 `Widget::setHitMargin(-32768,-32768,-32768,-32768)`（libObj+0x618d8d）把原生菜单根 Widget、7 个行 Widget（`menu+0x9350+r*0x1118`）和弹窗 Widget（`menu+0xfb20`）的命中边距压成负值；`isHit` 四个边界比较立即失败，触摸不再落到底层原生行。隐藏期间每 tick 重新应用（防原生布局改写），恢复原生菜单（关闭/经典菜单/让出子屏/模块退出）时把边距还原为 0 并把 localPos 归零。v21 去掉了 v20 的 `Element::setVisible(false)`，避免对原生菜单状态产生副作用。
- 构建：`MenuA7C2_200.mod` 41,200 B，code 40,604 B，bss 81,920 B；sha256 `033080c67d7adb47ee152dc254d331c7b7b6120a92aa657cbf6b487f122ab527`；`validate_payload.py` 通过；已写入 `H:\mods\MenuA7C2_200.mod`（回读一致）。源码备份 `work\menu_a7c2_sfx200_v21.c`，v20 备份 `work\MenuA7C2_200_v20_backup.mod`。

## v22 回退 hitMargin、按“实际绘制页”路由触摸、按键兜底（2026-12-17）

用户实机反馈 v21（与 v19 后期症状一致）：点部分按钮弹“暂时无法进行”；按镜头自定义 Fn 键先黑屏重启再回原菜单；插件页 OpenGate 4K 点击无反应、整个菜单卡住。

根因判断与修复：
- **移除 v20/v21 对原生菜单 Widget 的所有修改**：A7C 原厂菜单并没有触摸翻译（本机也没装 MenuTouchFull），原生行不会自己响应触摸；v21 每 tick 对根/7 行/弹窗调用 `Widget::setHitMargin(-32768,...)` 会干扰原生 WidgetSystem 的焦点/弹窗逻辑，并可能在触摸按下时让 WidgetSystem 卡在按压态，表现为菜单卡死、按键提示“暂时无法进行”。v22 只保留 v19 已验证的整块 `SET_POS(-2000,0)`，恢复原生菜单时归零。
- **按屏幕实际绘制页处理插件触摸**：新增 `shown_vpg`，每次 `a7c2_draw` 画 tab7 时写入当前真正显示的虚拟页（1/3/4/5）。触摸按下/抬起与按键入口都以 `shown_vpg` 为准；即使 `vpg` 在菜单刷新瞬间被重置为 1，点 OpenGate 4K/1080p 也不会落到原生第 1 页（之前 r3 会激活 LookPicker/滤镜、r4 会激活屏幕校色或弹“暂时无法进行”）。第 1 页行触摸前额外检查 `r < rows`。
- **吞掉菜单显示期间的未知 0x150100xx 按键**：镜头自定义 Fn/自定义键落到被移出屏幕的原生菜单会触发不可用弹窗或切回原菜单。现在只放行方向/OK/MENU 导航键，其余同前缀按键全部吃掉。
- **触屏响应修复**：插件页 4 个页签在手指按下瞬间切页（不再等抬起）；tab7 页签不再走原生“页面滚动”分支（之前手指竖滑 12px 就取消点击）；点击取消容差由 20px 放宽到 42px；Fn 面板横向滑动仅在右侧内容区（x>=295、|dx|>=52）触发；冷却期 25ms 内也跟踪手指抬起，修复快速点击漏 release 导致 `touching` 卡 1、下一次点击被当成拖动而失效的问题；点页签后焦点留在页列（focus_col=1），避免硬件 OK 误触执行第 1 行。
- 构建：`MenuA7C2_200.mod` 41,876 B，code 41,276 B，bss 81,920 B；sha256 `6166F4BDC4A0A6B1B6CDFACFD93245321840E7C4D758CB9EE92ED52377600591`；`validate_payload.py` 通过。源码备份 `work\menu_a7c2_sfx200_v22.c`，v21 备份 `work\MenuA7C2_200_v21_backup.mod`。

## v23 交互与界面补全（2026-12-17）

用户实机反馈 v22：部分按键无法触发，需要把功能做全、界面再优化。本版针对交互链路和可视反馈：

- **修复“不可见 Fn 态”吞按键**：旧版只有 tab7 的绘制路径会调用 `draw_fn_overlay`，在其它分类横滑出 Fn 后状态为 open 但画面不显示，后续点击全被 Fn 逻辑吞掉。v23 在所有分类（含原生行页）绘制末尾都调用 `draw_fn_overlay`，并在进入弹窗（mode==2）时强制清 `fn_open`；关闭 Fn 时置 `last_mode=0` 触发整帧重绘。
- **底部中间新增快捷 Fn 按钮**：`PNL_BTN_FN`/`LBL_BOT_FN` 占据底部 141..479 的原死区（居中，橙色高亮=已打开），点按即可开关面板，不再只靠隐藏手势；`a7c2_hit_test` 同步增加 `HIT_BTN_FN`。
- **快捷 Fn 面板扩充为 6 行并接上 OpenGate**：0=超采4K、1=1080超采、2=OpenGate 4K、3=OpenGate 1080p、4=对焦包围开始、5=返回；触摸与硬件方向+OK 共用 `fn_act()` 动作路径。OpenGate 值实时显示 开/关/再点确认/应用中/关闭中/E1..E8。
- **未知自定义键（镜头 Fn / C1 / C2 等）不再静默吞掉**：250ms 去抖后映射为开关快捷 Fn 面板（按下+抬起成对到达只翻一次），按键有可见反馈；方向/OK/MENU 仍走原导航。
- **恢复“快门音”虚拟页**：`VPG_N=5`，`VPG_PAGES={1,3,4,5,2}`，页签第 5 项为“快门音”，顶部页码按 VPG 索引显示 x/5；`shown_vpg` 合法范围由 3..5 拓宽到 2..5，按下即切页时同步 `sfx_refresh`。
- **触摸防误触**：Fn 面板打开时，手指按下不再触发底层虚拟页签/分类即时切换或对焦包围横滑杆；抬起后只按面板行执行动作（2/3 行 OpenGate 二次确认、4 行对焦包围启动并关菜单、5 行返回）。
- **界面状态着色**：`ui_row` 与 Fn 面板的值按状态着色（ON/开=绿，OFF/关=灰，E1..E8=红，再点确认/应用中/关闭中=橙），选中行白字；Fn 面板当前项加高亮底色。
- 构建：`MenuA7C2_200.mod` 44,168 B，code 43,568 B，bss 81,920 B，hooks=1；sha256 `F0FDCA190D47F3BA52F445A1B573BE5331CDCCB2F9A1CDBF6A9B6EE0E4E19E6A`；`validate_payload.py` 通过；已写入 `H:\mods\MenuA7C2_200.mod` 并回读一致。源码备份 `work\menu_a7c2_sfx200_v23.c`，SD 原 v22 备份 `work\MenuA7C2_200_v22_backup.mod`。

## v24 修复 E5 / 去拜耳无效 / 二级页跳回老菜单（2026-12-17）

用户实机反馈 v23 三个问题：OpenGate 4K 与 1080p 都显示 E5；“去拜耳 50%”等点不了；HDMI 等进入原生二级页后跳回老菜单。本版改动：

- **OpenGate 开启前自动撤超采**：`og_req==1` 时若 `k6_on`、4K 超采或 1080 超采处于开启状态，先调用对应关闭函数退回原厂读取路线，再执行 `og_apply(1)`，避免超采补丁改写的 timing/YC 表导致运行期 `rt_t18` 预扫失败（E5）。
- **E5 中文提示**：`og_row_val` 的 E5 显示改为“先切拍照”，并在 `val_color` 中按错误色显示，提示用户不要在 USB/电影/播放模式或录製中开启。
- **去拜耳 50% 修复与错误码**：`a7c2_life(1)` 启动即创建 `/tmp/jiritsu` 与 `/tmp/jiritsu/cine422`；`dcv_apply` 开启时也先确保两级目录存在；新增 `dcv_fail_code` 将读原厂表/写临时表/bind mount/回读校验/哈希/mount 冲突等失败映射为 E1..E7，显示在“去拜耳 50%”值列（成功为 ON，未开且无错为 OFF）。
- **二级页不再跳回老菜单**：`in_sub==1` 检测到原生打开了非弹窗子页时，不再 `set_visible(0)` 让出；改为记录 `notice_row`、`notice_until=now+2800ms`，向原生补发 `KEY_MENU_PRESS` 退回主列表，保持新菜单覆盖层并强制重藏老菜单；底部 Fn 条在提示期显示橙字“此项需原生菜单（左下）”，到期自动恢复。点击任意原生行时清除提示。插件页（tab7）逻辑和屏幕校色行不动。
- 构建：`MenuA7C2_200.mod` 45,116 B，bss 81,920 B，hooks=1；sha256 `B2994F8528992FB741B9E33E25C66A830207E9D8A1F982C573EDFD0BF22C16F2`；`validate_payload.py` 通过；已写入 `H:\mods\MenuA7C2_200.mod` 并 flush 回读一致。源码备份 `work\menu_a7c2_sfx200_v24.c`，mod 备份 `work\MenuA7C2_200_v24_backup.mod`。

## v25 二级/多级页面接入新菜单（2026-12-17）

用户希望不再出现“此项需原生菜单”的提示，而是点进原生二级页时直接用新菜单风格显示。v25 利用原生 `PAS_MenuListTab` 仍在屏外刷新同一组 7 个行控件的特点，做成通用接管：

- 按下任意原生行前记录该行在 `CmnViewSettingNode` 树中的子节点 `sub_enter_node`、行名称/值资源 ID 以及第一行名称 ID。
- 进入 `in_sub==1` 后若 350ms 内没有弹窗、行值未原地变化，但第一行名称资源 ID 变了且子节点有子项，则判定原生进入了下级行集，置 `sub_active=1`、`sub_node=sub_enter_node`，不再让出屏幕。
- 新增 `a7c2_draw_sub()`：左侧分类栏保留，中间页列隐藏，内容区 90..634 全宽显示 7 行（复用原生行控件标签/值），顶部显示当前层级标题（行名称资源）与 `选中/总数`，底栏 `< 返回`、快捷 Fn、`关闭菜单`。弹窗（mode==2）也在全宽布局里绘制。
- 新增 `a7c2_sub_tick()`：方向键/触摸移动用 `setItemSelectedBySRNum` + `MT_MENU_BINDING/REFRESH` 同步原生；确认键/点行发 `KEY_ENTER_PRESS`，320ms 后若第一行名称变化且子节点有子项则递归压栈（最多 4 层），若开弹窗则正常画全宽选项；`< 返回`、左键、MENU 发 `KEY_MENU_PRESS` 返回上一级；快捷 Fn 面板在二级页仍可用。支持触摸高亮/抬起触发与弹窗内点选。
- 兼容处理：`in_sub==1` 且 `menu` 仍在但 `mode==0` 的过渡窗口（900ms 内）不再被旧 `!mode` 分支立即清掉，交给 sub 检测；返回主菜单后的 350ms 内强制重绘，避免原生行控件异步回填造成旧行残留。未匹配到“行集变化”的行仍保留 v24 提示兜底。
- 构建：`MenuA7C2_200.mod` 51,908 B，code 51,136 B，bss 81,920 B，hooks=1；sha256 `41F8DAC0489A45EE1ED32B4ECE1F7969E98A2C19CFFC320DCDBA7207B27B9B30`；`validate_payload.py` 返回 0；已写入 `H:\mods\MenuA7C2_200.mod` 并 flush 回读一致。源码备份 `work\menu_a7c2_sfx200_v25.c`，mod 备份 `work\MenuA7C2_200_v25_backup.mod`。

## v26–v29 摘要

- **v26**：去拜耳 E5 修复（未知但结构完整的原厂表也允许 50% 缩放 + 缩放后哈希回读校验）；OpenGate 过渡保持；拍摄界面 Fn 菜单恢复位置/命中区（原生单例被移到 x=-2000 后延迟归位）。
- **v27**：撤掉把所有 `0x150100xx` 自定义键吞掉并映射快捷 Fn 的逻辑，只拦截方向/滚轮/OK/MENU，其余按键带 120ms pass 标记原样交还原生 EventQueue。
- **v28**：运行期 timing pair 改写增加 24B 时序行上下文校验（剔除 HD pair 静态伪命中 0x03E91B38 等）；OpenGate 应用后原生菜单被关闭时定时发送 MENU 重开。新增电影模式热改保护，但误用了 `CmnForUseMultipleViewStatus::getMovieModeStatus()`。
- **v29**：
  - v28 测试中 OpenGate 仍未执行，v29 暂时撤掉 `getMovieModeStatus()` 门禁以排除拦截，保留 v28 其余安全修复。**待验证更正**：旧版 `触控实现.md` 记录该函数在机身实测为拍照档 0 / 视频档 1（读全局 bit11），说明它可能是真实电影模式状态而非菜单能力标志；若撤掉后仍不执行，需查 `og_rt_scan` 扫描/E5 等原因，并最终补回可靠的模式门禁。详见 `docs/A7C_FW200_操作逻辑与底层执行链路.md` 6.4 节。
  - 修复显示值为 A7C II 规格（`RAW 32M`、`4K 60`）：原厂动态行值用 `VariantInfoArray` 按机型/设置选文本，旧代码只复制 resid 得到资源表默认变体。新增 `GEN_Label::setVariantInfo`（libObj ELF 0x3E85DC → 调用地址 +1）同步源标签变体数组；按 `VariantInfoArray` 内容签名（vptr + vector 元素 FNV）去重，仅在 rid/变体变化时深拷贝，避免每帧堆分配。
  - 成品：`MenuA7C2_200.mod` 53,576 B，code 52,872 B，bss 81,920 B，hooks=1；sha256 `EF949AD640FC7FE86D9427EF9A1661D380EAEF58BF7F848DA952394513366FF8`；`validate_payload.py` 通过；已写入 `H:\mods\MenuA7C2_200.mod` 并 flush 回读一致。源码备份 `work\menu_a7c2_sfx200_v29.c`，mod 备份 `work\MenuA7C2_200_v29_backup.mod`。

## v30 修复 OpenGate 重启 / 底部黑屏 / 按键状态机重做（2026-12-17）

用户实机反馈 v29：① 点 OpenGate 4K 或 1080p 全部直接重启；② 打开菜单时屏幕最下面黑掉近一半；③ 要求按 A7C 官方逻辑把交互按键重做一遍。

- **OpenGate 门禁恢复与双保险**：v29 恢复并确认 `CmnForUseMultipleViewStatus::getMovieModeStatus()`（`viewUnified2+0x4a173c`）读取的是当前电影模式状态（拍照 0 / 视频档 1），v29 将其误判为“菜单能力标志”而删门禁是错的。v30 新增 `og_is_movie_or_rec()`：`getMovieModeStatus()!=0 || CmnRecUtil::getMovRecSts()>0`（`viewUnified2+0x479cbc`，拍照 -1/0、电影档 1、录制中 2）。在 `og_toggle()` 点击时和 tick 执行 `og_req==1` 前各检查一次；命中则置 `og_err=5`（值列显示“先切拍照”，错误色），不再热改 sensor timing。关闭 OpenGate 不设门禁。
- **底部黑屏修复（variant 复制风暴）**：反汇编 `GEN_Label::setText(unsigned)`（libObj 0x3E946C）确认 rid 变化时会释放并清空 `+0x2d8` 的 `VariantInfoArray`，`setVariantInfo`（0x3E85DC）会 malloc/深拷贝数组并通过 `TextSprite::setString(VariantInfoArray*)`（0x62C012，写 TextSprite+0xa0）挂接。v29 的签名把 `vp` 指针与元素 36B 原始字节（含 `libra::String` 堆指针）都算入 FNV，原生刷新重建变体数组时签名每帧变化，导致每帧对十几个标签深拷贝/堆分配字体纹理重建，打开菜单后下半屏渲染被拖死。v30：只对 7 个值标签 `LBL_ROW_VAL0..+6` 同步 variant（名称标签只 `setText(rid)`）；`label_variant_sig` 只哈希每个 36B 元素的 `+0` 类型、`+4` resid、`+32` 数值（不哈希指针/键字符串对象）；150ms 节流，首次挂接/rid 变化立即复制；状态尾部新增 `last_var_ms`。
- **按键状态机按官方逻辑重做**：
  - 钩子可见时吞掉 `0x15010000..0x15010fff` 整段功能键层：方向/滚轮累积 `pending_v/h`，ENTER→`pending_ok`，MENU→`pending_menu`；
  - 新反查事件 ID：Fn press `0x15010192` / rel `0x15010191`，Play press `0x150100e2` / rel `0x150100e1`（Delete 0x15010182/181、AEL 0x15010122/121、AF-ON 0x15010172/171、AF/MF 0x15010162/161、C1 0x15010032/31 等一并列出）；
  - Fn：钩子 150ms 去抖置 `pending_fn`；tick 中不再开关快捷 Fn 面板，改为切到下一个顶层页签（`RAIL_TO_TAB` 下一个可用 tab，`set_selected_index(root,tgt)+sync_refresh_full+重新隐藏老菜单`，下一 tick 干净重绘）；二级页中 Fn 先 `a7c2_sub_go_back` 退回主菜单；
  - Play：钩子置 `pending_play`；tick 用 `a7c2_set_visible(0)+原生 MENU press` 干净关菜单，置 `play_phase=1/play_at_ms=now+230`，到点再 `push_key_native(KEY_PLAY_PRESS)` 切回放界面，避免老菜单闪现或卡死；
  - MENU：popup 取消/回退不变；主菜单内新增逐级返回——快捷 Fn 面板先关面板，插件虚拟页 `vpg>=2` 先回 `vpg=1`，否则关闭菜单；
  - 其余功能键（AF-ON、AEL、AF/MF、C1/C2、Delete、MOVIE、镜头自定义 Fn 等）菜单内全部吞掉禁用；`0x15010xxx` 之外模式拨盘/快门/电源仍放行给原生；
  - 状态尾部新增 `pending_play/play_phase/play_at_ms/last_var_ms`（BSS 静态断言通过）。
- 构建：`MenuA7C2_200.mod` 55,272 B，code 54,556 B，bss 81,920 B，hooks=1；sha256 `B4CA4F9BBB31A1C527FE0FF420C3ACB3E3787D5FF061F0C525542EAA58982E21`；`validate_payload.py` 通过；已写入 `H:\mods\MenuA7C2_200.mod` 并回读一致。源码备份 `work\menu_a7c2_sfx200_v30.c`，mod 备份 `work\MenuA7C2_200_v30_backup.mod`。

## v31 交互体感优化：绘制缓存 / 文本缓存 / 取消冷却锁（2026-12-17）

用户验收 v30 功能正常后，要求继续优化新菜单的交互体感，尽量降低延迟与卡顿。

**性能根因定位**：

1. `a7c2_draw()` 每次重绘都无条件重设 78 个面板和 33 个标签的位置/尺寸/颜色/描边/缩放，并调用 `show` 文字 setter；移动一次选中行也要发出数百次跨库 FFI，并触发原生控件反复布局，导致掉帧和拖影感。
2. `set_label_from_src()` 每次重绘都调用 `FN_LABEL_SET_RESID`（`GEN_Label::setText(rid)`）。由 v30 反汇编确认该调用会释放并清空 `dst+0x2d8` 的 `VariantInfoArray`，随后 `!dvp` 分支又立刻深拷贝变体（`setVariantInfo`），于是 7 个值标签每次重绘都在做堆分配/深拷贝，150ms 节流实际上被 `!dvp` 绕过；此外每个标签还每帧调用 `now_ms()`（`clock_gettime` 系统调用）。
3. `a7c2_tick()` 在每帧绘制后写 `cooldown_until = now + 20~30ms`，冷却期内直接 `return`，导致约 1~2 个帧周期的触摸轮询/确认补刷被整段跳过——快速连点、滑动起步和抬手后的下一次点击都会发木甚至丢失。
4. 对焦包围页滑杆拖动时 `apply_slider` 即使数值没变也置 `need_redraw=1`，在 125Hz tick 上限下连续全量重绘。

**v31 改动**：

- 在 `struct a7c2_state` 尾部新增 5 组面板缓存（`pnl_xy/pnl_wh/pnl_fill/pnl_edge/pnl_ew`）和 5 组标签缓存（`lbl_xy/lbl_szw/lbl_szh/lbl_scale/lbl_tint`），以及 `lbl_txt_sig[33]`、`drag_draw_ms`、`frame_now_ms`。`place_panel` / `style_panel` / `place_label_scaled` 改为按控件缓冲区地址定位索引；属性与缓存一致就直接跳过对应原生 setter。首次挂接、新建控件后把缓存置 `0xFFFFFFFF` 强制首帧全量写入。
- 新增 `label_set_text(s, dst, text)`：对短 UTF-8 文本做 FNV 哈希并加高两位类型标记缓存到 `lbl_txt_sig`；文本相同直接返回，不再调用 `GEN_Label::setTextDirect`。`set_label_from_src` / `set_label_rid` 共用同一缓存：rid 未变时跳过 `setText(rid)`；rid 变化才更新标签并清 `lbl_var_sig`。值标签变体检查仅在 rid 变化、`dvp==0`、或 `frame_now_ms - last_var_ms ≥ 150ms` 时进行，签名相同不调用 `setVariantInfo`。所有原直接 `FN_LABEL_SET_TEXT` 调用统一改为 `label_set_text`，保证缓存一致。
- 删除 tick 中冷却期 `return` 块（保留 `cooldown_until` 字段以兼容旧状态，进入该段立即清 0）。触摸状态机继续用 `touching/pressed_hit/touch_cancelled` 去重。
- `apply_slider` 改为返回 `int changed`；拖动中只在变化且距 `drag_draw_ms` ≥30ms 时重绘，默认按下立即绘一次，松手按保存的最后横坐标补最终值并刷新。松手检测增加 `was_dm == 3` 分支。
- tick 每次有效执行时把 `now` 写入 `s->frame_now_ms`（OpenGate 扫描后刷新时间点也同步更新）；`set_label_from_src` / `og_row_val` / 底栏提示判断优先使用该缓存，仅在为 0 时回退 `now_ms()`。
- 尺寸检查：`sizeof(struct a7c2_state)=0x13034 (77,876 B) ≤ 81,920 B`；新增字段全部位于现有 `__smod_bss` 内，无 `.data`、无新增 hook、无新增外部符号（链接重定位表与 v30 同一组目标）。

**构建与落盘**：`python tools\build_p200_menu.py` 成功，`validate_payload.py artifacts\MenuA7C2_200.mod` 通过；成品 56,476 B，code 55,792 B，bss 81,920 B，hooks=1，SHA256 `EB6ABBAAC55FCEDFBEE186E4FAFB151B4EFA4E6AA58A2DF17F6C7667AF91DC5C`；已写入 `H:\mods\MenuA7C2_200.mod`，`Write-VolumeCache -DriveLetter H` 后回读哈希一致。源码备份 `work\menu_a7c2_sfx200_v31.c`，mod 备份 `work\MenuA7C2_200_v31_backup.mod`。

## v32 禁用 OpenGate 4K / 1080p 入口（2026-12-17）

用户上机复核 v31：OpenGate 4K 与 1080p 仍会重启。结论是运行期通过 `/dev/mem` 热改 av-cam sensor timing/HD 描述符无法保证与 ISP/编码器/EVF 已初始化管线一致，看门狗复位属于硬件级限制，菜单 mod 不能安全暂停/重初始化整条管线；在 A7C FW 2.00 上继续尝试热改没有稳定路径。用户要求把两个入口改为界面显示“禁用”，点击不再触发重启。

**v32 改动**：

- `og_row_val()` 恒返回 UTF-8 “禁用”（`\xe7\xa6\x81\xe7\x94\xa8`），不再输出 `开/关/E5/再点确认/应用中` 等状态；`val_color()` 识别“禁”开头（E7 A6 81）返回 `C_DIM`，在插件页「Cine扩展」与快捷 Fn 面板中均显示灰色禁用。
- `og_toggle()` 改为只清零 `og_req/og_req_mode/og_arm_ms/og_pend_mode/og_err` 后立即返回，不再安排延迟请求；触摸、方向键/OK、Fn 面板触摸与硬件 OK 均走此函数，行为统一为无操作。
- `a7c2_tick()` 中的 OpenGate 执行段源码保留但用 `if (0)` 旁路（仅编译器死代码，不参与运行），实际 `if (s->og_req)` 只负责清零遗留字段，绝不调用 `og_apply()`；`a7c2_life(0)` 卸载也不再调用 `og_apply()`。
- 链接结果：`og_apply()` 及独占辅助函数因无有效引用被裁剪，成品 49,268 B（code 48,600 B，bss 81,920 B，hooks=1），比 v31 小 7,208 B；`validate_payload.py` 通过，无新增 hook/重定位组。
- SHA256：`330487687cf19d2a2b0ae0bd703fb020bbd5fe7aa5f8eedc3c36f5d75816eac7`；已写入 `H:\mods\MenuA7C2_200.mod`、刷新卷缓存并回读一致。源码备份 `work\menu_a7c2_sfx200_v32.c`，mod 备份 `work\MenuA7C2_200_v32_backup.mod`。

**素材复核（C0454.MP4）**：从 `H:\PRIVATE\M4ROOT\CLIP\C0454.MP4` 与同名 XML 读取，1920×1080、59.94p、AVC High 8-bit 4:2:0、约 54.4 Mbps（视频轨），编码正常、无 10-bit 4:2:2。该素材在低光室内、手持且合焦偏软，单凭容器/样本无法严格证明 6K→1080 超采样是否生效（6K-1080 补丁只切换内部 YC/APL0 路径，不写入文件元数据）。若需确证，需要固定机位、同一场景/曝光/焦距，分别关闭/开启 `6K-1080超采` 录制 1080p60，对细密纹理（报纸/网格/砖缝）做 A/B 对比。
