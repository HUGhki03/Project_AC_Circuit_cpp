// CircuitLibrary.cpp
// Implementation of unified circuit library
// Student ID:11027329
// Date: 21/04/2025

#include "CircuitLibrary.h"
#include "Utils.h"
#include <algorithm>
#include <iostream>
#include <sstream>

namespace CircuitSimulator
{

// Initialize static counters
int CircuitLibrary::component_counter = 0;
int CircuitLibrary::circuit_counter = 0;
int CircuitLibrary::subcircuit_counter = 0;

// Constructor - MODIFIED: removed preset components
CircuitLibrary::CircuitLibrary()
{
  // Empty constructor - no preset components
}

// Modified: simplified library types
void CircuitLibrary::add_circuit(std::shared_ptr<Circuit> circuit, bool as_component)
{
  if (!circuit)
  {
    throw LibraryException("Cannot add null circuit to library");
  }
  
  LibraryItemType type = as_component ? COMPONENT : CIRCUIT;
  std::string name;
  
  if (as_component)
  {
    component_counter++;
    name = "component_" + std::to_string(component_counter);
  }
  else
  {
    circuit_counter++;
    name = "circuit_" + std::to_string(circuit_counter);
  }
  
  circuit->set_name(name);
  
  try
  {
    // Add to vector and index
    size_t index = library_items.size();
    library_items.emplace_back(circuit, type, name);
    name_index[name] = index;
  }
  catch (const std::exception& e)
  {
    throw LibraryException(std::string("Failed to add circuit to library: ") + e.what());
  }
}

// Added: Register a subcircuit
void CircuitLibrary::register_subcircuit(std::shared_ptr<Circuit> subcircuit)
{
  if (!subcircuit)
  {
    throw LibraryException("Cannot register null subcircuit");
  }
  
  subcircuit_counter++;
  std::string name = "subcircuit_" + std::to_string(subcircuit_counter);
  subcircuit->set_name(name);
}

// Added: Remove an item from the library
bool CircuitLibrary::remove_item(size_t index)
{
  if (index >= library_items.size())
  {
    return false;
  }
  
  try
  {
    // Remove from name index
    name_index.erase(library_items[index].name);
    
    // Remove from library items
    library_items.erase(library_items.begin() + index);
    
    // Update indices in name_index
    for (size_t i = 0; i < library_items.size(); ++i)
    {
      name_index[library_items[i].name] = i;
    }
    
    return true;
  }
  catch (const std::exception& e)
  {
    throw LibraryException(std::string("Failed to remove item from library: ") + e.what());
  }
}

// Added: Reset library and all counters
void CircuitLibrary::reset()
{
  try
  {
    // Clear all items
    library_items.clear();
    name_index.clear();
    
    // Reset counters
    component_counter = 0;
    circuit_counter = 0;
    subcircuit_counter = 0;
  }
  catch (const std::exception& e)
  {
    throw LibraryException(std::string("Failed to reset library: ") + e.what());
  }
}

std::shared_ptr<Component> CircuitLibrary::get_item(size_t index)
{
  if (index < library_items.size())
  {
    return library_items[index].component;
  }
  return nullptr;
}

std::shared_ptr<const Component> CircuitLibrary::get_item(size_t index) const
{
  if (index < library_items.size())
  {
    return library_items[index].component;
  }
  return nullptr;
}

LibraryItemType CircuitLibrary::get_item_type(size_t index) const
{
  if (index < library_items.size())
  {
    return library_items[index].type;
  }
  return CIRCUIT; // Default
}

std::string CircuitLibrary::get_item_name(size_t index) const
{
  if (index < library_items.size())
  {
    return library_items[index].name;
  }
  return ""; // Empty string if invalid
}

std::shared_ptr<Component> CircuitLibrary::create_resistor(double value)
{
  try
  {
    return std::make_shared<Resistor>(value);
  }
  catch (const ComponentException& e)
  {
    throw LibraryException(std::string("Failed to create resistor: ") + e.what());
  }
}

std::shared_ptr<Component> CircuitLibrary::create_capacitor(double value)
{
  try
  {
    return std::make_shared<Capacitor>(value);
  }
  catch (const ComponentException& e)
  {
    throw LibraryException(std::string("Failed to create capacitor: ") + e.what());
  }
}

std::shared_ptr<Component> CircuitLibrary::create_inductor(double value)
{
  try
  {
    return std::make_shared<Inductor>(value);
  }
  catch (const ComponentException& e)
  {
    throw LibraryException(std::string("Failed to create inductor: ") + e.what());
  }
}

void CircuitLibrary::sort_by_name()
{
  sort_items([](const Component* a, const Component* b) {
    if (a->is_circuit() && b->is_circuit())
    {
      return static_cast<const Circuit*>(a)->get_name() < 
             static_cast<const Circuit*>(b)->get_name();
    }
    return a->get_type_name() < b->get_type_name();
  });
}

void CircuitLibrary::sort_by_impedance()
{
  sort_items([](const Component* a, const Component* b) {
    return std::abs(a->get_impedance()) < std::abs(b->get_impedance());
  });
}

void CircuitLibrary::sort_by_phase()
{
  sort_items([](const Component* a, const Component* b) {
    return a->get_phase() < b->get_phase();
  });
}

void CircuitLibrary::for_each(const std::function<void(std::shared_ptr<Component>, LibraryItemType)>& func)
{
  for (auto& item : library_items)
  {
    func(item.component, item.type);
  }
}

std::shared_ptr<Component> CircuitLibrary::find_by_name(const std::string& name)
{
  auto it = name_index.find(name);
  if (it != name_index.end() && it->second < library_items.size())
  {
    return library_items[it->second].component;
  }
  return nullptr;
}

std::shared_ptr<Circuit> CircuitLibrary::find_subcircuit(int circuit_index, int subcircuit_id)
{
  if (circuit_index < 0 || circuit_index >= static_cast<int>(library_items.size()))
  {
    return nullptr;
  }
    
  if (!library_items[circuit_index].component->is_circuit())
  {
    return nullptr;
  }
  
  // Use recursive finder method
  auto circuit = std::dynamic_pointer_cast<Circuit>(library_items[circuit_index].component);
  if (!circuit)
  {
    return nullptr;
  }
  
  int current_id = 0;
  return find_subcircuit_recursive(circuit, subcircuit_id, current_id);
}

std::shared_ptr<Circuit> CircuitLibrary::find_subcircuit_recursive(std::shared_ptr<Circuit> circuit, 
                                                                  int target_id, int& current_id)
{
  if (current_id == target_id)
  {
    return circuit;
  }
    
  current_id++;
  
  for (const auto& component : circuit->get_components())
  {
    if (component->is_circuit())
    {
      auto subcircuit = std::dynamic_pointer_cast<Circuit>(component);
      if (subcircuit)
      {
        auto result = find_subcircuit_recursive(subcircuit, target_id, current_id);
        if (result)
        {
          return result;
        }
      }
    }
  }
  
  return nullptr;
}

std::set<double> CircuitLibrary::get_used_frequencies() const
{
  std::set<double> frequencies;
  for (const auto& item : library_items)
  {
    if (item.component->is_circuit())
    {
      auto circuit = std::dynamic_pointer_cast<const Circuit>(item.component);
      if (circuit)
      {
        frequencies.insert(circuit->get_frequency());
      }
    }
  }
  return frequencies;
}

// Added: Get display items by type
std::vector<DisplayItem> CircuitLibrary::get_display_items(LibraryItemType type) const
{
  std::vector<DisplayItem> result;
  for (size_t i = 0; i < library_items.size(); i++)
  {
    if (library_items[i].type == type)
    {
      result.emplace_back(i, type, library_items[i].name);
    }
  }
  return result;
}

// Added: Convert display index to actual index
size_t CircuitLibrary::display_index_to_actual(int display_index, LibraryItemType type) const
{
  if (display_index < 1)
  {
    return SIZE_MAX; // Invalid
  }
  
  std::vector<DisplayItem> items = get_display_items(type);
  if (display_index > static_cast<int>(items.size()))
  {
    return SIZE_MAX; // Invalid
  }
  
  return items[display_index - 1].index;
}

} // namespace CircuitSimulator