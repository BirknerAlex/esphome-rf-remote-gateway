# ESPHome RF Remote Gateway

Control cheap 433 MHz radio sockets from Home Assistant by wiring an ESP32 to the
original remote. No RF module and no extra electronic components are needed: the
ESP32 emulates the key presses, the remote does the transmitting.

![Wiring diagram](docs/wiring.png)

## Parts

| Qty | Part | Notes |
|-----|------|-------|
| 1 | [toom radio socket adapter set, 5 pieces](https://toom.de/p/funksteckdosenadapter-set-5-teilig/9450271) | Article 9450271: 4 sockets and 1 remote, 433.92 MHz |
| 1 | [ELEGOO ESP-WROOM-32 development board](https://www.amazon.de/dp/B0D8T5XD3P), USB-C | 30 pins, 29 x 51.7 mm |
| 8 | Jumper wires with female Dupont connector | 6 signals, GND, 3V3 |
| 1 | USB-C cable and power supply | Powers ESP32 and remote |
| - | Solder wire 0.8 mm, Sn99.3/Cu0.7, 2 % flux | About 330 °C tip temperature |
| 2 | 3D printed parts | Case body and snap lid, PLA |

Tools: soldering iron, sharp knife, 3D printer. You also need Home Assistant with ESPHome.

## Wiring

| Point | ESP32 pin | Function |
|-------|-----------|----------|
| 1 | D18 (GPIO18) | Common line, sockets A and B |
| 2 | D19 (GPIO19) | ON line, sockets A and C |
| 3 | D21 (GPIO21) | OFF line, sockets A and C |
| 4 | GND | Battery minus |
| 5 | 3V3 | Battery plus |
| 6 | D22 (GPIO22) | Common line, sockets C and D |
| 7 | D23 (GPIO23) | ON line, sockets B and D |
| 8 | D4 (GPIO4) | OFF line, sockets B and D |

The remote uses a key matrix. A key press connects two lines:

| Socket | On | Off | Home Assistant entity |
|--------|----|-----|-----------------------|
| A | 2 + 1 | 3 + 1 | Socket 1 |
| B | 7 + 1 | 8 + 1 | Socket 2 |
| C | 2 + 6 | 3 + 6 | Socket 3 |
| D | 7 + 6 | 8 + 6 | Socket 4 |

Points 7 and 8 were traced from a photo only and have not been confirmed on the
hardware. Before soldering them, power the ESP32 and briefly bridge the lower stripe
of the `B ON` or `B OFF` key to point 1. The socket should react.

## Soldering

1. Remove the CR2032 cell. Check the polarity of both battery contacts before wiring them.
2. Do not solder on the black key pads. They are carbon and do not take solder.
3. For points 1-3 and 6-8, scratch the solder mask off the trace until the copper is
   bright, tin it and solder the wire. Traces are thin, so keep it short.
4. Cut off or desolder the battery springs so the board fits into the case.
5. Never connect VIN (5 V) to the remote.

A printable holder for the board while soldering is in `hardware/pcb_solder_holder.3mf`.

![Solder points A to C](docs/solder-points.png)

## Firmware

1. Copy `esphome/remote.yaml` and `esphome/remote_press.h` into your ESPHome
   configuration folder (`/config/esphome/` in Home Assistant).
2. Add `wifi_ssid` and `wifi_password` to your `secrets.yaml`.
3. Install from the ESPHome dashboard or run `esphome run remote.yaml`.

If a socket does not react, set `REVERSE` to `true` in `remote_press.h`.

The sockets send no feedback. The ESP32 stores the last state and re-sends it after
a reboot, but presses made elsewhere are not tracked. To show a socket as a light,
change "Show as" in the Home Assistant entity settings.

## Case

`hardware/esp32-remote-case.3mf` contains the body and the snap lid (86 x 74 x 36 mm).
The antenna end of the remote board faces the USB wall. The case has not been test
printed in this version.

## License

[MIT](LICENSE)
