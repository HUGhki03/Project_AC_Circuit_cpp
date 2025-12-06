// Resistor.h
// Resistor component class
// Student ID:11027329
// Date: 21/04/2025

#ifndef RESISTOR_H
#define RESISTOR_H

#include "Component.h"
#include <complex>
#include <cmath>
#include <string>

namespace CircuitSimulator
{

class Resistor : public Component
{
public:
  // Constructor
  Resistor(double resistance);
  
  // Implementation of pure virtual functions
  void set_frequency(double f) override;
  double get_frequency() const override;
  std::complex<double> get_impedance() const override;
  double get_magnitude() const override;
  double get_phase() const override;
  std::string get_type_name() const override;
  char get_ascii_symbol() const override { return 'R'; }
  
  // Resistor-specific functions
  void set_resistance(double r);
  double get_resistance() const;
  
private:
  double resistance;
  double frequency;
};

} // namespace CircuitSimulator

#endif