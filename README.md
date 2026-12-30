# ESPHome RF Remote Gateway

Control cheap 433 MHz radio sockets from Home Assistant with an ESP32 and ESPHome.
There are two ways to build it, both with wiring diagram, firmware and a printable case.

| | [1: Original remote](variants/original-remote/README.md) | [2: CC1101 radio module](variants/cc1101/README.md) |
|---|---|---|
| How it works | The ESP32 presses the keys of the original remote | The ESP32 sends and receives the radio codes itself |
| Extra hardware | None | CC1101 module with antenna |
| Soldering | Yes, on thin traces of the remote | No, only plug-on jumper wires |
| Original remote | Built into the gateway | Stays usable |
| Follows presses on the remote | No | Yes, and can repeat them for more range |
| Learning the codes | Not needed | Once, from the ESPHome log |

Variant 2 is the better choice for most builds. Variant 1 needs no radio module and
no knowledge of the radio protocol, so it also suits remotes whose codes cannot be replayed.

## Layout

```
variants/
  original-remote/   ESP32 wired to the remote
  cc1101/            ESP32 with a CC1101 module
```

Each variant has its own `README.md` and the folders `docs/`, `esphome/` and `hardware/`.

## Tested with

- [toom radio socket adapter set, 5 pieces](https://toom.de/p/funksteckdosenadapter-set-5-teilig/9450271), article 9450271: 4 sockets and 1 remote, 433.92 MHz
- [ELEGOO ESP-WROOM-32 development board](https://www.amazon.de/dp/B0D8T5XD3P), USB-C, 30 pins

The sockets send no feedback in either variant, so Home Assistant always shows an
assumed state. Do not use them for heaters or anything else that must reliably switch off.

## License

[MIT](LICENSE)
