#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

class Logger;

enum class LightAction { Toggle, TurnOff, TurnOn };

class Light {
public:
  Light();
  virtual ~Light() = default;

  virtual void toggle();
  virtual void turnOn();
  virtual void turnOff();
  virtual int getOn() const;
  void action(LightAction action);
  void state() const;

  Light(Logger &);

private:
  Logger &logger;
  bool on;
};

#endif