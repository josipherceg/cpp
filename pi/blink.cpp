/*
    - blink an LED through the registers
    Connect GPIO17 (physical pin 11) → 330 Ω resistor → LED → GND (pin 9), with the LED’s long leg on the resistor side.
    run it on pi: `g++ -std=c++17 -Wall -o blink blink.cpp && ./blink`
*/
#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int main() {
    int fd = open("/dev/gpiomem", O_RDWR | O_SYNC);
    if (fd < 0) { std::perror("open"); return 1; }

    void* mem = mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (mem == MAP_FAILED) { std::perror("mmap"); return 1; }

    auto* gpio = static_cast<volatile uint32_t*>(mem);
    constexpr uint32_t pin = 17;

    // GPFSEL1: 3 bits per pin, 001 = output
    constexpr uint32_t shift = (pin % 10) * 3;
    gpio[pin / 10] = (gpio[pin / 10] & ~(7u << shift)) | (1u << shift);

    for (int i = 0; i < 10; ++i) {
        gpio[7] = 1u << pin;    // GPSET0: pin high
        usleep(500000);
        gpio[10] = 1u << pin;   // GPCLR0: pin low
        usleep(500000);
    }
    munmap(mem, 4096);
}
