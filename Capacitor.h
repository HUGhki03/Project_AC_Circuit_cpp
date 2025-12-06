// Capacitor.h
// Capacitor component class
// Student ID: 11027329
// Date: 21/04/2025

#ifndef CAPACITOR_H
#define CAPACITOR_H

#include "Component.h"
#include <complex>
#include <cmath>
#include <string>

namespace CircuitSimulator
{

class Capacitor : public Component
{
public:
  // Constructor
  Capacitor(double capacitance);
  
  // Implementation of pure virtual functions
  void set_frequency(double f) override;
  double get_frequency() const override;
  std::complex<double> get_impedance() const override;
  double get_magnitude() const override;
  double get_phase() const override;
  std::string get_type_name() const override;
  char get_ascii_symbol() const override { return 'C'; }
  
  // Capacitor-specific functions
  void set_capacitance(double c);
  double get_capacitance() const;
  
private:
  double capacitance;
  double frequency;
};

} // namespace CircuitSimulator

#endif
