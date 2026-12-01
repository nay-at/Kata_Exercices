
#include "LightBrightness.hpp"

LightBrightness::LightBrightness() : Light(), brightness(0) {}

LightBrightness::LightBrightness(Logger &logger_)
    : Light(logger_), brightness(0) {}

void LightBrightness::toggle() { this->brightness += 2; }
void LightBrightness::turnOn() { this->brightness += 1; }
void LightBrightness::turnOff() {
  if (brightness > 0)
    this->brightness -= 1;
}

int LightBrightness::getOn() const { return this->brightness; }
