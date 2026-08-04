# IoT Monitoring and Control Client

[中文说明](./README_zh.md)

A Qt Widgets desktop client for multi-room IoT monitoring and control. The application receives environmental telemetry through MQTT, displays real-time trends, stores historical records in SQLite, manages threshold alarms, controls room lighting, and optionally sends camera frames to an HTTP inference service.

This branch contains the Windows desktop implementation. The repository also uses a separate `linux` branch for the Linux device-side implementation.

## Features

- MQTT telemetry subscription and JSON message parsing
- MQTT lighting commands for individual rooms
- Automatic broker reconnection after connection loss
- Multi-room monitoring and control panels
- Live environmental charts with Qt Charts
- SQLite history storage, filtering, and table display
- Configurable monitoring items and upper/lower alarm thresholds
- Queued warning windows for abnormal measurements
- Camera preview and video-frame capture
- Base64 image upload to an HTTP inference endpoint

## Technology Stack

- C++17
- Qt 5 Widgets
- Qt Charts, SQL, Multimedia, Network, and MQTT
- SQLite
- MQTT, HTTP, and JSON

## Project Structure

- `mainwindow.*`: MQTT lifecycle, room management, and telemetry dispatch
- `controlpanel.*`: room dashboard, charts, camera, and device control
- `camers.*` and `videoprober.*`: camera management and video-frame probing
- `image_http.*`: Base64 image conversion and HTTP inference requests
- `q_sqlite.*`, `table.*`, and `customsqltablemodel.*`: historical data storage and presentation
- `setdata.*`, `warning.*`, and `warning_queue.*`: threshold settings and warning management
- `select.*`: data-selection interface for the desktop client

## Requirements

- Qt 5 with a desktop compiler kit
- Qt modules: `core`, `gui`, `widgets`, `charts`, `sql`, `multimedia`, `multimediawidgets`, `network`, and `mqtt`
- A reachable MQTT broker
- Optional HTTP image inference service

## Build

Open `IOT_Project.pro` in Qt Creator and select a Windows desktop kit, or build from a Qt-enabled command prompt:

```powershell
qmake IOT_Project.pro
nmake
```

Use `mingw32-make` instead of `nmake` when building with a MinGW kit.

## Configuration

Update the following constants in `mainwindow.h` before running the application:

- `mqtt`: MQTT broker address
- `mqtt_pulish`: telemetry subscription topic
- `mqtt_topic`: control-command publication topic
- `http_url`: image inference endpoint
- `RoomMax`: number of rooms

The sample currently points MQTT and HTTP traffic to `127.0.0.1`. MQTT client IDs and placeholder credentials are passed to `MqttSetInt` in `mainwindow.cpp`. Keep real credentials outside version control for public deployments.

## Data Flow

```text
IoT nodes -> MQTT broker -> Qt desktop client -> charts / SQLite / alarms
                                      |
                                      +-> MQTT commands -> room lighting
                                      +-> camera frames -> HTTP inference service
```

Generated object files, Qt MOC/UI output, local databases, executables, and Qt Creator user settings are excluded from version control.

