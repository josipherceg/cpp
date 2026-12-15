#include <csignal>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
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

// One set of measurements.
struct Reading {
    double temp;       // °C
    double uptime;     // hours
    double available;  // MB
    double total;      // MB
};

Reading takeReading() {
    Reading r;
    // The kernel reports the temperature in thousandths of a degree.
    r.temp = readNumber("/sys/class/thermal/thermal_zone0/temp") / 1000.0;
    r.uptime = readNumber("/proc/uptime") / 3600.0;
    r.available = readMemory("MemAvailable");
    r.total = readMemory("MemTotal");
    return r;
}

void printReading(const Reading& r) {
    std::cout << "CPU temp: " << r.temp << " °C\n"
              << "Uptime:   " << r.uptime << " hours\n"
              << "Memory:   " << r.available << " MB available of " << r.total << " MB\n";
}

// Writes one line per reading until the program is asked to stop.
void logReadings(int seconds) {
    // Ctrl+C sends SIGINT, systemd sends SIGTERM. Block them, so they wait for sigtimedwait
    // below instead of ending the program in the middle of something.
    sigset_t stopSignals;
    sigemptyset(&stopSignals);
    sigaddset(&stopSignals, SIGINT);
    sigaddset(&stopSignals, SIGTERM);
    sigprocmask(SIG_BLOCK, &stopSignals, nullptr);

    timespec interval{};
    interval.tv_sec = seconds;

    do {
        Reading r = takeReading();
        // endl, not '\n': it also flushes, so the line reaches the log right away.
        std::cout << "temp=" << r.temp << "C available=" << r.available << "MB uptime="
                  << r.uptime << "h" << std::endl;
        // Sleeps for the interval, but wakes up at once on a stop signal. -1 means time is up.
    } while (sigtimedwait(&stopSignals, nullptr, &interval) == -1);

    std::cout << "stopping" << std::endl;
}

// Turns "60" into 60. Rejects anything that isn't a whole number above zero.
int parseSeconds(const std::string& text) {
    std::istringstream in(text);
    int seconds;
    if (!(in >> seconds) || !in.eof() || seconds < 1)
        throw std::runtime_error("Not a valid number of seconds: " + text);
    return seconds;
}

// pimon                  print the values once
// pimon --log [seconds]  write a line every minute, or every [seconds]
int main(int argc, char* argv[]) {
    try {
        std::cout << std::fixed << std::setprecision(1);  // one decimal place

        if (argc == 1) {
            printReading(takeReading());
        } else if (std::string(argv[1]) == "--log" && argc <= 3) {
            logReadings(argc == 3 ? parseSeconds(argv[2]) : 60);
        } else {
            std::cerr << "Usage: pimon [--log [seconds]]\n";
            return 2;
        }
    } catch (const std::exception& e) {
        std::cerr << "pimon: " << e.what() << '\n';
        return 1;
    }
}
