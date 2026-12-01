#ifndef LIGHT_INCLUDED
#define LIGHT_INCLUDED

class Logger;

class Light {
public:
  Light();
  virtual ~Light() {};

  virtual void toggle();
  virtual void turnOn();
  virtual void turnOff();
  virtual int getOn();
  void action(int);
  void state();

  Light(Logger &);

private:
  Logger &logger;
  bool on;
};

#endif