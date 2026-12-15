# C++ for home projects

Small C++ examples I write for my home projects, mostly for learning how things
work close to the hardware. Each one is short and does one thing.

## Raspberry Pi

Written for a Raspberry Pi 1 Model B+ running Raspberry Pi OS Lite.

| Example | What it does | What it shows |
| --- | --- | --- |
| [`blink.cpp`](pi/blink.cpp) | Blinks an LED | GPIO registers, `mmap` |
| [`bme280.cpp`](pi/bme280.cpp) | Reads the chip ID of a BME280 sensor | I²C, RAII |
| [`pimon`](pi/pimon) | Shows the CPU temperature, uptime and available memory, in the terminal, in a log and as JSON | Reading `/sys` and `/proc`, signals, sockets, systemd |

### Build and run

You need `g++` on the Pi:

```bash
sudo apt install g++ make
```

**Single-file examples** build with one command, run on the Pi from the `pi/` folder:

```bash
g++ -std=c++17 -Wall -o blink blink.cpp && ./blink
```

```bash
g++ -std=c++17 -Wall -o bme280 bme280.cpp && ./bme280
```

**pimon** has its own Makefile. On the Pi, from `pi/pimon/`:

```bash
make && ./pimon
```

It can also be edited on another computer and built on the Pi over SSH. See the
[pimon README](pi/pimon/README.md).

### Wiring

**blink:** GPIO17 (pin 11) → 330 Ω resistor → LED → GND (pin 9), with the LED's
long leg on the resistor side.

**bme280:** turn on I²C in `sudo raspi-config` under Interface Options, then connect:

| Sensor | Raspberry Pi |
| --- | --- |
| VIN / VCC | 3.3 V (pin 1) |
| SDA | GPIO2 (pin 3) |
| SCL | GPIO3 (pin 5) |
| GND | GND (pin 6) |

The code expects the sensor at address `0x76`. Some modules use `0x77`.
