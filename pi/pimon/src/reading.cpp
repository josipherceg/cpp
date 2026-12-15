#include "reading.h"

#include <fstream>
#include <stdexcept>
#include <string>

// "static" keeps these two functions private to this file.

// Reads the first number in a file, e.g. a value the kernel exposes in /sys or /proc.
static double readNumber(const std::string& path) {
    std::ifstream file(path);  // closes itself when the function ends: this is RAII
    double value;
    if (!(file >> value))
        throw std::runtime_error("Cannot read " + path);
    return value;
}

// Reads one value from /proc/meminfo, in MB. Its lines look like "MemAvailable:  317428 kB".
static double readMemory(const std::string& name) {
    std::ifstream file("/proc/meminfo");
    std::string word;
    while (file >> word) {  // read word by word until we reach the name
        double kilobytes;
        if (word == name + ":" && file >> kilobytes)
            return kilobytes / 1024.0;
    }
    throw std::runtime_error("Cannot read " + name + " from /proc/meminfo");
}

Reading takeReading() {
    Reading r;
    // The kernel reports the temperature in thousandths of a degree.
    r.temp = readNumber("/sys/class/thermal/thermal_zone0/temp") / 1000.0;
    r.uptime = readNumber("/proc/uptime") / 3600.0;
    r.available = readMemory("MemAvailable");
    r.total = readMemory("MemTotal");
    return r;
}
