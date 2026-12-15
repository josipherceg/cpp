# pimon

A small system monitor for the Raspberry Pi, written in C++17.
The code lives on the Mac and is built on the Pi.

```bash
scripts/pi.sh run
```

In VS Code, Cmd+Shift+B does the same.

## Steps

- [x] Print CPU temperature and uptime
- [ ] Add available memory (`MemAvailable` in `/proc/meminfo`)
- [ ] Log the values every minute as a systemd service
- [ ] Serve them as JSON behind nginx at `/status`
- [ ] Turn on `/dev/myled` when the Pi is too hot
