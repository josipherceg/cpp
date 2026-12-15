#include <fstream>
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

int main() {
    try {
        // The kernel reports the temperature in thousandths of a degree.
        double temp = readNumber("/sys/class/thermal/thermal_zone0/temp") / 1000.0;
        double uptime = readNumber("/proc/uptime") / 3600.0;

        std::cout << "CPU temp: " << temp << " °C\n"
                  << "Uptime:   " << uptime << " hours\n";
    } catch (const std::exception& e) {
        std::cerr << "pimon: " << e.what() << '\n';
        return 1;
    }
}
