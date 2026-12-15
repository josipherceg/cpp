#include <csignal>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "alarm.h"
#include "reading.h"
#include "server.h"

void printReading(const Reading& r) {
    std::cout << "CPU temp: " << r.temp << " °C\n"
              << "Uptime:   " << r.uptime << " hours\n"
              << "Memory:   " << r.available << " MB available of " << r.total << " MB\n";
}

// Writes one line per reading until the program is asked to stop.
// Turns on the LED while the CPU is at or above the limit (°C).
void logReadings(int seconds, int limit) {
    // Ctrl+C sends SIGINT, systemd sends SIGTERM. Block them, so they wait for sigtimedwait
    // below instead of ending the program in the middle of something.
    sigset_t stopSignals;
    sigemptyset(&stopSignals);
    sigaddset(&stopSignals, SIGINT);
    sigaddset(&stopSignals, SIGTERM);
    sigprocmask(SIG_BLOCK, &stopSignals, nullptr);

    timespec interval{};
    interval.tv_sec = seconds;

    HeatAlarm alarm(limit);

    do {
        Reading r = takeReading();
        // endl, not '\n': it also flushes, so the line reaches the log right away.
        std::cout << "temp=" << r.temp << "C available=" << r.available << "MB uptime="
                  << r.uptime << "h" << std::endl;
        alarm.update(r.temp);
        // Sleeps for the interval, but wakes up at once on a stop signal. -1 means time is up.
    } while (sigtimedwait(&stopSignals, nullptr, &interval) == -1);

    std::cout << "stopping" << std::endl;
}

// Turns "60" into 60. Rejects anything that isn't a whole number from 1 to max.
int parseNumber(const std::string& text, int max) {
    std::istringstream in(text);
    int number;
    if (!(in >> number) || !in.eof() || number < 1 || number > max)
        throw std::runtime_error("Not a valid number: " + text);
    return number;
}

// pimon                          print the values once
// pimon --log [seconds] [limit]  write a line every 60 [seconds], LED on from 70 [limit] °C
// pimon --serve [port]           answer web requests on port 8080, or [port]
int main(int argc, char* argv[]) {
    try {
        std::cout << std::fixed << std::setprecision(1);  // one decimal place

        if (argc == 1) {
            printReading(takeReading());
        } else if (std::string(argv[1]) == "--log" && argc <= 4) {
            int seconds = argc >= 3 ? parseNumber(argv[2], 86400) : 60;
            int limit = argc == 4 ? parseNumber(argv[3], 100) : 70;
            logReadings(seconds, limit);
        } else if (std::string(argv[1]) == "--serve" && argc <= 3) {
            serve(argc == 3 ? parseNumber(argv[2], 65535) : 8080);
        } else {
            std::cerr << "Usage: pimon [--log [seconds] [limit] | --serve [port]]\n";
            return 2;
        }
    } catch (const std::exception& e) {
        std::cerr << "pimon: " << e.what() << '\n';
        return 1;
    }
}
