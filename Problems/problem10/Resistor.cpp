#include <stdexcept>

#include "Resistor.hpp"

void Resistor::set_value(double r)
{
  if(r < 0)
  {
    throw std::invalid_argument("Resistance must be non-negative");
  }
  Component::set_value(r);  
}

double Resistor::get_current() const
{
  //I = V/R
  if(get_value() == 0)
  {
    throw std::logic_error("Cannot calculate current for a resistor component with resitance = 0 (illegal division by 0)");
  }
  return get_voltage() / get_value();
}