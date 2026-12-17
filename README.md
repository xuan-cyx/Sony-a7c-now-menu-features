# Sony A7C New Menu（FW 2.00）

为 **索尼 ILCE-7C（A7C 一代，固件 2.00）** 制作的新版相机菜单与扩展功能 Mod，文件为 `MenuA7C2_200.mod`（SMOD-v2）。

> **逆向研究说明**
> 本项目中的全部代码、二进制补丁、菜单界面、构建工具与文档，均由 **GPT 6.3 Astra** 通过固件静态逆向、反汇编分析、协议分析和多轮迭代制作完成。它不是索尼官方软件，与索尼公司无关。
> 项目按 **MIT License** 开源：任何人都可以自由使用、修改、合并、发布、商用或二次开发，只需保留版权声明与许可证文本。完整条款见 [LICENSE](LICENSE)。

## 当前版本

- 版本：**v29**（2026-12-17）
- 成品文件：[`dist/MenuA7C2_200.mod`](dist/MenuA7C2_200.mod)
- 大小：53,576 字节
- SHA256：`EF949AD640FC7FE86D9427EF9A1661D380EAEF58BF7F848DA952394513366FF8`
- 适用：**ILCE-7C / A7C 一代 + 固件 2.00（av-cam `39119_05.2021111501`）**
- 不适用：A7C II、A7C R、A7M4 或其它固件版本，请勿混用。

## 功能概览

- **全新菜单覆盖层**：用 A7C II / A7M4 风格的纵向新菜单替换原厂菜单，保留分类栏、7 行列表、值列、状态着色和触摸/方向键操作。
- **原生二级页融合**：点击 HDMI 等会进入下级列表的项目时，不再跳回老菜单，而是在新菜单内以全宽列表显示二级/多级页面（最多 4 层），支持选项弹窗、`< 返回`、MENU 逐级返回。
- **快捷 Fn 面板**：底栏中间的“快捷 Fn”按钮或内容区横向滑动可呼出；包含：
  1. 超采 4K（ON / OFF）
  2. 1080 超采（ON / OFF）
  3. OpenGate 4K
  4. OpenGate 1080p
  5. 对焦包围开始
  6. 返回
- **OpenGate 3:2 模式**：把 A7C 的视频传感器读出扩展到 3:2 全高，输出 squeezed 画面（后期横向压缩还原 3:2）。提供 4K 与 1080p 两档。
- **去拜耳 50%**：Cine 扩展页中的去拜耳功能，临时挂载 cine422 图像处理表，并带 E1–E7 失败诊断码。自动适配结构完整的原厂表，不再因硬编码哈希差异报 E5；支持幂等开启/关闭。
- **底层菜单对象恢复（v26）**：修复原生 `PAS_MenuListTab` 对象被留在 x=-2000 的问题——覆盖层关闭后延迟恢复并在拍摄界面 Fn 菜单/原生菜单复用同一对象时自动归位，恢复触屏命中区。
- **原生按键逻辑修复（v27）**：菜单打开时方向/滚轮/OK/MENU 由新菜单本地处理，Fn、AF-ON、C1/C2、播放等其余按键原样交还原生事件队列，由原厂按原生逻辑禁用快捷键并处理播放键切换/返回，不再乱跳或重启。
- **OpenGate 执行修复（v29）**：撤掉 v28 错误的电影模式判断——`CmnForUseMultipleViewStatus::getMovieModeStatus()` 是“菜单中是否存在电影模式项”的能力标志（与 `getWBExistenceStatus` 同类），拍照模式下也返回 1，导致 OpenGate 永远报 E5“先切拍照”而不执行。恢复后按说明在拍照模式打开 OpenGate，再切电影模式录制。
- **显示值修正（v29）**：新菜单复制原生行值时同时复制 `GEN_Label` 的 `VariantInfoArray`，修复 A7C 一代被显示成资源表默认变体的问题（照片页的 `RAW 32M`、视频页的 `4K 60` 等 A7C II 规格），改为随本机机型/模式/设置变化的真实值（如 24M、本机支持的视频档位）。
- **OpenGate 安全修复（v28）**：运行期 timing pair 匹配加入 24B 时序行上下文校验，剔除静态/运行期非 timing 结构的伪命中（HD pair 静态 0x03E91B38 即伪命中），避免改写无关内存导致关闭菜单/重启；应用后原生菜单若被刷新关闭会自动发送 MENU 重开，重新接管显示。（v28 的电影模式判断已由 v29 撤销。）
- **快门音**：第 5 页“快门音”虚拟页保留。
- **交互修复**：触摸按下即切换页签、Fn 覆盖层防误触、按键去抖、状态着色。

更完整的使用步骤见 **[docs/操作说明.md](docs/操作说明.md)**，版本变更见 **[docs/版本说明.md](docs/版本说明.md)**，完整逆向过程与地址记录见 **[docs/开发记录_OpenGate与菜单移植.md](docs/开发记录_OpenGate与菜单移植.md)**。

## 安装方法

### 前提条件

1. 相机为 **ILCE-7C（A7C 一代）**，固件版本 **2.00**。
2. 相机已具备可加载 `/mods/*.mod` 的社区 SD-Boot / Mod Loader 环境（本项目只提供菜单 mod 本体，不包含引导程序，也不包含索尼固件）。
3. SD 卡为相机可识别的 FAT32/exFAT 文件系统。

### 安装步骤

1. 先备份 SD 卡上原有的 `mods` 目录和相机内重要照片。
2. 将 [`dist/MenuA7C2_200.mod`](dist/MenuA7C2_200.mod) 复制到 SD 卡根目录下的 `mods` 文件夹：
   ```text
   SD卡根目录/
   └── mods/
       └── MenuA7C2_200.mod
   ```
3. 覆盖前请确认旧版菜单 mod 已备份；同一张卡上不要同时放多个菜单 mod。
4. 在电脑上安全弹出 SD 卡（避免写入缓存未刷新导致文件损坏），再插入相机。
5. 相机开机，按机身 **MENU** 键呼出菜单，新界面应自动接管原厂菜单。
6. 如需恢复原厂菜单：关机 → 取出 SD 卡 → 在电脑上移走或重命名 `mods/MenuA7C2_200.mod` → 安全弹出 → 插回相机开机。

> 首次使用或更换大版本后，若出现旧界面残留/卡顿，建议关机取电池 10 秒再开机。插拔 SD 卡前请务必在电脑端“安全弹出”，避免 FAT 损坏或 boot guard 熔断导致 mod 全部不加载。

## 基本操作

- **触摸**：直接点击行、页签、底栏按钮；列表内上下滑动滚动；点确认类行生效。
- **硬件按键**：方向键移动焦点，中央 OK 确认；MENU 键关闭菜单或返回上一级；`< 返回` 按钮返回上一级。
- **二级页**：点 HDMI 等带下级列表的行 → 新菜单全宽二级页 → 选中并确认 → 弹窗内选择值 → `< 返回` / MENU 逐级退回。
- **快捷 Fn**：点底栏中间“快捷 Fn”，或在内容区横向滑动。
- **OpenGate 开启顺序（务必按此操作）**：
  1. 相机切到 **拍照/静态模式**，不要录像，不要处于 4K60/4K30 直播模式，不要连接 USB。
  2. 呼出快捷 Fn 面板。
  3. 点击 `OpenGate 4K` 或 `OpenGate 1080p`；若显示“再点确认”，再点一次。
  4. 等待值变为 `开` / `ON`。
  5. 切到 **电影模式 4K 24p（NTSC）** 开始录制。输出为 3:2 squeezed 画面，后期横向压缩还原 3:2；帧率受固件限制（实测约 20fps），不是标准 24/30fps。
  6. **关闭前必须先切回拍照/静态模式**，再在快捷 Fn 面板点同一项关闭。禁止在 4K60/4K30 模式或录制中开关。
  - 若显示 **E5 / “先切拍照”**：说明相机当前不在拍照模式、连着 USB、正在录制或处于 4K60/30 模式，先切回拍照模式再试。
- **去拜耳 50%**：在“Cine 扩展”页操作。成功显示 `ON`；未开启显示 `OFF`；失败显示 `E1`–`E7` 诊断码（E1 读原厂表失败、E2 写临时表失败、E3 bind mount 失败、E4 缩放/回读校验失败、E5 原厂表结构无法识别、E6 其他来源已挂载、E7 其它错误）。

## 故障排查

| 现象 | 处理 |
|---|---|
| 插入 SD 卡后完全没有新菜单 / 所有 mod 都不加载 | 确认文件路径是 `mods/MenuA7C2_200.mod`、文件名大小写一致、卡为 FAT32。若曾触发 boot guard，需要通过调试 shell 删除相机内 `/setting/a7c_boot/boot.guard` 和 `/setting/a7c_boot/disable`，再重启相机。 |
| 菜单卡死、点击无反应、旧菜单一闪 | 关机后取出电池再装回；确认 SD 卡已安全弹出，且没有残留旧版菜单 mod。仍异常时换回上一版备份。 |
| 点二级页仍跳到老菜单 | v25 已对复用同一行控件的原生二级页做通用接管；极少数使用独立界面的项目会退回底部提示“此项需原生菜单（左下）”，请记录项目名称反馈。 |
| OpenGate 显示 E5 / “先切拍照” | 切回拍照模式，断开 USB，停止录制，不要在 4K60/30 直播模式下开启；超采会在开启前自动撤销。 |
| 去拜耳显示 E1–E7 | 根据错误码检查 `/tmp/jiritsu` 目录、挂载冲突和原厂表读取；重启相机后再试。 |
| 相机无响应 | 强制关机并拔插电池；在电脑上移除 `mods/MenuA7C2_200.mod` 后开机恢复原厂菜单。 |

## 从源码构建

### 依赖

- Python 3.8+
- ARM GNU Toolchain（`arm-none-eabi-gcc`、`arm-none-eabi-ld`、`arm-none-eabi-readelf`，建议 15.x）
- 工具链可以通过以下任一方式提供给构建脚本：
  - 设置环境变量 `ARM_GCC_BIN` 指向工具链的 `bin` 目录；
  - 或把 `bin` 目录加入系统 `PATH`。

### 构建命令

```bash
# 1. 构建（默认输出 dist/MenuA7C2_200.mod）
python tools/build_p200_menu.py

# 2. 校验 SMOD-v2 结构、重定位表与双 FNV1a 校验和
python tools/validate_payload.py dist/MenuA7C2_200.mod
```

Windows PowerShell 示例：

```powershell
$env:ARM_GCC_BIN = "C:\path\to\arm-gnu-toolchain\bin"
python tools\build_p200_menu.py
python tools\validate_payload.py dist\MenuA7C2_200.mod
```

当前源码可复现出与仓库内成品完全一致的 SHA256：
`95031C23CFEE690C322D333965EA8CC06AF5FD1CB47D5B55D17B2C1DD708B0EA`。

构建脚本支持的参数：

```text
python tools/build_p200_menu.py src=<源码> name=<mod名称> out=<输出路径> bss=<bss字节数>
```

> 代码约束（改源码前必读）：
> - 编译选项为 `-fpie -fvisibility=hidden -Os`，bss 固定 81920 字节；
> - 禁止使用 `/`、`%`（无 `__aeabi_uidivmod` 链接，运行时会崩）；
> - 禁止生成 `.data.rel` 段和静态可写全局变量，需要持久化状态请放到 `struct a7c2_state` / bss；
> - 中文文案用 UTF-8 `\x..` 转义写入普通字符串，避免构建环境编码差异。

## 仓库结构

```text
.
├── README.md
├── LICENSE                         # MIT License
├── dist/
│   └── MenuA7C2_200.mod            # 可直接安装的 v25 成品
├── src/
│   ├── menu_a7c2_sfx200.c          # 主源码（菜单覆盖层、二级页、OpenGate、去拜耳、Fn）
│   ├── og_patch200.h               # OpenGate 补丁位点表
│   ├── menu_a7c2_trampoline200.S   # EventQueue::push hook 跳板
│   └── mod_v2.ld                   # SMOD-v2 链接脚本
├── tools/
│   ├── build_p200_menu.py          # 构建脚本
│   ├── pack_smod.py                # SMOD-v2 打包器
│   ├── validate_payload.py         # 成品校验
│   └── smod.py                     # SMOD 格式解析/校验库
├── resources/
│   └── reference_layout_ilce7c_fw200.txt  # FW 2.00 运行库布局
└── docs/
    ├── 操作说明.md
    ├── 版本说明.md
    └── 开发记录_OpenGate与菜单移植.md
```

## 致谢与上游参考

- OpenGate 补丁块的设计思路参考了社区项目 `ArcaneLantern/a7iii-open-gate-test`，本项目将其中的寄存器/读出表思路移植并重新定位到 ILCE-7C FW 2.00，具体过程记录在 `docs/开发记录_OpenGate与菜单移植.md`。
- 感谢社区 SD-Boot / Mod Loader 相关工作，使 `/mods/*.mod` 能够在相机上加载。

## 许可

本项目采用 **MIT License**，版权归 `xuan-cyx` 所有，详细条款见 [LICENSE](LICENSE)。

你可以按 MIT 协议自由修改、再发布、商用或闭源分发，只需保留原始版权声明和许可证文本。本项目不提供任何明示或暗示的担保；刷机、修改相机固件及相关操作存在风险，后果由使用者自行承担。