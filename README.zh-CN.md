# LeLamp 5-DOF 具身智能机器人台灯复现指南

[English](./README.md) | [更新日志 (Changelog)](./CHANGELOG.md) | [完整图文专栏 (ansv.net)](https://ansv.net/knowledge-base/5dof-robotic-lamp/) | [English Manual](https://ansv.net/en/knowledge-base/5dof-robotic-lamp/)

本仓库整理了 5-DOF 桌面机器人台灯（**LeLamp**，基于 MIT 协议开源项目 [`norma-core/norma-core`](https://github.com/norma-core/norma-core) 衍生开发）的**全套结构件 STL、OrcaSlicer 切片工程、实付 BOM、高清接线图谱**，以及深度重构的 **ESP32-CAM 示教回放固件与双语 Web 控制台**。

---

## ✨ 相比原版的核心增强（ANSV 衍生版亮点）

- **3D 数字孪生实时联动（`digital_twin/`）**（[中文说明](./digital_twin/README.zh-CN.md) | [English](./digital_twin/README.md)）：基于 Three.js 构建的网页端 URDF/STL 数字孪生体（支持 **`EN / 中文`** 双语切换），实现真机 `10 Hz` 实→虚镜像、3D 滑块虚→实遥控、**47 颗灯珠逐段彩色体积光柱**、透视 X 光看舵机与一键启动（`start_twin.bat`）。
- **25 Hz 实测标定防撞保护与实时电流/负载曲线**（[标定实录](./firmware/STALL_AND_MOTION_CALIBRATION.md)）：基于 9 个空载动作实测基线标定（轻度 `520 mA / 60%` 持续 `75ms`、硬碰 `700 mA / 72%` 瞬停）。**承重重力轴（肩/肘/腕）悬停不砸桌，非承重轴（转盘/滚转）瞬间泄力至 `0 mA`**；前端支持 **`自动录`** 一键导出 `CSV` 与 `1200×420` 高清 `PNG`。
- **手掰示教 2 分钟录制与双模式回放**（[5.1 实战详解](https://ansv.net/knowledge-base/5dof-robotic-lamp/05-hand-teaching-replay-and-ota-safemode/)）：一键卸力后直接用手掰动机械臂示教，后台 20 Hz 采样最长支持 **2 分钟** 轨迹录制；支持 **匀速平滑模式** 与 **1:1 原速模式**、`0.5×～2.0×` 倍速、循环播放与 WS2812B 灯效混编。
- **一屏三栏中英双语 Web 控制台（`EN / 中文`）**：无需滚屏即可同时操控环形光效、五轴滑块、8 列总线实时遥测与示教回放区。
- **3 次异常重启 OTA 安全模式**：开机 12 秒内连续崩溃重启 3 次自动进入纯 Wi-Fi + OTA 救砖模式，封闭灯头无需拆壳接杜邦线。
- **开箱即用工程包**：全套 17 件 STL（[`stl/`](./stl/)）、Voron 2.4 6 盘切片工程（[`lamp-voron24-pla.3mf`](./slicing/lamp-voron24-pla.3mf)）、实付 BOM 总账（[`ANSV-LeLamp-BOM.xlsx`](./bom/ANSV-LeLamp-BOM.xlsx)）及中英双语烧录指南（[`FLASH_GUIDE.zh-CN.md`](./firmware/FLASH_GUIDE.zh-CN.md)）。

![ANSV 3D 数字孪生实时联动演示](./diagrams/digital_twin_demo.gif)

![ANSV 3D 数字孪生控制台（中文界面）](./diagrams/3d_twin_zh.png)

![ANSV 具身智能机器人台灯 Web 控制台（中文界面）](./diagrams/web_ui_zh.png)

---

## 仓库目录

```text
lelamp-build-guide/
├── README.md                      # 英文主页
├── README.zh-CN.md                # 中文主页
├── start_twin.bat                 # Windows 一键启动 3D 数字孪生脚本
├── digital_twin/                  # 独立 Three.js 3D 数字孪生包（中英双语界面、URDF + 18 个 STL）
├── bom/
│   ├── bom-checklist.md           # 实付 BOM 清单、采购规格与避坑红线
│   └── ANSV-LeLamp-BOM.xlsx       # 实付完整 BOM 总账（单台净物料 vs 从零全套）
├── diagrams/                      # 中英文高清 SVG 架构图、拓扑图、SOP 与接线图谱
├── docs/bench-debug-checklist.md  # 桌面联调速查表（FD 1M 波特率、ESP32 五项故障排查）
├── stl/                           # 全套 17 个结构件 STL 源文件（基于 MIT 协议衍生）
├── slicing/                       # 3D 打印结构件排盘与 OrcaSlicer 切片配置（lamp-voron24-pla.3mf）
├── firmware/
│   ├── FLASH_GUIDE.zh-CN.md       # 硬件接线、PlatformIO 编译、OTA 安全模式与 esptool 烧录指南（中文）
│   ├── FLASH_GUIDE.md             # Flashing & recovery guide (English)
│   └── espcam/                    # ESP32-CAM 双语 Web 控制台与示教回放完整固件源码
└── vision/                        # 后续视觉追踪与大模型交互实验（待补充）
```

---

## 已上线图文教程导航（ansv.net）

| 章节 | 标题 | 官网原文 |
| :---: | :--- | :--- |
| **1.1** | 系统架构拆解：串行总线舵机、Type-C 供电与交互架构 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/01-system-architecture/) |
| **1.2** | 动力与控制拓扑：单线半双工总线菊花链与 PD 12V 诱骗 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/01b-power-and-control-topology/) |
| **1.3** | 5-DOF 运动学与工作空间：关节分工、臂展与角度换算 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/01c-5dof-kinematics-and-workspace/) |
| **2.1** | 单台 ¥878 净用料与 ¥1,168 从零全套 BOM 实录（含辅料工具） | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/02-bom-selection-and-pitfalls/) |
| **2.2** | 为什么必须选 65° 短镜头与 1:345 齿比？核心机电选型考量 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/02b-lens-fov-and-gear-ratio/) |
| **3.1** | Voron 2.4 热床排盘与 Polymaker 哑光 PLA 结构件制造实战 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/03-3d-printing-and-slicing-troubleshooting/) |
| **3.2** | 开源硬件二次定制、承力分级与 M2 圆头自攻丝避坑 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/03b-custom-cad-and-structural-design/) |
| **4.1** | 上机装配必修课：FD 软件舵机 ID 烧录、2047 回中与串联实测 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/04b-servo-id-calibration-and-power-on-test/) |
| **4.2** | 打通机电经脉：ESP32-CAM 固件部署、灯带焊接与全系统联调 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/04c-esp32-firmware-and-servo-driver/) |
| **4.3** | 机械臂布线艺术与全机总装实战：隐藏线槽、100 mm 伸缩圈与零位标定 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/04-arm-wiring-assembly-and-calibration/) |
| **5.1** | 赋予台灯“肌肉记忆”：手掰示教 2 分钟录制回放与无线防砖升级 | [阅读原文](https://ansv.net/knowledge-base/5dof-robotic-lamp/05-hand-teaching-replay-and-ota-safemode/) |

---

## 核心接线与排坑图预览

![5-DOF 机器人台灯系统架构](./diagrams/fig01-system-architecture.svg)

![ESP32-CAM 裸板接线图谱与五项联调排查记录](./diagrams/fig43-05-esp32-wiring-and-debugging-cases.svg)

---

## 致谢与协议

- **上游硬件与固件**：[`norma-core/norma-core`](https://github.com/norma-core/norma-core)
- **飞特 FD 调试软件与 CH341SER 驱动**：官方 Gitee [`ftservo/fddebug`](https://gitee.com/ftservo/fddebug)
- **作者**：陈亚明（ANSV 微型执行器与精密传动仿真验证平台 · [ansv.net](https://ansv.net/)）
- **开源协议**：本仓库文档与图表采用 [MIT](./LICENSE) 协议开源。
