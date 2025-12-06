// Menu.cpp
// Implementation of Menu class
// Student ID: 11027329
// Date: 21/04/2025

#include "Menu.h"
#include "Utils.h"
#include <iostream>
#include <limits>
#include <sstream>

namespace CircuitSimulator
{

Menu::Menu(CircuitLibrary& circuit_library)
  : circuit_library(circuit_library)
{
}

void Menu::run()
{
  try
  {
    int choice;
    bool quit = false;
    
    std::cout << "AC Circuit Impedance Calculator (Recursive Structure Version)\n";
    std::cout << "=========================================================\n\n";
    
    while (!quit)
    {
      try
      {
        display_menu();
        std::cout << "Enter your choice (0-6): ";
        
        if (!validate_integer_input(choice, 0, 6, "Invalid input. Please enter a number between 0 and 6."))
        {
          continue;
        }
        
        switch (choice)
        {
          case 1:
            build_circuit();
            break;
          case 2:
            build_component();
            break;
          case 3:
            display_library();
            break;
          case 4:
            view_circuit_details();
            break;
          case 5:
            set_frequency();
            break;
          case 6:
            modify_subcircuit();
            break;
          case 0:
            quit = true;
            break;
          default:
            std::cout << "Invalid choice. Please enter a number between 0 and 6.\n";
        }
        
        std::cout << "\n";
      }
      catch (const CircuitException& e)
      {
        std::cout << "Error: " << e.what() << "\n";
        std::cout << "Press Enter to continue...\n";
        std::cin.get();
      }
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Fatal error: " << e.what() << std::endl;
  }
  catch (...)
  {
    std::cerr << "Unknown fatal error occurred" << std::endl;
  }
}

void Menu::clear_input_buffer()
{
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Implementation of former global subcircuit display function
void Menu::display_subcircuits(const std::shared_ptr<Circuit>& circuit, int indent, int& subcircuit_id)
{
  std::string indent_str(indent * 2, ' ');
  std::cout << indent_str << "- " << circuit->get_type_name() << " [ID: " << subcircuit_id++ << "]\n";
  
  for (const auto& component : circuit->get_components())
  {
    if (component->is_circuit())
    {
      auto subcircuit = std::dynamic_pointer_cast<Circuit>(component);
      if (subcircuit)
      {
        display_subcircuits(subcircuit, indent + 1, subcircuit_id);
      }
    }
  }
}

// Implementation of former global subcircuit finder function
std::shared_ptr<Circuit> Menu::find_subcircuit_by_id(std::shared_ptr<Circuit> circuit, int target_id, int& current_id)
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
        auto result = find_subcircuit_by_id(subcircuit, target_id, current_id);
        if (result)
        {
          return result;
        }
      }
    }
  }
  
  return nullptr;
}

// Implementation of input validation helper methods
bool Menu::validate_integer_input(int& value, int min_value, int max_value, const std::string& error_msg)
{
  std::cin >> value;
  
  if (std::cin.fail() || value < min_value || value > max_value)
  {
    std::cin.clear();
    clear_input_buffer();
    std::cout << error_msg << std::endl;
    return false;
  }
  
  clear_input_buffer();
  return true;
}

bool Menu::validate_double_input(double& value, double min_value, double max_value, const std::string& error_msg)
{
  std::cin >> value;
  
  if (std::cin.fail() || value < min_value || value > max_value)
  {
    std::cin.clear();
    clear_input_buffer();
    std::cout << error_msg << std::endl;
    return false;
  }
  
  clear_input_buffer();
  return true;
}

bool Menu::prompt_for_confirmation(const std::string& prompt)
{
  std::cout << prompt;
  char confirm;
  std::cin >> confirm;
  clear_input_buffer();
  
  return (confirm == 'y' || confirm == 'Y');
}

// Format library information for display
std::string Menu::format_library_info() const
{
  std::ostringstream oss;
  
  if (circuit_library.empty())
  {
    oss << "Library is empty.\n";
    return oss.str();
  }
  
  oss << "Circuit and Component Library:\n";
  oss << "=============================\n";
  
  // Format circuits
  auto circuits = circuit_library.get_display_items(CIRCUIT);
  oss << "=== CIRCUITS ===\n";
  if (circuits.empty())
  {
    oss << "  No circuits defined yet.\n";
  }
  else
  {
    for (size_t i = 0; i < circuits.size(); i++)
    {
      size_t index = circuits[i].index;
      auto comp = circuit_library.get_item(index);
      if (comp && comp->is_circuit())
      {
        auto circuit = std::dynamic_pointer_cast<const Circuit>(comp);
        if (circuit)
        {
          oss << "[" << (i + 1) << "] " << circuit->get_name() 
              << " (" << (circuit->get_circuit_type() == Circuit::SERIES ? "Series" : "Parallel") << ")"
              << " - Frequency: " << circuit->get_frequency() << " Hz"
              << std::endl;
        }
      }
    }
  }
  
  // Format components
  auto components = circuit_library.get_display_items(COMPONENT);
  oss << "\n=== COMPONENTS ===\n";
  if (components.empty())
  {
    oss << "  No components defined yet.\n";
  }
  else
  {
    for (size_t i = 0; i < components.size(); i++)
    {
      size_t index = components[i].index;
      auto comp = circuit_library.get_item(index);
      
      if (comp->is_circuit())
      {
        // Circuit used as component
        auto circuit = std::dynamic_pointer_cast<Circuit>(comp);
        if (circuit)
        {
          oss << "[" << (i + 1) << "] " << circuit->get_name() 
              << " (" << (circuit->get_circuit_type() == Circuit::SERIES ? "Series" : "Parallel") << ")"
              << std::endl;
        }
      }
      else
      {
        // Basic component
        oss << "[" << (i + 1) << "] " << comp->get_type_name() << std::endl;
      }
    }
  }
  
  return oss.str();
}

void Menu::display_menu()
{
  std::cout << "Menu:\n";
  std::cout << "1. Build circuit\n";
  std::cout << "2. Build component\n";
  std::cout << "3. Open library\n"; 
  std::cout << "4. View circuit information\n";
  std::cout << "5. Set frequency\n";
  std::cout << "6. Modify\n";
  std::cout << "0. Exit\n";
}

void Menu::build_circuit()
{
  try
  {
    int type;
    
    std::cout << "Circuit type:\n";
    std::cout << "1. Series circuit\n";
    std::cout << "2. Parallel circuit\n";
    std::cout << "Enter -1 to return to main menu\n";
    std::cout << "Choose (1-2 or -1): ";
    
    if (!validate_integer_input(type, -1, 2, "Invalid input. Please enter 1, 2, or -1 to return."))
    {
      return;
    }
    
    if (type == -1)
    {
      return;
    }
    
    // Create new circuit with auto-generated name
    Circuit::CircuitType circuit_type = (type == 1) ? Circuit::SERIES : Circuit::PARALLEL;
    auto new_circuit = std::make_shared<Circuit>(circuit_type);
    
    // Set default frequency (1kHz)
    new_circuit->set_frequency(1000.0);
    
    // Get auto-generated name for display
    std::string circuit_name = new_circuit->get_name();
    std::cout << "Created new circuit: " << circuit_name << std::endl;
    
    // Add components
    add_components_to_circuit(new_circuit);
    
    // Add to library directly as a CIRCUIT (not a component)
    circuit_library.add_circuit(new_circuit, false);
    std::cout << "Circuit completed and added to library.\n";
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error building circuit: ") + e.what());
  }
}

void Menu::build_component()
{
  try
  {
    int type;
    
    std::cout << "Component type:\n";
    std::cout << "1. Resistor\n";
    std::cout << "2. Capacitor\n";
    std::cout << "3. Inductor\n";
    std::cout << "Enter -1 to return to main menu\n";
    std::cout << "Choose (1-3 or -1): ";
    
    if (!validate_integer_input(type, -1, 3, "Invalid component type. Please enter 1, 2, 3, or -1 to return."))
    {
      return;
    }
    
    if (type == -1)
    {
      return;
    }
    
    // Get component value
    double value;
    std::cout << "Enter value (in Ohm, Henry and Farad): ";
    
    if (!validate_double_input(value, 0.0, std::numeric_limits<double>::max(), 
                             "Invalid value. Please enter a positive number."))
    {
      return;
    }
    
    // Create appropriate component
    std::shared_ptr<Component> component;
    std::string component_name;
    
    switch (type)
    {
      case 1: // Resistor
        component = std::make_shared<Resistor>(value);
        component_name = "R_" + std::to_string(static_cast<int>(value)) + "Ohm";
        std::cout << "Created resistor: " << format_resistance(value) << "\n";
        break;
      case 2: // Capacitor
        component = std::make_shared<Capacitor>(value);
        component_name = "C_" + std::to_string(static_cast<int>(value * 1e12)) + "pF";
        std::cout << "Created capacitor: " << format_capacitance(value) << "\n";
        break;
      case 3: // Inductor
        component = std::make_shared<Inductor>(value);
        component_name = "L_" + std::to_string(static_cast<int>(value * 1e6)) + "uH";
        std::cout << "Created inductor: " << format_inductance(value) << "\n";
        break;
    }
    
    // Create a circuit wrapper for the component
    auto circuit_wrapper = std::make_shared<Circuit>(Circuit::SERIES);
    circuit_wrapper->set_name(component_name);
    circuit_wrapper->add_component(component);
    circuit_wrapper->set_frequency(1000.0); // Default frequency
    
    // Add to library as a COMPONENT
    circuit_library.add_circuit(circuit_wrapper, true);
    
    std::cout << "Component added to library.\n";
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error building component: ") + e.what());
  }
}

void Menu::add_components_to_circuit(std::shared_ptr<Circuit> circuit)
{
  if (!circuit)
  {
    throw MenuException("Cannot add components to null circuit");
  }
  
  // Add components/subcircuits
  bool continue_adding = true;
  
  while (continue_adding)
  {
    try
    {
      int choice;
      std::cout << "\nAdd to circuit " << circuit->get_name() << ":\n";
      std::cout << "1. New resistor\n";
      std::cout << "2. New capacitor\n";
      std::cout << "3. New inductor\n";
      std::cout << "4. New subcircuit\n";
      std::cout << "5. Import from library\n";
      std::cout << "6. Complete\n";
      std::cout << "-1. Return to previous menu\n";
      std::cout << "Choose (1-6 or -1): ";
      
      if (!validate_integer_input(choice, -1, 6, "Invalid input. Please enter a number between 1-6 or -1."))
      {
        continue;
      }
      
      if (choice == -1)
      {
        return;  // Return to previous menu
      }
      
      if (choice == 6)
      {
        continue_adding = false;
        continue;
      }
      
      if (choice == 5) // Import from library
      {
        import_from_library(circuit);
      }
      else if (choice == 4) // New subcircuit
      {
        // Create and add subcircuit
        int subtype;
        
        std::cout << "Subcircuit type (1=series, 2=parallel) or enter -1 to return: ";
        
        if (!validate_integer_input(subtype, -1, 2, "Invalid input. Please enter 1, 2, or -1 to return."))
        {
          continue;
        }
        
        if (subtype == -1)
        {
          continue;  // Return to add components menu
        }
        
        Circuit::CircuitType subcircuit_type = (subtype == 1) ? Circuit::SERIES : Circuit::PARALLEL;
        auto subcircuit = circuit->create_subcircuit(subcircuit_type);
        
        // Register the subcircuit with the library for proper naming
        circuit_library.register_subcircuit(subcircuit);
        
        std::cout << "Subcircuit " << subcircuit->get_name() << " added. Now add components to the subcircuit.\n";
        
        // Recursively add components to subcircuit
        add_components_to_circuit(subcircuit);
      }
      else
      {
        // Add basic component
        double value;
        std::cout << "Enter value (in Ohm, Henry and Farad) (Enter 0 to return): ";
        
        if (!validate_double_input(value, 0.0, std::numeric_limits<double>::max(), 
                                 "Invalid value. Please enter a positive number or 0 to return."))
        {
          continue;
        }
        
        if (value == 0)
        {
          continue;
        }
        
        // Create and add component
        std::shared_ptr<Component> component;
        
        switch (choice)
        {
          case 1:
            component = circuit_library.create_resistor(value);
            std::cout << "Resistor (" << format_resistance(value) << ") added to circuit.\n";
            break;
          case 2:
            component = circuit_library.create_capacitor(value);
            std::cout << "Capacitor (" << format_capacitance(value) << ") added to circuit.\n";
            break;
          case 3:
            component = circuit_library.create_inductor(value);
            std::cout << "Inductor (" << format_inductance(value) << ") added to circuit.\n";
            break;
        }
        
        circuit->add_component(component);
      }
    }
    catch (const CircuitException& e)
    {
      std::cout << "Error: " << e.what() << "\n";
      std::cout << "Would you like to continue adding components? (y/n): ";
      if (!prompt_for_confirmation())
      {
        return;
      }
    }
  }
}

void Menu::import_from_library(std::shared_ptr<Circuit> circuit)
{
  if (circuit_library.empty())
  {
    std::cout << "Library is empty. Create circuits or components first.\n";
    return;
  }
  
  try
  {
    // Display the library
    std::cout << format_library_info();
    
    // Select item type to import
    std::cout << "\nSelect item type to import:\n";
    std::cout << "1. Circuit\n";
    std::cout << "2. Component\n";
    std::cout << "-1. Return to previous menu\n";
    std::cout << "Choose: ";
    
    int type_choice;
    if (!validate_integer_input(type_choice, -1, 2, "Invalid choice."))
    {
      return;
    }
      
    if (type_choice == -1)
    {
      return;
    }
    
    LibraryItemType item_type = (type_choice == 1) ? CIRCUIT : COMPONENT;
    
    // Get the display items of the selected type
    auto items = circuit_library.get_display_items(item_type);
    if (items.empty())
    {
      std::cout << "No items of this type available.\n";
      return;
    }
    
    // Select the specific item by its display index
    std::cout << "\nEnter the number of the item to import (1-" << items.size() << "): ";
    
    int display_index;
    if (!validate_integer_input(display_index, 1, static_cast<int>(items.size()), "Invalid index."))
    {
      return;
    }
    
    // Convert display index to actual index
    size_t actual_index = items[display_index - 1].index;
    
    // Get the item from the library
    auto component = circuit_library.get_item(actual_index);
    
    if (!component)
    {
      throw MenuException("Error: Invalid component.");
    }
    
    // Clone the item based on its type but preserve the original name
    std::shared_ptr<Component> clone;
    std::string original_name = "";
    
    if (component->is_circuit())
    {
      // Clone circuit
      auto original_circuit = std::dynamic_pointer_cast<Circuit>(component);
      if (original_circuit)
      {
        original_name = original_circuit->get_name();
      
        auto circuit_clone = clone_circuit(original_circuit);
      
        // Set name to original name with _copy suffix
        // Check if this is first copy or we need to increment the copy number
        std::string new_name = original_name + "_copy";
      
        // Count existing copies
        int copy_count = 1;
        for (const auto& comp : circuit->get_components())
        {
          if (comp->is_circuit())
          {
            auto existing = std::dynamic_pointer_cast<Circuit>(comp);
            if (existing)
            {
              std::string existing_name = existing->get_name();
            
              // Check if this is already a copy of our target
              if (existing_name.find(original_name + "_copy") == 0)
              {
                copy_count++;
              }
            }
          }
        }
      
        if (copy_count > 1)
        {
          new_name = original_name + "_copy" + std::to_string(copy_count);
        }
      
        circuit_clone->set_name(new_name);
        clone = circuit_clone;
      }
    }
    else if (auto resistor = std::dynamic_pointer_cast<Resistor>(component))
    {
      // Clone resistor
      clone = std::make_shared<Resistor>(resistor->get_resistance());
    }
    else if (auto capacitor = std::dynamic_pointer_cast<Capacitor>(component))
    {
      // Clone capacitor
      clone = std::make_shared<Capacitor>(capacitor->get_capacitance());
    }
    else if (auto inductor = std::dynamic_pointer_cast<Inductor>(component))
    {
      // Clone inductor
      clone = std::make_shared<Inductor>(inductor->get_inductance());
    }
    else
    {
      throw MenuException("Error: Unknown component type.");
    }
    
    if (clone)
    {
      // Add the cloned item to the circuit
      circuit->add_component(clone);
      
      if (original_name.empty())
      {
        std::cout << "Item imported and added to circuit.\n";
      }
      else
      {
        std::cout << "Item " << original_name << " imported and added to circuit.\n";
      }
    }
    else
    {
      throw MenuException("Error: Failed to clone component.");
    }
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error importing from library: ") + e.what());
  }
}

void Menu::display_library()
{
  try
  {
    // First display the current library
    std::cout << format_library_info();
    
    // Then offer sort options
    std::cout << "\nSort options:\n";
    std::cout << "1. Sort by name\n";
    std::cout << "2. Sort by impedance magnitude\n";
    std::cout << "3. Sort by phase\n";
    std::cout << "0. Return to main menu\n";
    std::cout << "Choose: ";
    
    int choice;
    if (!validate_integer_input(choice, 0, 3, "Invalid choice."))
    {
      return;
    }
    
    switch (choice)
    {
      case 1:
        circuit_library.sort_by_name();
        std::cout << "Library sorted by name.\n\n";
        std::cout << format_library_info(); // Show the sorted library
        break;
      case 2:
        circuit_library.sort_by_impedance();
        std::cout << "Library sorted by impedance magnitude.\n\n";
        std::cout << format_library_info(); // Show the sorted library
        break;
      case 3:
        circuit_library.sort_by_phase();
        std::cout << "Library sorted by phase.\n\n";
        std::cout << format_library_info(); // Show the sorted library
        break;
      case 0:
        // Return to main menu
        break;
    }
    
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error displaying library: ") + e.what());
  }
}

void Menu::view_circuit_details()
{
  try
  {
    if (circuit_library.empty())
    {
      std::cout << "Library is empty.\n";
      return;
    }
    
    // Display library
    std::cout << format_library_info();
    
    // Select item type to view
    std::cout << "\nSelect item type to view:\n";
    std::cout << "1. Circuit\n";
    std::cout << "2. Component\n";
    std::cout << "-1. Return to main menu\n";
    std::cout << "Choose: ";
    
    int type_choice;
    if (!validate_integer_input(type_choice, -1, 2, "Invalid choice."))
    {
      return;
    }
    
    if (type_choice == -1)
    {
      return;
    }
    
    LibraryItemType item_type = (type_choice == 1) ? CIRCUIT : COMPONENT;
    
    // Get the display items of the selected type
    auto items = circuit_library.get_display_items(item_type);
    if (items.empty())
    {
      std::cout << "No items of this type available.\n";
      return;
    }
    
    // Select the specific item by its display index
    std::cout << "\nEnter the number of the item to view (1-" << items.size() << ", -1 to return): ";
    
    int display_index;
    if (!validate_integer_input(display_index, -1, static_cast<int>(items.size()), "Invalid index."))
    {
      return;
    }
    
    if (display_index == -1)
    {
      return;
    }
    
    // Convert display index to actual index
    size_t actual_index = items[display_index - 1].index;
    
    // Get the selected item
    auto component = circuit_library.get_item(actual_index);
    
    if (!component)
    {
      throw MenuException("Error: Invalid component.");
    }
    
    if (!component->is_circuit())
    {
      std::cout << "Basic component details:\n";
      std::cout << "Type: " << component->get_type_name() << "\n";
      std::cout << "Impedance: " << format_complex(component->get_impedance()) << " ohm\n";
      std::cout << "Magnitude: " << component->get_magnitude() << " ohm\n";
      std::cout << "Phase: " << std::fixed << std::setprecision(2) << rad_to_deg(component->get_phase()) << " degrees\n";
      
      std::cout << "\nPress Enter to continue...";
      std::cin.get();
      return;
    }
    
    // Cast to Circuit for more details
    auto circuit = std::dynamic_pointer_cast<Circuit>(component);
    if (!circuit)
    {
      throw MenuException("Error: Failed to cast to Circuit.");
    }
    
    // Display basic information
    std::cout << "\nCircuit Information:\n";
    std::cout << "===================\n";
    std::cout << "Name: " << circuit_library.get_item_name(actual_index) << std::endl;
    std::cout << "Type: " << (circuit->get_circuit_type() == Circuit::SERIES ? "Series" : "Parallel") << std::endl;
    std::cout << "Frequency: " << circuit->get_frequency() << " Hz\n";
    std::cout << "Impedance: " << format_complex(circuit->get_impedance()) << " ohm\n";
    std::cout << "Magnitude: " << circuit->get_magnitude() << " ohm\n";
    std::cout << "Phase: " << std::fixed << std::setprecision(2) << rad_to_deg(circuit->get_phase()) << " degrees\n\n";
    
    
    // Visualization options
    int viz_choice;
    std::cout << "\nVisualization Options:\n";
    std::cout << "1. Tree view (complete hierarchy)\n";
    std::cout << "2. ASCII diagram\n";
    std::cout << "-1. Return to previous menu\n";
    std::cout << "0. Return to main menu\n";
    std::cout << "Choose: ";
    
    if (!validate_integer_input(viz_choice, -1, 2, "Invalid input."))
    {
      return;
    }
    
    switch (viz_choice)
    {
      case 1:
        display_circuit_tree(circuit, true);
        break;
      case 2:
        display_circuit_visualization(circuit);
        break;
      case -1: // Return to previous menu
        view_circuit_details(); // Recursively call this function to go back to the view options
        break;
      case 0: // Return to main menu
      default:
        break;
    }
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error viewing circuit details: ") + e.what());
  }
}

void Menu::display_circuit_tree(const std::shared_ptr<Circuit>& circuit, bool deep)
{
  if (!circuit)
  {
    throw MenuException("Cannot display tree for null circuit");
  }
  
  std::cout << "\nCircuit Tree:\n";
  std::cout << "============\n";
  
  if (deep)
  {
    std::cout << circuit->get_deep_component_tree();
  }
  else
  {
    std::cout << circuit->get_component_tree();
  }
  
  std::cout << "\nPress Enter to continue...";
  std::cin.get();
}

void Menu::display_circuit_visualization(const std::shared_ptr<Circuit>& circuit)
{
  if (!circuit)
  {
    throw MenuException("Cannot display visualization for null circuit");
  }
  
  std::cout << "\nCircuit ASCII Diagram:\n";
  std::cout << "====================\n";
  std::cout << circuit->get_terminal_ascii() << "\n";
  
  std::cout << "\nPress Enter to continue...";
  std::cin.get();
}

void Menu::set_frequency()
{
  try
  {
    if (circuit_library.empty())
    {
      std::cout << "Library is empty. Please create a circuit first.\n";
      return;
    }
    
    // Display circuit types that can have frequency set
    std::cout << "Select item type to set frequency:\n";
    std::cout << "1. Circuit\n";
    std::cout << "2. Component\n";
    std::cout << "-1. Return to main menu\n";
    std::cout << "Choose: ";
    
    int type_choice;
    if (!validate_integer_input(type_choice, -1, 2, "Invalid choice."))
    {
      return;
    }
    
    if (type_choice == -1)
    {
      return;
    }
    
    LibraryItemType item_type = (type_choice == 1) ? CIRCUIT : COMPONENT;
    
    // Get the display items of the selected type
    auto items = circuit_library.get_display_items(item_type);
    if (items.empty())
    {
      std::cout << "No items of this type available.\n";
      return;
    }
    
    // Display available items with frequencies
    std::cout << "\nAvailable items:\n";
    for (size_t i = 0; i < items.size(); i++)
    {
      size_t actual_index = items[i].index;
      auto component = circuit_library.get_item(actual_index);
      if (component && component->is_circuit())
      {
        auto circuit = std::dynamic_pointer_cast<Circuit>(component);
        if (circuit)
        {
          std::cout << "[" << (i + 1) << "] " << circuit_library.get_item_name(actual_index)
                    << " (Current frequency: " << circuit->get_frequency() << " Hz)"
                    << std::endl;
        }
      }
    }
    
    // Select item by display index
    std::cout << "\nEnter the number of the item to set frequency (1-" << items.size() << ", -1 to return): ";
    
    int display_index;
    if (!validate_integer_input(display_index, -1, static_cast<int>(items.size()), "Invalid index."))
    {
      return;
    }
    
    if (display_index == -1)
    {
      return;
    }
    
    // Convert display index to actual index
    size_t actual_index = items[display_index - 1].index;
    
    // Enter new frequency
    std::cout << "Enter new frequency (Hz) or enter 0 to cancel: ";
    
    double frequency;
    if (!validate_double_input(frequency, 0.0, std::numeric_limits<double>::max(), 
                           "Invalid frequency. Please enter a positive number or 0 to cancel."))
    {
      return;
    }
    
    if (frequency == 0)
    {
      return;
    }
    
    // Set new frequency
    auto component = circuit_library.get_item(actual_index);
    if (component && component->is_circuit())
    {
      auto circuit = std::dynamic_pointer_cast<Circuit>(component);
      if (circuit)
      {
        circuit->set_frequency(frequency);
        std::cout << "Frequency set to " << frequency << " Hz\n";
      }
    }
    else
    {
      throw MenuException("Error: Invalid circuit.");
    }
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error setting frequency: ") + e.what());
  }
}

void Menu::modify_subcircuit()
{
  try
  {
    if (circuit_library.empty())
    {
      std::cout << "Library is empty. Please create a circuit first.\n";
      return;
    }
    
    std::cout << "Modify Options:\n";
    std::cout << "1. Modify subcircuit\n";
    std::cout << "2. Delete item\n";
    std::cout << "3. Reset library\n";
    std::cout << "-1. Return to main menu\n";
    std::cout << "Choose: ";
    
    int modify_choice;
    if (!validate_integer_input(modify_choice, -1, 3, "Invalid choice."))
    {
      return;
    }
    
    if (modify_choice == -1)
    {
      return;
    }
    
    switch (modify_choice)
    {
      case 1: // Modify subcircuit
        {
          // Get circuits that can contain subcircuits
          auto circuits = circuit_library.get_display_items(CIRCUIT);
          if (circuits.empty())
          {
            std::cout << "No circuits defined yet.\n";
            return;
          }
          
          // Display available circuits
          std::cout << "Circuits:\n";
          for (size_t i = 0; i < circuits.size(); i++)
          {
            size_t actual_index = circuits[i].index;
            std::cout << "[" << (i + 1) << "] " << circuit_library.get_item_name(actual_index) << std::endl;
          }
          
          // Select circuit by display index
          std::cout << "Select a circuit containing subcircuits (1-" << circuits.size() << ", -1 to exit): ";
          
          int display_index;
          if (!validate_integer_input(display_index, -1, static_cast<int>(circuits.size()), "Invalid circuit index."))
          {
            return;
          }
          
          if (display_index == -1)
          {
            return;
          }
          
          // Convert display index to actual index
          size_t actual_index = circuits[display_index - 1].index;
          
          auto component = circuit_library.get_item(actual_index);
          if (!component || !component->is_circuit())
          {
            throw MenuException("Error: Invalid circuit.");
          }
          
          auto circuit = std::dynamic_pointer_cast<Circuit>(component);
          if (!circuit)
          {
            throw MenuException("Error: Failed to cast to Circuit.");
          }
          
          // Display circuit structure with numbered subcircuits
          std::cout << "\nCircuit Structure with Subcircuit IDs:\n";
          int subcircuit_id = 0;
          display_subcircuits(circuit, 0, subcircuit_id);
          
          if (subcircuit_id == 0)
          {
            std::cout << "This circuit has no subcircuits to modify.\n";
            return;
          }
          
          // Select subcircuit to modify
          std::cout << "Enter subcircuit ID to modify (0-" << (subcircuit_id - 1) << ", -1 to exit): ";
          
          int subcircuit_choice;
          if (!validate_integer_input(subcircuit_choice, -1, subcircuit_id - 1, "Invalid subcircuit ID."))
          {
            return;
          }
          
          if (subcircuit_choice == -1)
          {
            return;
          }
          
          // Find the selected subcircuit
          int current_id = 0;
          auto subcircuit = find_subcircuit_by_id(circuit, subcircuit_choice, current_id);
          
          if (!subcircuit)
          {
            throw MenuException("Subcircuit not found.");
          }
          
          // Add components to the subcircuit
          std::cout << "Adding components to subcircuit " << subcircuit->get_name() << "\n";
          add_components_to_circuit(subcircuit);
        }
        break;
        
      case 2: // Delete item
        delete_item();
        break;
        
      case 3: // Reset library
        reset_library();
        break;
        
      default:
        std::cout << "Invalid choice.\n";
    }
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error modifying subcircuit: ") + e.what());
  }
}

void Menu::delete_item()
{
  try
  {
    if (circuit_library.empty())
    {
      std::cout << "Library is empty.\n";
      return;
    }
    
    // Display the library
    std::cout << format_library_info();
    
    // Select item type to delete
    std::cout << "\nSelect item type to delete:\n";
    std::cout << "1. Circuit\n";
    std::cout << "2. Component\n";
    std::cout << "-1. Cancel\n";
    std::cout << "Choose: ";
    
    int type_choice;
    if (!validate_integer_input(type_choice, -1, 2, "Invalid choice."))
    {
      return;
    }
      
    if (type_choice == -1)
    {
      return;
    }
      
    LibraryItemType item_type = (type_choice == 1) ? CIRCUIT : COMPONENT;
    
    // Get items of the selected type
    auto items = circuit_library.get_display_items(item_type);
    if (items.empty())
    {
      std::cout << "No items of this type to delete.\n";
      return;
    }
    
    // Select the item to delete
    std::cout << "\nEnter the number of the item to delete (1-" << items.size() << "): ";
    
    int display_index;
    if (!validate_integer_input(display_index, 1, static_cast<int>(items.size()), "Invalid index."))
    {
      return;
    }
      
    // Convert display index to actual index
    size_t actual_index = items[display_index - 1].index;
    
    // Confirm deletion
    std::string item_name = circuit_library.get_item_name(actual_index);
    if (prompt_for_confirmation("Are you sure you want to delete " + item_name + "? (y/n): "))
    {
      if (circuit_library.remove_item(actual_index))
      {
        std::cout << "Item deleted successfully.\n";
      }
      else
      {
        throw MenuException("Failed to delete item.");
      }
    }
    else
    {
      std::cout << "Deletion canceled.\n";
    }
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error deleting item: ") + e.what());
  }
}

void Menu::reset_library()
{
  try
  {
    if (prompt_for_confirmation("Are you sure you want to reset the library? All items will be deleted. (y/n): "))
    {
      circuit_library.reset();
      std::cout << "Library reset successfully.\n";
    }
    else
    {
      std::cout << "Reset canceled.\n";
    }
  }
  catch (const CircuitException& e)
  {
    throw MenuException(std::string("Error resetting library: ") + e.what());
  }
}

} // namespace CircuitSimulator