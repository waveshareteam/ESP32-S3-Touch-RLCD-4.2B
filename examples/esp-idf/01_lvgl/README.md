# LVGL touch test

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Displays up to two CST836U contacts on a 400 x 300 monochrome LVGL 9 screen. Each contact has a crosshair and live coordinates.

## Hardware Required

ESP32-S3-Touch-RLCD-4.2B development board. The development board and a USB data cable.

## How to Run

Use **ESP-IDF v6.0.2** (see the [product README](../../../README.md)), then run from this example directory:

```sh
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Slide one finger along the edges, then drag two fingers independently. Lift one finger and check that its crosshair disappears while the other follows your touch.

## Troubleshooting

The reflective display requires ambient light and has no backlight.
