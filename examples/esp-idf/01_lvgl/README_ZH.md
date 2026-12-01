# LVGL 触摸测试

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 400×300 单色 LVGL 9 界面中显示 CST836U 的两个触点，每个触点都有十字靶标和实时坐标。

## 硬件需求

ESP32-S3-Touch-RLCD-4.2B 开发板。开发板和 USB 数据线。

## 怎么运行

使用 **ESP-IDF v6.0.2**（[环境说明](../../../README_ZH.md)），在当前示例目录运行：

```sh
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

先用一根手指沿屏幕边缘滑动，再用两根手指分别拖动。抬起一指时，对应靶标消失，另一指的靶标继续跟随。

## 常见问题

反射式屏幕没有背光，需要在环境光下观察。
