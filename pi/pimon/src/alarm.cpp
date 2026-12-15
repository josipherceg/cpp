#include "alarm.h"

#include <fcntl.h>
#include <iostream>
#include <unistd.h>

// Sets the LED. Returns false if that fails, e.g. because the driver isn't loaded.
static bool setLed(bool on) {
    // open, not ofstream: ofstream would try to create the file if the driver isn't loaded
    int fd = open("/dev/myled", O_RDWR);
    if (fd < 0) return false;

    const char wanted = on ? '1' : '0';
    char current = 0;
    bool ok = read(fd, &current, 1) == 1;
    // Write only on a change, because the driver logs every write
    if (ok && current != wanted) ok = write(fd, &wanted, 1) == 1;

    close(fd);
    return ok;
}

HeatAlarm::~HeatAlarm() {
    setLed(false);
}

void HeatAlarm::update(double temp) {
    // On at the limit, off 5 degrees below it. The gap (hysteresis) stops the LED
    // from switching on and off all the time when the temperature is near the limit.
    if (!hot_ && temp >= limit_) {
        hot_ = true;
        std::cout << "too hot: " << temp << "C" << std::endl;
    } else if (hot_ && temp <= limit_ - 5) {
        hot_ = false;
        std::cout << "cooled down: " << temp << "C" << std::endl;
    }

    // Done on every reading, so it also works if the driver is loaded later
    bool missing = !setLed(hot_);
    if (missing && !ledMissing_)
        std::cerr << "pimon: cannot use /dev/myled, is the driver loaded?" << std::endl;
    ledMissing_ = missing;
}
