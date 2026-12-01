# 固件

[English](README.md) | [简体中文](README_ZH.md)

适用于 ESP32-S3-Touch-RLCD-4.2B（ESP32-S3，16 MB Flash）。每个 BIN 均为完整的出厂固件，可从 `0x0` 烧录。文件名中的日期即版本。

| 文件 | 用途 |
| --- | --- |
| [ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261201.bin](ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261201.bin) | **推荐下载。** Drawing 支持双指触摸测试，可同时显示两个触点和实时坐标。 |
| [ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261125.bin](ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261125.bin) | 历史版本，供回退使用。 |

下载 BIN 后，在文件所在目录打开终端。连接开发板，使用支持数据传输的 USB 线，执行：

```sh
python -m pip install esptool
python -m esptool --chip esp32s3 erase-flash
python -m esptool --chip esp32s3 write-flash --flash-mode dio --flash-freq 80m --flash-size 16MB 0x0 ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261201.bin
```

芯片为 ESP32-S3，Flash 为 16 MB。烧录完成后重新上电，按照[出厂固件使用说明](../examples/factory/README_ZH.md)体验各应用。

擦除会清除设备中保存的 Wi-Fi、音量及激活相关信息，需要重新设置；不会删除 SD 卡里的文件。镜像包含所需的语音模型，用户存储分区保持空白，不包含个人图片或已保存的 Wi-Fi 配置。

出厂固件源码在 [examples/factory](../examples/factory/) 目录。
