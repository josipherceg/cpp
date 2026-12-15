# pimon

A small system monitor for the Raspberry Pi, written in C++17.
The code lives on the Mac and is built on the Pi.

```bash
scripts/pi.sh run
```

In VS Code, Cmd+Shift+B does the same.

## Run as a service

`pimon --log` writes one line every minute. Install it as a systemd service that
starts at boot:

```bash
scripts/pi.sh install
```

Run the same command again after changing the code. To follow the log:

```bash
scripts/pi.sh log
```

Raspberry Pi OS keeps the log in memory, so it starts empty after a reboot.

## Show the values in a browser

`pimon --serve` is a small web server that returns the values as JSON. It only
listens on the Pi itself (port 8080), and nginx passes requests for `/status` to it.
`scripts/pi.sh install` installs it as a second service, `pimon-web`. Then connect
nginx to it, which is needed only once:

```bash
scripts/pi.sh install-nginx
```

Open <http://pie-o-near.local/status>, or use your own Pi's hostname.

`scripts/pi.sh uninstall` removes both services and the nginx setting.

## Heat alarm

While logging, pimon turns on `/dev/myled` when the CPU reaches 70 °C and turns it off
again at 65 °C. `/dev/myled` comes from a small kernel driver of mine. Without it, pimon
says so once in the log and works as usual.

To test the alarm without heating up the Pi, use a low limit, here 30 °C:

```bash
./pimon --log 5 30
```

## Steps

- [x] Print CPU temperature and uptime
- [x] Add available memory (`MemAvailable` in `/proc/meminfo`)
- [x] Log the values every minute as a systemd service
- [x] Serve them as JSON behind nginx at `/status`
- [x] Turn on `/dev/myled` when the Pi is too hot
