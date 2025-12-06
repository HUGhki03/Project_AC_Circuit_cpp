// Menu.h
// Menu class for user interaction - Updated with integrated functions
// Student ID: 11027329
// Date: 21/04/2025

#ifndef MENU_H
#define MENU_H

#include "CircuitLibrary.h"
#include <string>
#include <limits>

namespace CircuitSimulator
{

// Exception for menu operations
class MenuException : public CircuitException
{
public:
  MenuException(const std::string& message) : CircuitException(message) {}
};

class Menu
{
public:
  // Constructor
  Menu(CircuitLibrary& circuit_library);
  
  // Run the main menu loop
  void run();

private:
  CircuitLibrary& circuit_library;
  
  // Format library information for display
  std::string format_library_info() const;
  
  // Menu options
  void display_menu();
  void build_circuit();
  void build_component();
  void display_library();
  void view_circuit_details();
  void set_frequency();
  void modify_subcircuit();
  
  // Item management functionality
  void delete_item();
  void reset_library();
  
  // Helper functions
  void add_components_to_circuit(std::shared_ptr<Circuit> circuit);
  void import_from_library(std::shared_ptr<Circuit> circuit);
  
  // Former global helper functions, now integrated into Menu class
  void display_subcircuits(const std::shared_ptr<Circuit>& circuit, int indent, int& subcircuit_id);
  std::shared_ptr<Circuit> find_subcircuit_by_id(std::shared_ptr<Circuit> circuit, int target_id, int& current_id);
  
  // Input validation helper methods
  bool validate_integer_input(int& value, int min_value = INT_MIN, int max_value = INT_MAX, 
                            const std::string& error_msg = "Invalid input.");
  bool validate_double_input(double& value, double min_value = 0.0, 
                            double max_value = std::numeric_limits<double>::max(), 
                            const std::string& error_msg = "Invalid input.");
  bool prompt_for_confirmation(const std::string& prompt = "Are you sure? (y/n): ");
  void clear_input_buffer();
  
  // Circuit visualization options
  void display_circuit_visualization(const std::shared_ptr<Circuit>& circuit);
  void display_circuit_tree(const std::shared_ptr<Circuit>& circuit, bool deep = false);
};

} // namespace CircuitSimulator

#endif