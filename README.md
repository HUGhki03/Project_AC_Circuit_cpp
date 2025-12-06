# AC Circuit Impedance Calculator

A C++ program to compute the impedance of A.C. circuits with arbitrary numbers of resistors, capacitors, and inductors connected in series or parallel.

## Compile Instructions
To compile the code, use:

g++ -std=c++17 -o circuit_simulator main.cpp Resistor.cpp Capacitor.cpp Inductor.cpp Circuit.cpp CircuitLibrary.cpp Menu.cpp

## Features
- Abstract base class for components
- Derived classes for resistor, capacitor, and inductor
- Support for complex circuit structures with nested serial and parallel configurations
- Recursive circuit definitions
- Non-ideal components with parasitic elements
- Circuit visualization using ASCII diagrams
- Comprehensive error handling

## About
This project implements a circuit simulator that calculates impedance, magnitude, and phase for AC circuits. It features a class hierarchy with proper memory management through smart pointers and exception handling.



## AI Usage Disclosure Statement
AI Tools and Resources
I hereby declare that I have utilized AI assistance during the development of this AC Circuit Impedance Calculator project. Specifically, I used Claude AI (Anthropic) as a tool to enhance my understanding and implementation. This disclosure is made in accordance with academic integrity requirements.
Design Phase Prompts
During the design phase of this project, I used the following prompts to assist with conceptualization and planning:

"Explain the basic principles and formulas for circuit impedance calculation, including the behavior of resistors, capacitors, and inductors in AC circuits"
"Help me design an object-oriented class hierarchy for circuit components, including abstract base class and derived classes"
"Design a smart pointer-based memory management strategy for a circuit simulator"
"Design a recursive data structure that can handle series and parallel circuits"



Student ID: 11027329
Date: 21/04/2025
