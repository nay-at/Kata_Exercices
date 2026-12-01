#ifndef LIGHTB_INCLUDED
#define LIGHTB_INCLUDED

#include "../Light/Light.hpp"
#include <sys/types.h>

class Logger;

class LightBrightness : public Light {
public:
  LightBrightness();
  ~LightBrightness() override = default;
  LightBrightness(Logger &);

  void toggle() override;
  void turnOn() override;
  void turnOff() override;
  int getOn() const override;

private:
  int brightness;
};

#endif