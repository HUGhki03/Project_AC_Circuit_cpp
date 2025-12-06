// main.cpp
// Main program for AC Circuit Impedance Calculator with recursive structures
// Student ID: 11027329
// Date: 21/04/2025

#include <iostream>
#include "CircuitLibrary.h"
#include "Menu.h"

using namespace CircuitSimulator;

// Create a demonstration of non-ideal components with parasitic elements
void create_non_ideal_circuit_demo(CircuitLibrary& library)
{
  try
  {
    std::cout << "\n=== Creating Non-Ideal Circuit Demonstration ===\n";
    
    // 1. Create a non-ideal capacitor (capacitor with parasitic resistance)
    auto non_ideal_cap = std::make_shared<Circuit>(Circuit::SERIES);
    non_ideal_cap->set_name("Non_Ideal_Capacitor");
    
    // Add ideal capacitor and parasitic resistance
    double capacitance = 10e-6; // 10uF
    double cap_parasitic_resistance = 0.5; // 0.5 ohm ESR
    
    non_ideal_cap->add_component(std::make_shared<Capacitor>(capacitance));
    non_ideal_cap->add_component(std::make_shared<Resistor>(cap_parasitic_resistance));
    non_ideal_cap->set_frequency(1000.0); // 1kHz
    
    // 2. Create a non-ideal inductor (inductor with parasitic resistance)
    auto non_ideal_ind = std::make_shared<Circuit>(Circuit::SERIES);
    non_ideal_ind->set_name("Non_Ideal_Inductor");
    
    // Add ideal inductor and parasitic resistance
    double inductance = 1e-3; // 1mH
    double ind_parasitic_resistance = 0.2; // 0.2 ohm DCR
    
    non_ideal_ind->add_component(std::make_shared<Inductor>(inductance));
    non_ideal_ind->add_component(std::make_shared<Resistor>(ind_parasitic_resistance));
    non_ideal_ind->set_frequency(1000.0); // 1kHz
    
    // 3. Create an RLC circuit with non-ideal components
    auto rlc_circuit = std::make_shared<Circuit>(Circuit::SERIES);
    rlc_circuit->set_name("Non_Ideal_RLC");
    
    // Clone the non-ideal components for the RLC circuit
    auto cap_clone = clone_circuit(non_ideal_cap);
    auto ind_clone = clone_circuit(non_ideal_ind);
    
    // Add a main resistor and the non-ideal components to the RLC circuit
    rlc_circuit->add_component(std::make_shared<Resistor>(100.0)); // 100 ohm main resistor
    rlc_circuit->add_component(cap_clone);
    rlc_circuit->add_component(ind_clone);
    rlc_circuit->set_frequency(1000.0); // 1kHz
    
    // 4. Add the non-ideal components to the library
    library.add_circuit(non_ideal_cap, true);
    library.add_circuit(non_ideal_ind, true);
    library.add_circuit(rlc_circuit, false);
    
    // 5. Display impedance information
    std::cout << "Non-ideal circuits added to library.\n";
    std::cout << "You can view their details using the 'View circuit details' option.\n\n";
  }
  catch (const CircuitException& e)
  {
    std::cerr << "Error creating non-ideal circuit demo: " << e.what() << std::endl;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Unexpected error in demo: " << e.what() << std::endl;
  }
  catch (...)
  {
    std::cerr << "Unknown error in demo" << std::endl;
  }
}

int main()
{
  try
  {
    // Unified circuit library
    CircuitLibrary circuit_library;
    
    // Optionally create demonstration non-ideal circuit
    // Uncomment the line below to enable the demo
    //create_non_ideal_circuit_demo(circuit_library);
    
    // Create and run menu
    Menu menu(circuit_library);
    menu.run();
    
    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Fatal error: " << e.what() << std::endl;
    return 1;
  }
  catch (...)
  {
    std::cerr << "Unknown fatal error occurred" << std::endl;
    return 1;
  }
}