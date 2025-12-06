// Inductor.cpp
// Implementation of Inductor class
// Student ID: 11027329
// Date: 21/04/2025

#include "Inductor.h"
#include "Utils.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace CircuitSimulator
{

Inductor::Inductor(double inductance)
  : inductance(inductance), frequency(0.0)
{
  if (inductance <= 0.0)
  {
    throw ComponentException("Inductance must be positive");
  }
}

void Inductor::set_frequency(double f)
{
  if (f < 0.0)
  {
    throw FrequencyException("Frequency cannot be negative");
  }
  frequency = f;
}

double Inductor::get_frequency() const
{
  return frequency;
}

std::complex<double> Inductor::get_impedance() const
{
  if (frequency <= 0.0)
  {
    return std::complex<double>(0.0, 0.0);
  }
    
  double reactance = 2.0 * M_PI * frequency * inductance;
  return std::complex<double>(0.0, reactance);
}

double Inductor::get_magnitude() const
{
  if (frequency <= 0.0)
  {
    return 0.0;
  }
    
  return 2.0 * M_PI * frequency * inductance;
}

double Inductor::get_phase() const
{
  return M_PI / 2.0; // Inductors have +90 degree phase shift
}

std::string Inductor::get_type_name() const
{
  std::ostringstream oss;
  oss << "Inductor (";
  
  // Format inductance with appropriate units using English notation
  if (inductance >= 1.0)
  {
    oss << std::fixed << std::setprecision(2) << inductance << " H";
  }
  else if (inductance >= 1e-3)
  {
    oss << std::fixed << std::setprecision(2) << (inductance * 1e3) << " mH";
  }
  else if (inductance >= 1e-6)
  {
    oss << std::fixed << std::setprecision(2) << (inductance * 1e6) << " uH";
  }
  else
  {
    oss << std::fixed << std::setprecision(2) << (inductance * 1e9) << " nH";
  }
  
  oss << ")";
  return oss.str();
}

void Inductor::set_inductance(double l)
{
  if (l <= 0.0)
  {
    throw ComponentException("Inductance must be positive");
  }
  inductance = l;
}

double Inductor::get_inductance() const
{
  return inductance;
}

} // namespace CircuitSimulator