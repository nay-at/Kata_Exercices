#ifndef LIGHTB_INCLUDED
#define LIGHTB_INCLUDED

#include "../Light/Light.hpp"
#include <sys/types.h>

class Logger;

class LightBrightness : public Light {
public:
  LightBrightness();
  virtual ~LightBrightness() {};
  LightBrightness(Logger &);

  void toggle() override;
  void turnOn() override;
  void turnOff() override;
  int getOn() override;

private:
  int brigthness;
};

#endif