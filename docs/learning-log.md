# Learning Log

Problems I ran into, how I fixed them, and what I learned.

---

## 2026-12-30: Getting the board to talk to WSL

### 1. WSL couldn't see the board

- **Problem:** The board was plugged in, but Ubuntu had no device for it.
- **Cause:** Windows owns the USB ports, and WSL runs as a separate system.
- **Fix:** Used `usbipd` to hand the board over to WSL.

In PowerShell as administrator:

```powershell
usbipd list                          # find the board's BUSID
usbipd bind --busid <id>             # share it (normally once)
usbipd attach --wsl --busid <id>     # connect it to WSL
```

In Ubuntu, to check it worked:

```bash
ls /dev/ttyACM*
```

> **Remember:** run `attach` again after unplugging the board or restarting WSL.

### 2. Upload failed with "Permission denied"

- **Problem:** PlatformIO couldn't open `/dev/ttyACM0`.
- **Cause:** The port belongs to the `dialout` group, and my user wasn't in it.
- **Fix:** Added my user to the group, then restarted WSL.

```bash
sudo usermod -aG dialout $USER
```

> **Takeaway:** Linux treats devices as files, so file permissions apply to them too.

### 3. Choosing where Serial output goes

- **What I found:** The USB-C port connects to the ESP32-S3's built-in USB.
- **Setting:** `ARDUINO_USB_CDC_ON_BOOT=1` sends `Serial` to that port.

> **Takeaway:** Code can upload and run correctly but show nothing if the output goes to the wrong port.

---

## 2026-12-30: Timing without delay()

- **Goal:** Print a counter once per second.
- **Approach:** Compare `millis()` with the time of the last print.
- **Why not `delay()`:** It stops everything else in `loop()`, and the display will need regular updates.

> **Takeaway:** Subtracting unsigned times still works when `millis()` wraps back to zero.