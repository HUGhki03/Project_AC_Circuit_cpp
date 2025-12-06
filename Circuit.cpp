// Circuit.cpp
// Implementation of Circuit class with recursive structure
// Student ID: 11027329
// Date: 21/04/2025

#include "Circuit.h"
#include "Resistor.h"
#include "Capacitor.h"
#include "Inductor.h"
#include "Utils.h"
#include <cmath>
#include <iostream>
#include <sstream>

namespace CircuitSimulator
{

// Initialize static counter
int Circuit::circuit_counter = 0;

Circuit::Circuit(CircuitType type)
  : circuit_type(type), frequency(0.0), 
    cached_impedance(0.0, 0.0), impedance_dirty(true)
{
  // Auto-generate circuit name
  circuit_counter++;
  circuit_name = "circuit" + std::to_string(circuit_counter);
}

Circuit::Circuit(const Circuit& other)
  : circuit_type(other.circuit_type), 
    circuit_name(other.circuit_name),
    frequency(other.frequency),
    cached_impedance(other.cached_impedance),
    impedance_dirty(true)
{
  // Deep copy of components
  for (const auto& component : other.components)
  {
    if (component->is_circuit())
    {
      // Recursively copy subcircuit
      auto subcircuit = std::dynamic_pointer_cast<Circuit>(component);
      if (subcircuit)
      {
        components.push_back(std::make_shared<Circuit>(*subcircuit));
      }
    }
    else if (auto resistor = std::dynamic_pointer_cast<Resistor>(component))
    {
      components.push_back(std::make_shared<Resistor>(*resistor));
    }
    else if (auto capacitor = std::dynamic_pointer_cast<Capacitor>(component))
    {
      components.push_back(std::make_shared<Capacitor>(*capacitor));
    }
    else if (auto inductor = std::dynamic_pointer_cast<Inductor>(component))
    {
      components.push_back(std::make_shared<Inductor>(*inductor));
    }
  }
}

Circuit& Circuit::operator=(const Circuit& other)
{
  if (this != &other)
  {
    circuit_type = other.circuit_type;
    circuit_name = other.circuit_name;
    frequency = other.frequency;
    cached_impedance = other.cached_impedance;
    impedance_dirty = true;
    
    // Clear existing components
    components.clear();
    
    // Deep copy components
    for (const auto& component : other.components)
    {
      if (component->is_circuit())
      {
        auto subcircuit = std::dynamic_pointer_cast<Circuit>(component);
        if (subcircuit)
        {
          components.push_back(std::make_shared<Circuit>(*subcircuit));
        }
      }
      else if (auto resistor = std::dynamic_pointer_cast<Resistor>(component))
      {
        components.push_back(std::make_shared<Resistor>(*resistor));
      }
      else if (auto capacitor = std::dynamic_pointer_cast<Capacitor>(component))
      {
        components.push_back(std::make_shared<Capacitor>(*capacitor));
      }
      else if (auto inductor = std::dynamic_pointer_cast<Inductor>(component))
      {
        components.push_back(std::make_shared<Inductor>(*inductor));
      }
    }
  }
  return *this;
}

Circuit::Circuit(Circuit&& other) noexcept
  : circuit_type(other.circuit_type),
    circuit_name(std::move(other.circuit_name)),
    frequency(other.frequency),
    components(std::move(other.components)),
    cached_impedance(other.cached_impedance),
    impedance_dirty(other.impedance_dirty)
{
  // Reset other to a valid state
  other.circuit_type = SERIES;
  other.frequency = 0.0;
  other.cached_impedance = std::complex<double>(0.0, 0.0);
  other.impedance_dirty = true;
}

Circuit& Circuit::operator=(Circuit&& other) noexcept
{
  if (this != &other)
  {
    circuit_type = other.circuit_type;
    circuit_name = std::move(other.circuit_name);
    frequency = other.frequency;
    components = std::move(other.components);
    cached_impedance = other.cached_impedance;
    impedance_dirty = other.impedance_dirty;
    
    // Reset other to a valid state
    other.circuit_type = SERIES;
    other.frequency = 0.0;
    other.cached_impedance = std::complex<double>(0.0, 0.0);
    other.impedance_dirty = true;
  }
  return *this;
}

void Circuit::set_frequency(double f)
{
  if (f < 0.0)
  {
    throw FrequencyException("Frequency cannot be negative");
  }
  
  frequency = f;
  
  // Update frequency for all components
  for (auto& component : components)
  {
    try
    {
      component->set_frequency(f);
    }
    catch (const FrequencyException& e)
    {
      throw FrequencyException(std::string("Failed to set frequency: ") + e.what());
    }
  }
  
  impedance_dirty = true;
}

double Circuit::get_frequency() const
{
  return frequency;
}

std::complex<double> Circuit::get_impedance() const
{
  if (impedance_dirty)
  {
    calculate_impedance();
  }
  return cached_impedance;
}

double Circuit::get_magnitude() const
{
  if (impedance_dirty)
  {
    calculate_impedance();
  }
  return std::abs(cached_impedance);
}

double Circuit::get_phase() const
{
  if (impedance_dirty)
  {
    calculate_impedance();
  }
  return std::arg(cached_impedance);
}

std::string Circuit::get_type_name() const
{
  std::string type_str = (circuit_type == SERIES) ? "Series Circuit" : "Parallel Circuit";
  return type_str + " (" + circuit_name + ")";
}

void Circuit::add_component(std::shared_ptr<Component> component)
{
  if (component)
  {
    try
    {
      component->set_frequency(frequency);
      components.push_back(component);
      impedance_dirty = true;
    }
    catch (const std::exception& e)
    {
      throw ComponentException(std::string("Failed to add component: ") + e.what());
    }
  }
  else
  {
    throw ComponentException("Cannot add null component");
  }
}

std::shared_ptr<Circuit> Circuit::create_subcircuit(CircuitType type)
{
  // Create new subcircuit and set frequency
  auto subcircuit = std::make_shared<Circuit>(type);
  
  try
  {
    subcircuit->set_frequency(frequency);
    
    // Add to component list
    components.push_back(subcircuit);
    
    impedance_dirty = true;
    return subcircuit;
  }
  catch (const std::exception& e)
  {
    throw ComponentException(std::string("Failed to create subcircuit: ") + e.what());
  }
}

void Circuit::calculate_impedance() const
{
  if (components.empty())
  {
    cached_impedance = std::complex<double>(0.0, 0.0);
    impedance_dirty = false;
    return;
  }
  
  if (circuit_type == SERIES)
  {
    // Series circuit: Z_total = Z1 + Z2 + Z3 + ...
    std::complex<double> total_z(0.0, 0.0);
    
    for (const auto& component : components)
    {
      total_z += component->get_impedance();
    }
    
    cached_impedance = total_z;
  }
  else // PARALLEL
  {
    // Parallel circuit: 1/Z_total = 1/Z1 + 1/Z2 + 1/Z3 + ...
    std::complex<double> total_y(0.0, 0.0); // Admittance
    
    for (const auto& component : components)
    {
      std::complex<double> z = component->get_impedance();
      if (std::abs(z) > 1e-10) // Avoid division by zero
      {
        total_y += std::complex<double>(1.0, 0.0) / z;
      }
    }
    
    if (std::abs(total_y) > 1e-10) // Avoid division by zero
    {
      cached_impedance = std::complex<double>(1.0, 0.0) / total_y;
    }
    else
    {
      cached_impedance = std::complex<double>(0.0, 0.0);
    }
  }
  
  impedance_dirty = false;
}

// Sort components by magnitude using lambda function
void Circuit::sort_components_by_magnitude()
{
  std::sort(components.begin(), components.end(), 
            [](const std::shared_ptr<Component>& a, const std::shared_ptr<Component>& b) {
                return a->get_magnitude() < b->get_magnitude();
            });
}

// Sort components by phase using lambda function
void Circuit::sort_components_by_phase()
{
  std::sort(components.begin(), components.end(), 
            [](const std::shared_ptr<Component>& a, const std::shared_ptr<Component>& b) {
                return a->get_phase() < b->get_phase();
            });
}

// ASCII text representation of the circuit with standardized format
std::string Circuit::get_terminal_ascii() const
{
  std::ostringstream oss;
  // Circuit 
  oss << "==========[ " << get_name() << "; " 
      << (circuit_type == SERIES ? "Series" : "Parallel") << " ; "
      << "Z = " << std::abs(get_impedance()) << " ohm ; "
      << "phase " << std::fixed << std::setprecision(2) << rad_to_deg(std::arg(get_impedance())) << " deg"
      << "]==========\n\n";
  
  if (circuit_type == SERIES)
  {
    // Series circuit representation
    oss << "~---";
    
    for (size_t i = 0; i < components.size(); ++i)
    {
      std::string component_repr;
      
      // Get component representation
      if (components[i]->is_circuit())
      {
        auto sub = std::dynamic_pointer_cast<Circuit>(components[i]);
        if (sub)
        {
          component_repr = "[" + std::string(1, components[i]->get_ascii_symbol()) + ":" + 
                           sub->get_name() + "; Z=" + 
                           format_impedance_ascii(components[i]->get_impedance()) + "]";
        }
      }
      else
      {
        component_repr = "[" + std::string(1, components[i]->get_ascii_symbol()) + 
                         "; Z=" + format_impedance_ascii(components[i]->get_impedance()) + "]";
      }
      
      oss << component_repr;
      if (i < components.size() - 1)
      {
        oss << "---";
      }
    }
    
    oss << "---~";
  }
  else
  {
    // Parallel circuit with aligned vertical lines
    
    // First, determine the longest component representation for alignment
    size_t max_length = 0;
    std::vector<std::string> component_reprs;
    
    for (const auto& component : components)
    {
      std::string component_repr;
      
      // Get component representation
      if (component->is_circuit())
      {
        auto sub = std::dynamic_pointer_cast<Circuit>(component);
        if (sub)
        {
          component_repr = "[" + std::string(1, component->get_ascii_symbol()) + ":" + 
                           sub->get_name() + "; Z=" + 
                           format_impedance_ascii(component->get_impedance()) + "]";
        }
      }
      else
      {
        component_repr = "[" + std::string(1, component->get_ascii_symbol()) + 
                         "; Z=" + format_impedance_ascii(component->get_impedance()) + "]";
      }
      
      component_reprs.push_back(component_repr);
      if (component_repr.length() > max_length)
      {
        max_length = component_repr.length();
      }
    }
    
    // Add padding to ensure lines are long enough
    max_length += 10;
    
    // Generate diagram with aligned vertical lines
    for (size_t i = 0; i < components.size(); i++)
    {
      std::string component_repr = component_reprs[i];
      
      // First line: horizontal wire with component
      oss << "        |---" << component_repr;
      
      // Add dashes to align the end of wire
      size_t dash_count = max_length - component_repr.length();
      oss << std::string(dash_count, '-') << "|     \n";
      
      // Second line: vertical wires (with exact spacing)
      oss << "        |" << std::string(max_length + 3, ' ') << "|     \n";
    }
    
    // Bottom connection line - properly indented to align with above lines
    oss << "    ~---|" << std::string(max_length + 3, ' ') << "|---~\n";
  }
  
  return oss.str();
}

// Generate hierarchical tree representation
std::string Circuit::get_component_tree(int level) const
{
  std::ostringstream oss;
  std::string indent(level * 2, ' ');
  
  // Circuit name and type
  oss << indent << get_name() << " (" 
      << (circuit_type == SERIES ? "Series" : "Parallel") << ")\n";
      
  // List components
  for (size_t i = 0; i < components.size(); ++i)
  {
    if (components[i]->is_circuit())
    {
      auto subcircuit = std::dynamic_pointer_cast<Circuit>(components[i]);
      if (subcircuit)
      {
        oss << indent << "|-- " << subcircuit->get_name() << "\n";
      }
    }
    else
    {
      oss << indent << "|-- " << components[i]->get_type_name() << "\n";
    }
  }
  
  return oss.str();
}

// Deep tree representation with recursive subcircuits
std::string Circuit::get_deep_component_tree(int level) const
{
  std::ostringstream oss;
  std::string indent(level * 2, ' ');
  
  // Circuit name and type
  oss << indent << get_name() << " (" 
      << (circuit_type == SERIES ? "Series" : "Parallel") << ")\n";
      
  // List components with recursion for subcircuits
  for (size_t i = 0; i < components.size(); ++i)
  {
    if (components[i]->is_circuit())
    {
      auto subcircuit = std::dynamic_pointer_cast<Circuit>(components[i]);
      if (subcircuit)
      {
        oss << indent << "|-- " << subcircuit->get_deep_component_tree(level + 1);
      }
    }
    else
    {
      oss << indent << "|-- " << components[i]->get_type_name() << "\n";
    }
  }
  
  return oss.str();
}

// Deep clone circuit function
std::shared_ptr<Circuit> clone_circuit(const std::shared_ptr<Circuit>& source)
{
  if (!source)
  {
    return nullptr;
  }
  
  // Create new circuit with same type
  auto clone = std::make_shared<Circuit>(source->get_circuit_type());
  clone->set_frequency(source->get_frequency());
  
  // Clone all components
  for (const auto& component : source->get_components())
  {
    if (component->is_circuit())
    {
      // Recursively clone subcircuits
      auto subcircuit = std::dynamic_pointer_cast<Circuit>(component);
      if (subcircuit)
      {
        auto subcircuit_clone = clone_circuit(subcircuit);
        clone->add_component(subcircuit_clone);
      }
    }
    else if (auto r = std::dynamic_pointer_cast<Resistor>(component))
    {
      clone->add_component(std::make_shared<Resistor>(r->get_resistance()));
    }
    else if (auto c = std::dynamic_pointer_cast<Capacitor>(component))
    {
      clone->add_component(std::make_shared<Capacitor>(c->get_capacitance()));
    }
    else if (auto l = std::dynamic_pointer_cast<Inductor>(component))
    {
      clone->add_component(std::make_shared<Inductor>(l->get_inductance()));
    }
  }
  
  return clone;
}

} // namespace CircuitSimulator