# Firmware

[English](README.md) | [简体中文](README_ZH.md)

For ESP32-S3-Touch-RLCD-4.2B (ESP32-S3, 16 MB Flash). Each BIN is a complete factory image you can flash at `0x0`. The date in the filename identifies the version.

| File | Purpose |
| --- | --- |
| [ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261201.bin](ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261201.bin) | **Recommended.** The Drawing app shows two touch points and their live coordinates. |
| [ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261125.bin](ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261125.bin) | Previous version for rollback. |

Download the BIN and open a terminal in its directory. Connect the board using a USB data cable, then run:

```sh
python -m pip install esptool
python -m esptool --chip esp32s3 erase-flash
python -m esptool --chip esp32s3 write-flash --flash-mode dio --flash-freq 80m --flash-size 16MB 0x0 ESP32-S3-Touch-RLCD-4.2B_FactoryOnly_20261201.bin
```

The target is ESP32-S3 with 16 MB Flash. After flashing, power the board on again and follow the [factory firmware user guide](../examples/factory/README.md) to try the apps.

Erasing clears saved Wi-Fi, volume, and activation information, which must be set up again. Files on the SD card are unaffected. The image includes the required speech model; user storage is blank, with no personal photos or saved Wi-Fi credentials.

The factory firmware source is in [examples/factory](../examples/factory/).
