#ifndef HALL_SENSOR_H
#define HALL_SENSOR_H

#include<Arduino.h>

class HallSensor {
public:
    HallSensor(int pin, uint32_t d): pin_{pin}, debounce_{d} {}
    void setup() { 
        pinMode(pin_, INPUT_PULLUP);
        bool raw = read_raw();
        last_raw_ = raw;
        state_ = raw;
        stable_ = true;
        last_change_ = millis();
    }
    void clear() { rose_flag_ = false; fell_flag_ = false; }
    void set_debounce(uint32_t d) { debounce_ = d; }
    void update();
    bool fell();
    bool rose();
private:
    bool read_raw() { return !digitalRead(pin_); }
    int pin_;
    bool last_raw_{false};
    uint32_t last_change_{0};
    uint32_t debounce_;

    bool state_{false};
    bool stable_{false};
    bool rose_flag_{false};
    bool fell_flag_{false};
};
    

#endif