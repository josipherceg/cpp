#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

// Reads the first number in a file, e.g. a value the kernel exposes in /sys or /proc.
double readNumber(const std::string& path) {
    std::ifstream file(path);  // closes itself when the function ends: this is RAII
    double value;
    if (!(file >> value))
        throw std::runtime_error("Cannot read " + path);
    return value;
}

// Reads one value from /proc/meminfo, in MB. Its lines look like "MemAvailable:  317428 kB".
double readMemory(const std::string& name) {
    std::ifstream file("/proc/meminfo");
    std::string word;
    while (file >> word) {  // read word by word until we reach the name
        double kilobytes;
        if (word == name + ":" && file >> kilobytes)
            return kilobytes / 1024.0;
    }
    throw std::runtime_error("Cannot read " + name + " from /proc/meminfo");
}

int main() {
    try {
        // The kernel reports the temperature in thousandths of a degree.
        double temp = readNumber("/sys/class/thermal/thermal_zone0/temp") / 1000.0;
        double uptime = readNumber("/proc/uptime") / 3600.0;
        double available = readMemory("MemAvailable");
        double total = readMemory("MemTotal");

        std::cout << std::fixed << std::setprecision(1)  // one decimal place
                  << "CPU temp: " << temp << " °C\n"
                  << "Uptime:   " << uptime << " hours\n"
                  << "Memory:   " << available << " MB available of " << total << " MB\n";
    } catch (const std::exception& e) {
        std::cerr << "pimon: " << e.what() << '\n';
        return 1;
    }
}
