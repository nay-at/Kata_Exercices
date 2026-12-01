#include "Light.hpp"
#include "../_Logger/disk_logger.hpp"

Light::Light() : logger(DiskLogger::getInstance()), on(false) {}

Light::Light(Logger &logger_) : logger(logger_), on(false) {}

void Light::toggle() { this->on = !(this->on); }
void Light::turnOn() { this->on = true; }
void Light::turnOff() { this->on = false; }

void Light::action(int i) {
  if (i == 0)
    toggle();
  else if (i == -1)
    turnOff();
  else if (i == 1)
    turnOn();
}
int Light::getOn() { return this->on; }

void Light::state() {
  if (on) {

    logger.log("Lumière allumée");
  } else {

    logger.log("Lumière éteinte");
  }
}
