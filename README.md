# IoT Linux Device Console

[中文说明](./README_zh.md)

A Qt Widgets application for Linux-based IoT gateways and local control devices. It combines MQTT communication, local sensor access, lighting control, camera capture, HTTP image inference, SQLite history, live charts, and threshold alarms in one multi-room monitoring console.

This branch contains the Linux device-side implementation. The `windows-android` branch contains the desktop client implementation without Linux character-device access.

## Features

- MQTT telemetry subscription and JSON message parsing
- MQTT lighting commands for individual rooms
- Automatic broker reconnection after connection loss
- Multi-room monitoring and control panels
- Local environmental data from the `/dev/gy39` character device
- Local LED control through the `/dev/dtsled` character device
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
- Linux character devices and POSIX I/O
- MQTT, HTTP, and JSON
- GStreamer multimedia backend

## Project Structure

- `mainwindow.*`: MQTT lifecycle, room management, and telemetry dispatch
- `controlpanel.*`: room dashboard, charts, camera, and device control
- `local_controlpanel.*` and `i2c_val.*`: Linux sensor access and local LED control
- `camers.*` and `videoprober.*`: camera management and video-frame probing
- `image_http.*`: Base64 image conversion and HTTP inference requests
- `q_sqlite.*`, `table.*`, and `customsqltablemodel.*`: historical data storage and presentation
- `setdata.*`, `warning.*`, and `warning_queue.*`: threshold settings and warning management

## Requirements

- Linux with Qt 5 development tools
- Qt modules: `core`, `gui`, `widgets`, `charts`, `sql`, `multimedia`, `multimediawidgets`, `network`, and `mqtt`
- GStreamer runtime and Qt multimedia plugins
- A reachable MQTT broker
- Optional HTTP image inference service
- Optional device drivers exposing `/dev/gy39` and `/dev/dtsled`

## Build

```bash
qmake IOT_Project.pro
make -j$(nproc)
./IOT_Project
```

The application selects GStreamer as its preferred Qt Multimedia backend at startup.

## Configuration

Update the following constants in `mainwindow.h` before running the application:

- `mqtt`: MQTT broker address
- `mqtt_pulish`: telemetry subscription topic
- `mqtt_topic`: control-command publication topic
- `http_url`: image inference endpoint
- `RoomMax`: number of rooms

MQTT client IDs and placeholder credentials are passed to `MqttSetInt` in `mainwindow.cpp`. Keep real credentials outside version control for public deployments.

The local hardware path expects `/dev/gy39` to return light, temperature, pressure, humidity, and altitude values, while `/dev/dtsled` accepts the local LED state. Remote MQTT, database, chart, and camera interfaces can still be developed without these drivers, but local sensor and LED operations will be unavailable.

## Data Flow

```text
Remote nodes -> MQTT broker -> Linux Qt console -> charts / SQLite / alarms
                                      |
Local sensor <- /dev/gy39 ------------+
Local LED    <- /dev/dtsled -----------+
                                      +-> MQTT commands -> room lighting
                                      +-> camera frames -> HTTP inference service
```

Generated object files, Qt MOC/UI output, local databases, executables, and Qt Creator user settings are excluded from version control.

