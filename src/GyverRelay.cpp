#include "GyverRelay.h"

GyverRelay::GyverRelay(GR_dir dir) {
    _dir = dir;
    output = false;   // выключить реле сразу
}

void GyverRelay::setDirection(GR_dir dir) {
    _dir = dir;
}

// вернёт выход, принимает время итерации в секундах
bool GyverRelay::compute(float dt) {
    float signal = input;
    if (dt > 0 && k != 0) {
        signal += (input - prevInput) * k / dt;
    }
    prevInput = input;
    
    if (signal < (setpoint - hysteresis / 2)) output = _dir;
    else if (signal > (setpoint + hysteresis / 2)) output = !_dir;
    return output;
}

bool GyverRelay::getResult() {
    uint32_t ms = millis();
    compute((ms - prevTime) / 1000.0f);
    prevTime = ms;
    return output;
}

bool GyverRelay::getResultTimer() {
    uint32_t ms = millis();
    if (ms - prevTime > dT) {
        prevTime = ms;
        compute(dT / 1000.0);
    }
    return output;
}
