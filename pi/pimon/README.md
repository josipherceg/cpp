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
`scripts/pi.sh uninstall` removes the service.

## Steps

- [x] Print CPU temperature and uptime
- [x] Add available memory (`MemAvailable` in `/proc/meminfo`)
- [x] Log the values every minute as a systemd service
- [ ] Serve them as JSON behind nginx at `/status`
- [ ] Turn on `/dev/myled` when the Pi is too hot
