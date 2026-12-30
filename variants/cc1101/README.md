# Variant 2: CC1101 radio module

[Back to the overview](../../README.md)

An ESP32 with a CC1101 module sends the codes of the original remote itself. It also
listens to the remote, so Home Assistant follows every press, and it can repeat the
command to reach sockets that are too far away. No soldering is needed.

![Wiring diagram](docs/wiring.png)

## Parts

| Qty | Part | Notes |
|-----|------|-------|
| 1 | [toom radio socket adapter set, 5 pieces](https://toom.de/p/funksteckdosenadapter-set-5-teilig/9450271) | Article 9450271: 4 sockets and 1 remote, 433.92 MHz |
| 1 | [ELEGOO ESP-WROOM-32 development board](https://www.amazon.de/dp/B0D8T5XD3P), USB-C | 30 pins, 29 x 51.7 mm |
| 1 | [CC1101 module, 433 MHz, with SMA antenna](https://www.amazon.de/gp/product/B0HGWGYD17) | 15 x 28 mm, 8 pins, 2.54 mm pitch |
| 8 | Jumper wires, female to female, 20 cm | They fit into the case uncut |
| 1 | USB-C cable and 5 V power supply | |
| 2 | 3D printed parts | Case body and snap lid, PETG |

You also need Home Assistant with ESPHome. A multimeter is useful to check the wiring.

## Wiring

| CC1101 pin | Name | ESP32 pin |
|------------|------|-----------|
| 1 | GND | GND |
| 2 | VCC | 3V3 |
| 3 | GDO0 | D4 (GPIO4) |
| 4 | CSN | D5 (GPIO5) |
| 5 | SCK | D18 (GPIO18) |
| 6 | MOSI | D23 (GPIO23) |
| 7 | MISO / GDO1 | D19 (GPIO19) |
| 8 | GDO2 | RX2 (GPIO16) |

1. Unplug USB while wiring.
2. VCC goes to 3V3 only. VIN carries 5 V and destroys the module.
3. The pins are on the back of the module, where left and right are swapped. Use the
   pin side in the diagram when you push the plugs on.
4. The pinout differs between modules, so check the print on yours. GND has continuity
   to the metal thread of the antenna socket.
5. Screw the antenna on before you connect power.

If the module is sometimes not detected after power on, add a 10 kOhm pull-up resistor
between CSN and 3V3. It was not needed in this build.

## Firmware

1. Copy `esphome/rf-gateway.yaml` into your ESPHome configuration folder.
2. Copy `esphome/remote_codes.yaml.example` there as `remote_codes.yaml`.
3. Add the entries of `esphome/secrets.yaml.example` to your `secrets.yaml`. Create the
   API key with `openssl rand -base64 32`.
4. Install over USB the first time. Later updates go over WiFi.

The log should show no `FF0F`, `0000` or `FFFF` error for the CC1101. If it does, check
MISO, MOSI, SCK and CSN.

## Learning the codes

Open the ESPHome log and press each button of the remote about six times, with one to
two seconds between presses. Each press shows lines like these:

```
Received RCSwitch Raw: protocol=4 data='111000000000000000001100'
Received RCSwitch Raw: protocol=2 data='00000000000000000000000000000011'
```

The remote sends every press in two formats and changes the codes from press to press:

| Format | Codes per button | Used for |
|--------|------------------|----------|
| 24 bits, protocol 4 | 4, rotating | Sending, any one of them works |
| 32 bits, protocol 2 | 2, alternating | Sending and following the remote, enter both |

Enter them in `remote_codes.yaml` and install again. Ignore shorter lines, they are cut
off frames. Then remove the `dump` lines in `rf-gateway.yaml` to keep the log quiet.

Keep `remote_codes.yaml` private. Anyone in radio range could switch your sockets with
these codes. The file is listed in `.gitignore`.

Other remotes may use one format only or other protocols. Adapt the `switch` and
`on_rc_switch` sections in that case.

## Home Assistant

| Entity | Purpose |
|--------|---------|
| Socket A to D | Switch the four sockets |
| Repeat remote | Sends every command of the remote once more, on by default |

- Repeating takes almost a second. The gateway cannot receive during that time, so leave
  a short pause between two presses.
- A press on the socket itself, or on the remote out of range, is not noticed.
- Nothing is switched when the ESP32 restarts.
- To show a socket as a light, change "Show as" in the entity settings.

## Case

![Case without lid](docs/case.png)

The case has a body and a snap lid, 70 x 58 x 38 mm without the antenna and the two lid
grips. It has been printed and works.

| File | Content |
|------|---------|
| `hardware/esp32-cc1101-case.3mf` | Both parts with print settings |
| `hardware/case-body.stl` | Body |
| `hardware/case-lid.stl` | Lid |

Print in PETG with 3 walls and 20 % infill, without supports: the body with its floor
down, the lid with its top side down. PLA was not tested.

1. Connect all wires and test everything before you close the case.
2. ESP32: pins up, tilt the USB end under the two fixed noses, then press the other end
   down until the arm clicks.
3. CC1101: pins up, put the antenna socket through the hole at an angle, then press the
   board down between the two arms.
4. Coil the wires into the free corner and press the lid on.
5. To open it, push up one lid grip first, then the other.

EN and BOOT are not reachable in the closed case.
