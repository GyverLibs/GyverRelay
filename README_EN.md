This is an automatic translation and may be incorrect in some places. See the source README and examples for authoritative information.

[![latest](https://img.shields.io/github/v/release/GyverLibs/GyverRelay.svg?color=brightgreen)](https://github.com/GyverLibs/GyverRelay/releases/latest/download/GyverRelay.zip)
[![PIO](https://badges.registry.platformio.org/packages/gyverlibs/library/GyverRelay.svg)](https://registry.platformio.org/libraries/gyverlibs/GyverRelay)
[![Foo](https://img.shields.io/badge/Website-AlexGyver.ru-blue.svg?style=flat-square)](https://alexgyver.ru/)
[![Foo](https://img.shields.io/badge/%E2%82%BD%24%E2%82%AC%20%D0%9F%D0%BE%D0%B4%D0%B4%D0%B5%D1%80%D0%B6%D0%B0%D1%82%D1%8C-%D0%B0%D0%B2%D1%82%D0%BE%D1%80%D0%B0-orange.svg?style=flat-square)](https://alexgyver.ru/support_alex/)
[![Foo](https://img.shields.io/badge/README-ENGLISH-blueviolet.svg?style=flat-square)](https://github-com.translate.goog/GyverLibs/GyverRelay?_x_tr_sl=ru&_x_tr_tl=en)  

[![Foo](https://img.shields.io/badge/ПОДПИСАТЬСЯ-НА%20ОБНОВЛЕНИЯ-brightgreen.svg?style=social&logo=telegram&color=blue)](https://t.me/GyverLibs)

# GyverRelay
GyverRelay – Classic Relay Regulator Library for Arduino
- Feedback on the rate of change of magnitude
- Setting up hysteresis, OS gain, direction of regulation
- Returns the result on the built-in timer or in manual mode

### Compatibility
Compatible with all Arduino platforms (Arduino features are used)

### Documentation.
There's a library[extended documentation](https://alexgyver.ru/GyverRelay/)

## Contents
- [Installation](#install)
- [Initialization](#init)
- [Use of use](#usage)
- [Example](#example)
- [Versions](#versions)
- [Bugs and feedback](#feedback)

<a id="install"></a>
## Installation
- The library can be found under the name **GyverRelay** and installed through the library manager in:
    - Arduino IDE
    - Arduino IDE v2
    - PlatformIO
- [Download the library](https://github.com/GyverLibs/GyverRelay/archive/refs/heads/main.zip).zip archive for manual installation:
    - Unpack and put in *C:\Program Files (x86)\Arduino\libraries* (Windows x64)
    - Unpack and put in *C:\Program Files\Arduino\libraries* (Windows x32)
    - Unpack and put in *Documents/Arduino/libraries/ *
    - (Arduino IDE) Automatic installation from .zip: *Sketch/Connect library/Add .ZIP library...* and specify downloaded archive
- Read more detailed instructions for installing libraries[here](https://alexgyver.ru/arduino-first/#%D0%A3%D1%81%D1%82%D0%B0%D0%BD%D0%BE%D0%B2%D0%BA%D0%B0_%D0%B1%D0%B8%D0%B1%D0%BB%D0%B8%D0%BE%D1%82%D0%B5%D0%BA)
### Update
- I recommend always updating the library: new versions fix errors and bugs, as well as optimize and add new features.
- Through the library manager IDE: find the library as when installing and click "Update"
- Manually: **Delete the folder with the old version** and then put the new one in its place. “Replacement” can not be done: sometimes new versions delete files that will remain when replaced and can lead to errors!

<a id="init"></a>
## Initialization
```cpp
GyverRelay regulator;
GyverRelay regulator(mode); // mode: NORMAL / REVERSE
```

<a id="usage"></a>
## Use of use
```cpp
// calculation returns the state for the control device (relay, transistor) (1 on, 0 off)
boolean compute(float dt = 0);      // instant calculation. Accepts dt in seconds for mode with OS
boolean getResult();                // instant calculation. Built-in timer for OS mode
boolean getResultTimer();           // timer

void setDirection(boolean dir);     // Regulatory direction (NORMAL, REVERSE)

float input = 0;                    // signal from a sensor (for example, the temperature we adjust)
float setpoint = 0;                 // The specified value that the regulator should maintain (temperature)
bool output = 0;                    // regulator output (0 or 1)

float hysteresis = 0;               // windowwidth
float k = 0;                        // speed gain (in silence). 0)
int16_t dT = 1000;                  // Iteration time, MS (by silent second)
```

<a id="example"></a>
## Example
For more examples see **examples**!
```cpp
/*
   Пример работы релейного регулятора в автоматическом режиме по встроенному таймеру
   Давайте представим, что на 3 пине у нас спираль нагрева, подключенная через реле
   И есть какой то абстрактный датчик температуры, на который влияет спираль
*/
#include "GyverRelay.h"

// installation, hysteresis, direction of regulation
GyverRelay regulator(REVERSE);
// or GyverRelay regulator(); no direction specified (will be REVERSE)

void setup() {
  pinMode(3, OUTPUT);         // pin-relay
  regulator.setpoint = 40;    // installation (set at 40 degrees)
  regulator.hysteresis = 5;   // hysteresis
  regulator.k = 0.5;          // Feedback factor (selected by fact)
  //regulator.dT = 500; // Set iteration time for getResultTimer
}

// delay
void loop() {
  int temp;                 // For example, read the temperature sensor
  regulator.input = temp;   // Notify the regulator of the current temperature

  // getResult returns the value to the control device
  digitalWrite(3, regulator.getResult());  // Send on the relay (OS works on its own timer)
  delay(100);
}

/*
  // timer
  void loop() {
  int temp;                 // For example, read the temperature sensor
  regulator.input = temp;   // Notify the regulator of the current temperature

  // getResult returns the value to the control device
  digitalWrite(3, regulator.getResultTimer());  // relay
  
  // You can also get a value from the regulator.
  // regulator
  }
*/

/*
// timer
void loop() {
  static uint32_t myTimer = 0;
  if (millis() - myTimer > 2000) {    // your millimeter timer, 2 seconds.
    myTimer = millis();
    int temp;                 // For example, read the temperature sensor
    regulator.input = temp;   // Notify the regulator of the current temperature

    // getResult returns the value to the control device
    digitalWrite(3, regulator.compute(2));  // Let's relay it. Manual time transfer, we have 2 seconds.
  }
}
*/
```

<a id="versions"></a>
## Versions
- v2.1 - fixed getResultTimer
- v2.2 - improved and simplified algorithm

<a id="feedback"></a>
## Bugs and feedback
If you find bugs, create **Issue**, or better write to the mail immediately.[alex@alexgyver.ru](mailto:alex@alexgyver.ru)  
The library is open for revision and your **Pull Requests*!

When reporting bugs or incorrect work of the library, it is necessary to specify:
- Library version
- What is used by the IC
- SDK version (for ESP)
- Arduino IDE version
- Are embedded examples that use features and designs that cause bugs in your code working correctly?
- What code was downloaded, what work was expected from it and how it works in reality
- Ideally, attach the minimum code in which the bug is observed. Not a canvas of a thousand lines, but a minimum code.
