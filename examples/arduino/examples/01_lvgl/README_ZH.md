# LVGL 触摸测试

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 400×300 单色 LVGL 9 界面中显示 CST836U 的两个触点，每个触点都有十字靶标和实时坐标。

## 硬件需求

ESP32-S3-Touch-RLCD-4.2B 开发板。开发板和 USB 数据线。

## 怎么运行

安装 Arduino-ESP32 **3.3.12**，将项目文件夹位置设为 `examples/arduino`，或将其中的 `libraries` 复制到当前项目文件夹。打开 `01_lvgl.ino`，按以下设置上传。

| 工具菜单 | 取值 |
| --- | --- |
| 开发板 | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
| USB CDC On Boot | Enabled |

## 预期现象

先用一根手指沿屏幕边缘滑动，再用两根手指分别拖动。抬起一指时，对应靶标消失，另一指的靶标继续跟随。

## 常见问题

反射式屏幕没有背光，需要在环境光下观察。
