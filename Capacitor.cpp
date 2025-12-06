// Capacitor.cpp
// Implementation of Capacitor class
// Student ID: 11027329
// Date: 21/04/2025

#include "Capacitor.h"
#include "Utils.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace CircuitSimulator
{

Capacitor::Capacitor(double capacitance)
  : capacitance(capacitance), frequency(0.0)
{
  if (capacitance <= 0.0)
  {
    throw ComponentException("Capacitance must be positive");
  }
}

void Capacitor::set_frequency(double f)
{
  if (f < 0.0)
  {
    throw FrequencyException("Frequency cannot be negative");
  }
  frequency = f;
}

double Capacitor::get_frequency() const
{
  return frequency;
}

std::complex<double> Capacitor::get_impedance() const
{
  if (frequency <= 0.0 || capacitance <= 0.0)
  {
    return std::complex<double>(0.0, 0.0);
  }
    
  double reactance = -1.0 / (2.0 * M_PI * frequency * capacitance);
  return std::complex<double>(0.0, reactance);
}

double Capacitor::get_magnitude() const
{
  if (frequency <= 0.0 || capacitance <= 0.0)
  {
    return 0.0;
  }
    
  return 1.0 / (2.0 * M_PI * frequency * capacitance);
}

double Capacitor::get_phase() const
{
  return -M_PI / 2.0; // Capacitors have -90 degree phase shift
}

std::string Capacitor::get_type_name() const
{
  std::ostringstream oss;
  oss << "Capacitor (";
  
  // Format capacitance with appropriate units using English notation
  if (capacitance >= 1.0)
  {
    oss << std::fixed << std::setprecision(2) << capacitance << " F";
  }
  else if (capacitance >= 1e-6)
  {
    oss << std::fixed << std::setprecision(2) << (capacitance * 1e6) << " uF";
  }
  else if (capacitance >= 1e-9)
  {
    oss << std::fixed << std::setprecision(2) << (capacitance * 1e9) << " nF";
  }
  else
  {
    oss << std::fixed << std::setprecision(2) << (capacitance * 1e12) << " pF";
  }
  
  oss << ")";
  return oss.str();
}

void Capacitor::set_capacitance(double c)
{
  if (c <= 0.0)
  {
    throw ComponentException("Capacitance must be positive");
  }
  capacitance = c;
}

double Capacitor::get_capacitance() const
{
  return capacitance;
}

} // namespace CircuitSimulator
