/*
    This small I²C driver reads the chip ID of a BME280 sensor
    Enable I²C in sudo raspi-config (under Interface Options), save the code as bme280.cpp,
    then build and run it on the Pi: `g++ -std=c++17 -Wall -o bme280 bme280.cpp && ./bme280`
    A BME280 should answer 0x60. If you get 0x58, it's a BMP280, which has no humidity sensor; the two are often mixed up by sellers.
*/
#include <cstdint>
#include <cstdio>
#include <exception>
#include <stdexcept>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <unistd.h>

class I2cDevice {
public:
    I2cDevice(const char* bus, uint8_t address) : fd_(open(bus, O_RDWR)) {
        if (fd_ < 0) throw std::runtime_error("cannot open I2C bus");
        if (ioctl(fd_, I2C_SLAVE, address) < 0) {
            close(fd_);
            throw std::runtime_error("cannot select device");
        }
    }
    ~I2cDevice() { close(fd_); }              // RAII: always closed

    I2cDevice(const I2cDevice&) = delete;     // one owner per descriptor
    I2cDevice& operator=(const I2cDevice&) = delete;

    uint8_t readRegister(uint8_t reg) {
        uint8_t value = 0;
        if (write(fd_, &reg, 1) != 1 || read(fd_, &value, 1) != 1)
            throw std::runtime_error("I2C transfer failed");
        return value;
    }

private:
    int fd_;
};

int main() {
    try {
        I2cDevice sensor("/dev/i2c-1", 0x76);   // some modules use 0x77
        std::printf("Chip ID: 0x%02X\n", sensor.readRegister(0xD0));
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Error: %s\n", e.what());
        return 1;
    }
}
