// Resistor.cpp
// Implementation of Resistor class
// Student ID: 11027329
// Date: 21/04/2025

#include "Resistor.h"
#include "Utils.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace CircuitSimulator
{

Resistor::Resistor(double resistance)
  : resistance(resistance), frequency(0.0)
{
  if (resistance < 0.0)
  {
    throw ComponentException("Resistance cannot be negative");
  }
}

void Resistor::set_frequency(double f)
{
  if (f < 0.0)
  {
    throw FrequencyException("Frequency cannot be negative");
  }
  frequency = f;
}

double Resistor::get_frequency() const
{
  return frequency;
}

std::complex<double> Resistor::get_impedance() const
{
  return std::complex<double>(resistance, 0.0);
}

double Resistor::get_magnitude() const
{
  return resistance;
}

double Resistor::get_phase() const
{
  return 0.0; // Resistors have no phase shift
}

std::string Resistor::get_type_name() const
{
  std::ostringstream oss;
  oss << "Resistor (" << std::fixed << std::setprecision(2) << resistance << " ohm)";
  return oss.str();
}

void Resistor::set_resistance(double r)
{
  if (r < 0.0)
  {
    throw ComponentException("Resistance cannot be negative");
  }
  resistance = r;
}

double Resistor::get_resistance() const
{
  return resistance;
}

} // namespace CircuitSimulator