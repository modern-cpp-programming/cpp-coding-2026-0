// File: temperature-control.cpp
// A greenhouse temperature controller.
// Read the raw sensor reading, apply the calibration offset, and
// choose a control action by the calibrated temperature band.
// switch with an initializer (C++17) keeps temperature local to it.

#include <format>
#include <iostream>

int main() {
  int raw_temperature{};
  int calibration{};
  std::cin >> raw_temperature >> calibration;

  // Assume 0 <= temperature <= 99.
  switch (int temperature{raw_temperature + calibration};
          temperature / 10) {
    case 0:
    case 1:
      std::cout << std::format(
          "Temperature: {} C -- turn on the heater.\n", temperature);
      break;
    case 2:
    case 3:
      std::cout << std::format(
          "Temperature: {} C -- temperature is normal.\n", temperature);
      break;
    case 4:
    case 5:
      std::cout << std::format(
          "Temperature: {} C -- turn on ventilation.\n", temperature);
      break;
    default:
      std::cout << std::format(
          "Temperature: {} C -- warning: too hot!\n", temperature);
      break;
  }

  // temperature is out of scope here.

  return 0;
}
