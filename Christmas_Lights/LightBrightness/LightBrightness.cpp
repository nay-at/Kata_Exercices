
#include "LightBrightness.hpp"

// LightBrightness();
// virtual ~LightBrightness() {};
// LightBrightness(Logger &);
LightBrightness::LightBrightness() : Light(), brigthness(0) {}

LightBrightness::LightBrightness(Logger &logger_)
    : Light(logger_), brigthness(0) {}

void LightBrightness::toggle() { this->brigthness += 2; }
void LightBrightness::turnOn() { this->brigthness += 1; }
void LightBrightness::turnOff() {
  if (brigthness > 0)
    this->brigthness -= 1;
}

int LightBrightness::getOn() { return this->brigthness; }
