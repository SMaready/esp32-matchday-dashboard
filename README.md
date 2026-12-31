# The Beautiful Game

A wall-mounted football dashboard for Manchester United, LA Galaxy and Chivas, running on an ESP32-S3 with a 5-inch display.

> **Status:** in progress.

See the [learning log](docs/learning-log.md) for problems I solved along the way.

## Planned features

- Next match for each team, with kickoff in local time
- Live score and match minute
- Team pages that switch automatically and stay on a live match
- Reconnects by itself if Wi-Fi drops

## Hardware

- Waveshare ESP32-S3 5-inch LCD board, 800x480
- 16 MB flash, 8 MB PSRAM

## Built with

- C++ on the Arduino framework
- PlatformIO
- LVGL for the interface
- ESPN's public match feed, which is unofficial (planned)

## Build and run

1. Install VS Code and the PlatformIO extension.
2. Clone this repo and open the folder.
3. Connect the board by USB.
4. Build and upload:

```
pio run --target upload
```