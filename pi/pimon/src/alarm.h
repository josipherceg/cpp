#pragma once

// Turns on /dev/myled (the kernel driver from my pi-drivers project) when the CPU is too hot.
class HeatAlarm {
public:
    explicit HeatAlarm(double limit) : limit_(limit) {}
    ~HeatAlarm();  // turns the LED off when pimon stops

    HeatAlarm(const HeatAlarm&) = delete;  // one alarm per LED
    HeatAlarm& operator=(const HeatAlarm&) = delete;

    void update(double temp);

private:
    double limit_;            // °C
    bool hot_ = false;
    bool ledMissing_ = false;  // so we complain once, not every minute
};
