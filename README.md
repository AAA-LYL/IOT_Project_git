# IoT Linux Device Console

基于 Qt Widgets 开发的 Linux 物联网设备端。程序通过 MQTT 接收多房间环境数据并下发灯光控制命令，同时集成本地 I2C 传感器、摄像头、HTTP 图像推理、SQLite 历史记录、实时曲线和阈值告警。

当前仓库分支说明：

- `linux`：Linux 设备端，本分支
- `windows-android`：Windows/Android 客户端，后续提交

## 主要功能

- 使用 Qt MQTT 订阅传感器数据，并通过 JSON 消息控制指定房间灯光
- 断线后定时重连 MQTT Broker
- 通过 `/dev/gy39` 读取光照、温度、气压、湿度和海拔数据
- 通过 `/dev/dtsled` 控制本地 LED 字符设备
- 采集摄像头画面，并将 Base64 图像提交到 HTTP 推理接口
- 使用 Qt Charts 展示实时数据曲线
- 使用 SQLite 按房间保存、查询和显示历史数据
- 支持监测项开关、上下限设置和告警队列展示

## 技术栈

- C++17
- Qt 5 Widgets / Charts / SQL / Multimedia / Network / MQTT
- SQLite
- Linux 字符设备与 POSIX I/O
- MQTT、HTTP、JSON
- GStreamer 多媒体后端

## 构建环境

需要安装 Qt 5，并确保当前 Qt Kit 包含以下模块：

```text
core gui widgets charts sql multimedia multimediawidgets network mqtt
```

在 Linux 终端执行：

```bash
qmake IOT_Project.pro
make -j$(nproc)
./IOT_Project
```

## 运行配置

运行前请在 `mainwindow.h` 中按实际环境修改：

- `mqtt`：MQTT Broker 地址
- `mqtt_pulish`：设备数据订阅主题
- `mqtt_topic`：控制命令发布主题
- `http_url`：图像推理服务地址
- `RoomMax`：房间数量

MQTT 客户端标识、用户名和密码当前在 `mainwindow.cpp` 的 `MqttSetInt` 调用处设置。公开部署时建议改为配置文件或环境变量，不要提交真实凭据。

本地硬件功能依赖 `/dev/gy39` 和 `/dev/dtsled`。缺少对应驱动时，远程 MQTT、数据库和界面功能仍可独立调试，但本地传感器及 LED 控制不可用。

## 数据流程

```text
传感器节点 -> MQTT Broker -> Linux Qt 设备端 -> 实时曲线 / SQLite / 告警
                                      |
                                      +-> MQTT 控制命令 -> 房间灯光
                                      +-> 摄像头帧 -> HTTP 推理服务
                                      +-> I2C 字符设备 -> 本地传感器与 LED
```

## 源码说明

- `mainwindow.*`：MQTT 连接、房间管理和全局数据分发
- `controlpanel.*`：房间监控、曲线、摄像头和控制面板
- `local_controlpanel.*`、`i2c_val.*`：Linux 本地硬件数据与 LED 控制
- `camers.*`、`videoprober.*`、`image_http.*`：摄像头采集、视频帧探测和 HTTP 推理
- `q_sqlite.*`、`table.*`、`customsqltablemodel.*`：历史数据存储与展示
- `setdata.*`、`warning.*`、`warning_queue.*`：阈值配置与告警管理

编译生成物、Qt 自动生成文件、运行数据库和 Qt Creator 用户配置均未纳入版本控制。
