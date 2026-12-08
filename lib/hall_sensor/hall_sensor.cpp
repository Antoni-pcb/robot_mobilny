#include "hall_sensor.h"

void HallSensor::update(){
    uint32_t now = millis();
    bool raw = read_raw();

    if(last_raw_ != raw){
        last_change_ = now;
        last_raw_ = raw;
        stable_ = false;
        return;
    }
    if(now - last_change_ < debounce_){
        return;
    }
    stable_ = true;
    if(raw != state_){
        if(raw){
            rose_flag_ = true;
            state_ = raw;
        }
        if(!raw){
            fell_flag_ = true;
            state_ = raw;
        }
        return;
    }
}

bool HallSensor::fell(){
    if(fell_flag_){
        fell_flag_ = false;
        rose_flag_ = false;
        return true;
    }
    return false;
}

bool HallSensor::rose(){
    if(rose_flag_){
        fell_flag_ = false;
        rose_flag_ = false;
        return true;
    }
    return false;
}
