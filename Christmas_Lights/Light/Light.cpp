#include "Light.hpp"
#include "../_Logger/disk_logger.hpp"

Light::Light() : logger(DiskLogger::getInstance()), on(false) {}

Light::Light(Logger &logger_) : logger(logger_), on(false) {}

void Light::toggle() { this->on = !(this->on); }
void Light::turnOn() { this->on = true; }
void Light::turnOff() { this->on = false; }

void Light::action(LightAction action) {
  switch (action) {
  case LightAction::Toggle:
    toggle();
    break;
  case LightAction::TurnOff:
    turnOff();
    break;
  case LightAction::TurnOn:
    turnOn();
    break;
  }
}

int Light::getOn() const { return this->on; }

void Light::state() const {
  if (on) {

    logger.log("Lumière allumée");
  } else {

    logger.log("Lumière éteinte");
  }
}
