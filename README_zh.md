# 物联网监测与控制客户端

[English](./README.md)

基于 Qt Widgets 开发的多房间物联网监测与控制客户端。程序通过 MQTT 接收环境数据，实时展示变化曲线，使用 SQLite 保存历史记录，管理阈值告警并下发房间灯光控制命令；同时支持摄像头预览和 HTTP 图像推理服务。

当前分支为 Windows 桌面端实现。仓库中的 `linux` 分支用于保存 Linux 设备端版本。

## 主要功能

- 订阅 MQTT 传感器数据并解析 JSON 消息
- 向指定房间发布 MQTT 灯光控制命令
- MQTT 连接断开后自动定时重连
- 多房间监控和独立控制面板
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
- MQTT、HTTP、JSON

## 源码结构

- `mainwindow.*`：MQTT 生命周期、房间管理和数据分发
- `controlpanel.*`：房间面板、曲线、摄像头和设备控制
- `camers.*`、`videoprober.*`：摄像头管理和视频帧探测
- `image_http.*`：Base64 图像转换和 HTTP 推理请求
- `q_sqlite.*`、`table.*`、`customsqltablemodel.*`：历史数据存储与展示
- `setdata.*`、`warning.*`、`warning_queue.*`：阈值设置和告警管理
- `select.*`：桌面端数据选择界面

## 环境要求

- Qt 5 和可用的 Windows 桌面编译套件
- Qt 模块：`core`、`gui`、`widgets`、`charts`、`sql`、`multimedia`、`multimediawidgets`、`network`、`mqtt`
- 可访问的 MQTT Broker
- 可选的 HTTP 图像推理服务

## 构建方法

使用 Qt Creator 打开 `IOT_Project.pro` 并选择 Windows 桌面套件，也可以在已配置 Qt 环境的命令行中执行：

```powershell
qmake IOT_Project.pro
nmake
```

使用 MinGW 套件时，将 `nmake` 替换为 `mingw32-make`。

## 运行配置

运行前请在 `mainwindow.h` 中按实际环境修改：

- `mqtt`：MQTT Broker 地址
- `mqtt_pulish`：设备数据订阅主题
- `mqtt_topic`：控制命令发布主题
- `http_url`：图像推理服务地址
- `RoomMax`：房间数量

示例默认将 MQTT 和 HTTP 服务指向 `127.0.0.1`。MQTT 客户端标识和占位账号由 `mainwindow.cpp` 中的 `MqttSetInt` 调用传入；公开部署时请将真实凭据放入配置文件或环境变量，不要提交到仓库。

## 数据流程

```text
物联网节点 -> MQTT Broker -> Qt 桌面客户端 -> 实时曲线 / SQLite / 告警
                                        |
                                        +-> MQTT 控制命令 -> 房间灯光
                                        +-> 摄像头帧 -> HTTP 推理服务
```

目标文件、Qt 自动生成文件、本地数据库、可执行文件和 Qt Creator 用户配置均未纳入版本控制。
