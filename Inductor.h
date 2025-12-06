// Inductor.h
// Inductor component class
// Student ID: 11027329
// Date: 21/04/2025

#ifndef INDUCTOR_H
#define INDUCTOR_H

#include "Component.h"
#include <complex>
#include <cmath>
#include <string>

namespace CircuitSimulator
{

class Inductor : public Component
{
public:
  // Constructor
  Inductor(double inductance);
  
  // Implementation of pure virtual functions
  void set_frequency(double f) override;
  double get_frequency() const override;
  std::complex<double> get_impedance() const override;
  double get_magnitude() const override;
  double get_phase() const override;
  std::string get_type_name() const override;
  char get_ascii_symbol() const override { return 'L'; }
  
  // Inductor-specific functions
  void set_inductance(double l);
  double get_inductance() const;
  
private:
  double inductance;
  double frequency;
};

} // namespace CircuitSimulator

#endif