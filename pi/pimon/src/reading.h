#pragma once

// One set of measurements.
struct Reading {
    double temp;       // °C
    double uptime;     // hours
    double available;  // MB
    double total;      // MB
};

// Measures everything now. Throws std::runtime_error if a value can't be read.
Reading takeReading();
