// CircuitLibrary.h
// Unified library for circuits and components
// Student ID: 11027329
// Date: 21/04/2025

#ifndef CIRCUIT_LIBRARY_H
#define CIRCUIT_LIBRARY_H

#include "Circuit.h"
#include "Resistor.h"
#include "Capacitor.h"
#include "Inductor.h"
#include <vector>
#include <memory>
#include <string>
#include <functional>
#include <unordered_map>
#include <set>

namespace CircuitSimulator
{

// Exception for library operations
class LibraryException : public CircuitException
{
public:
  LibraryException(const std::string& message) : CircuitException(message) {}
};

// Simplified enum to distinguish item types in the library
enum LibraryItemType
{
  CIRCUIT,      // User-created circuit
  COMPONENT     // User-created component (basic element or circuit)
};

// Structure to store library items with their types
struct LibraryItem
{
  std::shared_ptr<Component> component;
  LibraryItemType type;
  std::string name;
  
  LibraryItem(std::shared_ptr<Component> comp, LibraryItemType t, const std::string& n)
    : component(std::move(comp)), type(t), name(n) {}
};

// Structure to hold display information for library items
struct DisplayItem
{
  size_t index;          // Actual index in library_items
  LibraryItemType type;  // Type of the item
  std::string name;      // Name of the item
  
  DisplayItem(size_t i, LibraryItemType t, const std::string& n)
    : index(i), type(t), name(n) {}
};

class CircuitLibrary
{
public:
  // Constructor - initialize with basic components
  CircuitLibrary();
  
  // Rule of five
  ~CircuitLibrary() = default;
  CircuitLibrary(const CircuitLibrary& other) = delete; // Prevent copying the entire library
  CircuitLibrary& operator=(const CircuitLibrary& other) = delete;
  CircuitLibrary(CircuitLibrary&& other) noexcept = default;
  CircuitLibrary& operator=(CircuitLibrary&& other) noexcept = default;
  
  // Add circuit or component
  void add_circuit(std::shared_ptr<Circuit> circuit, bool as_component = false);
  
  // Register a subcircuit - retained for internal organization
  void register_subcircuit(std::shared_ptr<Circuit> subcircuit);
  
  // Remove item from library
  bool remove_item(size_t index);
  
  // Reset library and all counters
  void reset();
  
  // Get items of specific type for display
  std::vector<DisplayItem> get_display_items(LibraryItemType type) const;

  // Get item by index
  std::shared_ptr<Component> get_item(size_t index);
  std::shared_ptr<const Component> get_item(size_t index) const;
  
  // Get item type by index
  LibraryItemType get_item_type(size_t index) const;
  
  // Get item name by index
  std::string get_item_name(size_t index) const;
  
  // Create basic components
  std::shared_ptr<Component> create_resistor(double value);
  std::shared_ptr<Component> create_capacitor(double value);
  std::shared_ptr<Component> create_inductor(double value);
  
  // Library size
  size_t size() const { return library_items.size(); }
  bool empty() const { return library_items.empty(); }
  
  // Sort methods using templates
  template<typename Comparator>
  void sort_items(Comparator comp)
  {
    std::sort(library_items.begin(), library_items.end(), 
              [&comp](const LibraryItem& a, const LibraryItem& b) {
                  return comp(a.component.get(), b.component.get());
              });
    
    // Update name index after sorting
    for (size_t i = 0; i < library_items.size(); ++i)
    {
      name_index[library_items[i].name] = i;
    }
  }
  
  // Predefined sorting methods
  void sort_by_name();
  void sort_by_impedance();
  void sort_by_phase();
  

  // Iterate through items
  void for_each(const std::function<void(std::shared_ptr<Component>, LibraryItemType)>& func);
  
  // Find item by name - using unordered_map for O(1) lookup
  std::shared_ptr<Component> find_by_name(const std::string& name);
  
  // Find subcircuit with given ID in the hierarchy
  std::shared_ptr<Circuit> find_subcircuit(int circuit_index, int subcircuit_id);
  
  // Get used frequencies - using std::set to avoid duplicates
  std::set<double> get_used_frequencies() const;
  
  // Helper method to convert display index to actual index
  size_t display_index_to_actual(int display_index, LibraryItemType type) const;
  
private:
  std::vector<LibraryItem> library_items;
  std::unordered_map<std::string, size_t> name_index; // For O(1) name lookup
  static int component_counter; // Counter for auto-naming components
  static int circuit_counter;   // Counter for auto-naming circuits
  static int subcircuit_counter; // Counter for auto-naming subcircuits
  
  // Helper: recursive subcircuit finder method
  std::shared_ptr<Circuit> find_subcircuit_recursive(std::shared_ptr<Circuit> circuit, 
                                                    int target_id, int& current_id);
};

} // namespace CircuitSimulator

#endif