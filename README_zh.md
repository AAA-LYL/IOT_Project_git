# 物联网 Linux 设备端控制台

[English](./README.md)

基于 Qt Widgets 开发的 Linux 物联网网关与本地控制程序。项目将 MQTT 通信、本地传感器读取、灯光控制、摄像头采集、HTTP 图像推理、SQLite 历史记录、实时曲线和阈值告警整合到一个多房间监控界面中。

当前分支为 Linux 设备端实现。`windows` 分支用于保存不包含 Linux 字符设备访问的 Windows 桌面客户端版本。

## 主要功能

- 订阅 MQTT 传感器数据并解析 JSON 消息
- 向指定房间发布 MQTT 灯光控制命令
- MQTT 连接断开后自动定时重连
- 多房间监控和独立控制面板
- 通过 `/dev/gy39` 字符设备读取本地环境数据
- 通过 `/dev/dtsled` 字符设备控制本地 LED
- 使用 Qt Charts 展示实时环境数据曲线
- 使用 SQLite 保存、筛选和显示历史数据
- 支持监测项开关及上下限告警阈值设置
- 使用告警队列依次显示异常数据
- 摄像头预览和视频帧采集
- 将 Base64 图像提交至 HTTP 推理接口

## 技术栈

- C++17
- Qt 5 Widgets
- Qt Charts、SQL、Multimedia、Network、MQTT
- SQLite
- Linux 字符设备与 POSIX I/O
- MQTT、HTTP、JSON
- GStreamer 多媒体后端

## 源码结构

- `mainwindow.*`：MQTT 生命周期、房间管理和数据分发
- `controlpanel.*`：房间面板、曲线、摄像头和设备控制
- `local_controlpanel.*`、`i2c_val.*`：Linux 本地传感器读取和 LED 控制
- `camers.*`、`videoprober.*`：摄像头管理和视频帧探测
- `image_http.*`：Base64 图像转换和 HTTP 推理请求
- `q_sqlite.*`、`table.*`、`customsqltablemodel.*`：历史数据存储与展示
- `setdata.*`、`warning.*`、`warning_queue.*`：阈值设置和告警管理

## 环境要求

- Linux 和 Qt 5 开发工具
- Qt 模块：`core`、`gui`、`widgets`、`charts`、`sql`、`multimedia`、`multimediawidgets`、`network`、`mqtt`
- GStreamer 运行库和 Qt 多媒体插件
- 可访问的 MQTT Broker
- 可选的 HTTP 图像推理服务
- 可选的 `/dev/gy39`、`/dev/dtsled` 设备驱动

## 构建方法

```bash
qmake IOT_Project.pro
make -j$(nproc)
./IOT_Project
```

程序启动时会将 GStreamer 设置为 Qt Multimedia 的优先后端。

## 运行配置

运行前请在 `mainwindow.h` 中按实际环境修改：

- `mqtt`：MQTT Broker 地址
- `mqtt_pulish`：设备数据订阅主题
- `mqtt_topic`：控制命令发布主题
- `http_url`：图像推理服务地址
- `RoomMax`：房间数量

MQTT 客户端标识和占位账号由 `mainwindow.cpp` 中的 `MqttSetInt` 调用传入；公开部署时请将真实凭据放入配置文件或环境变量，不要提交到仓库。

本地硬件部分默认由 `/dev/gy39` 返回光照、温度、气压、湿度和海拔数据，并通过 `/dev/dtsled` 接收 LED 状态。没有对应驱动时，远程 MQTT、数据库、曲线和摄像头界面仍可开发调试，但本地传感器和 LED 操作不可用。

## 数据流程

```text
远程节点 -> MQTT Broker -> Linux Qt 控制台 -> 实时曲线 / SQLite / 告警
                                      |
本地传感器 <- /dev/gy39 --------------+
本地 LED   <- /dev/dtsled -------------+
                                      +-> MQTT 控制命令 -> 房间灯光
                                      +-> 摄像头帧 -> HTTP 推理服务
```

目标文件、Qt 自动生成文件、本地数据库、可执行文件和 Qt Creator 用户配置均未纳入版本控制。
