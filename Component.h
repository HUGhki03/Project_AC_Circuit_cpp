// Component.h
// Abstract base class for circuit components
// Student ID: 11027329
// Date: 21/04/2025

#ifndef COMPONENT_H
#define COMPONENT_H

#include <complex>
#include <string>
#include <memory>
#include <stdexcept>

namespace CircuitSimulator 
{

// Base exception class for circuit simulator
class CircuitException : public std::runtime_error
{
public:
  CircuitException(const std::string& message) : std::runtime_error(message) {}
};

// Specific exception for frequency-related errors
class FrequencyException : public CircuitException
{
public:
  FrequencyException(const std::string& message) : CircuitException(message) {}
};

// Specific exception for component-related errors
class ComponentException : public CircuitException
{
public:
  ComponentException(const std::string& message) : CircuitException(message) {}
};

class Component
{
public:
  // Pure virtual functions
  virtual void set_frequency(double f) = 0;
  virtual double get_frequency() const = 0;
  virtual std::complex<double> get_impedance() const = 0;
  virtual double get_magnitude() const = 0;
  virtual double get_phase() const = 0;
  
  // Type identification
  virtual bool is_circuit() const { return false; }
  virtual std::string get_type_name() const = 0;
  
  // ASCII representation for visualization
  virtual char get_ascii_symbol() const = 0;
  
  // Virtual destructor
  virtual ~Component() = default;
};

} // namespace CircuitSimulator

#endif