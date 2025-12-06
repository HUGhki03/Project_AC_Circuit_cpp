// Circuit.h
// Circuit class with recursive structure support
// Student ID: 11027329
// Date: 21/04/2025

#ifndef CIRCUIT_H
#define CIRCUIT_H

#include "Component.h"
#include <complex>
#include <vector>
#include <memory>
#include <string>
#include <functional>
#include <algorithm>

namespace CircuitSimulator
{

class Circuit : public Component
{
public:
  // Circuit type enum
  enum CircuitType { SERIES, PARALLEL };
  
  // Constructor with type and auto-generated name
  Circuit(CircuitType type);
  
  // Rule of five
  ~Circuit() override = default;
  Circuit(const Circuit& other);
  Circuit& operator=(const Circuit& other);
  Circuit(Circuit&& other) noexcept;
  Circuit& operator=(Circuit&& other) noexcept;
  
  // Implement Component interface
  void set_frequency(double f) override;
  double get_frequency() const override;
  std::complex<double> get_impedance() const override;
  double get_magnitude() const override;
  double get_phase() const override;
  bool is_circuit() const override { return true; }
  std::string get_type_name() const override;
  char get_ascii_symbol() const override { return (circuit_type == SERIES) ? '-' : '='; }
  
  // Get circuit name
  std::string get_name() const { return circuit_name; }
  void set_name(const std::string& name) { circuit_name = name; }
  
  // Circuit type
  CircuitType get_circuit_type() const { return circuit_type; }
  
  // Add component to circuit
  void add_component(std::shared_ptr<Component> component);
  
  // Create subcircuit and add to current circuit
  std::shared_ptr<Circuit> create_subcircuit(CircuitType type);
  
  // Get component list (for display)
  const std::vector<std::shared_ptr<Component>>& get_components() const { return components; }
  
  // Built in sort components by different criteria
  void sort_components_by_magnitude();
  void sort_components_by_phase();
  
  // Built in visualization methods for the circuit
  std::string get_terminal_ascii() const;      // ASCII circuit diagram
  std::string get_component_tree(int level = 0) const;      // Simple hierarchical view
  std::string get_deep_component_tree(int level = 0) const; // Detailed recursive hierarchical view
  
private:
  static int circuit_counter; // Static counter for auto-naming
  
  CircuitType circuit_type;
  std::string circuit_name;
  double frequency;
  std::vector<std::shared_ptr<Component>> components;
  
  mutable std::complex<double> cached_impedance;
  mutable bool impedance_dirty;
  
  // Helper function to calculate total impedance
  void calculate_impedance() const;
};

// Clone a circuit (deep copy)
std::shared_ptr<Circuit> clone_circuit(const std::shared_ptr<Circuit>& source);

} // namespace CircuitSimulator

#endif