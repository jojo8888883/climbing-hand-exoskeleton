// Host-side test double. It neither opens a serial port nor waits in real time.
#pragma once
#include <array>
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

using byte = std::uint8_t;
using u16 = std::uint16_t;
constexpr int LOW=0, HIGH=1, SERIAL_8N1=0, OUTPUT=1, INPUT_PULLUP=2;
struct Port {
    template<class... T> void begin(T...) {}
    template<class T> void print(T) {}
    template<class T> void println(T) {}
};
inline Port Serial, Serial1;

namespace bench {
struct Event { unsigned long at; int id; int position; };
inline unsigned long now = 0;
inline std::vector<Event> motor;
inline std::vector<Event> light;
inline bool button = HIGH;
inline int right = 0, left = 0, next_right = 0, next_left = 0;
}
struct SCSCL {
    Port* pSerial = nullptr;
    void WritePos(byte id, u16 position, int, int) {
        assert(id>=1 && id<=5);
        bench::motor.push_back({bench::now, id, position});
    }
};
inline void pinMode(int, int) {}
inline unsigned long millis(){return bench::now;}
inline void delay(unsigned long ms){bench::now += ms;}
inline bool digitalRead(int pin){assert(pin==4);return bench::button;}
inline void digitalWrite(int pin,int status){
    assert(pin==40);
    bench::light.push_back({bench::now, pin, status});
}
inline int analogRead(int pin){
    assert(pin==5 || pin==6);
    // Change hand contact after the second OPEN command is issued.
    const bool after_release = bench::motor.size() >= 15;
    if (pin==5) return after_release ? bench::next_right : bench::right;
    return after_release ? bench::next_left : bench::left;
}
