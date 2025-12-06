// Utils.h
// Student ID: 11027329
// Date: 21/04/2025

#ifndef UTILS_H
#define UTILS_H

#include <sstream>
#include <iomanip>
#include <type_traits>
#include <string>
#include <vector>
#include <complex>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace CircuitSimulator {

// Conversion utilities namespace for mathematical conversions
namespace ConversionUtils {
  // Convert radians to degrees
  template<typename T>
  T rad_to_deg(T radians) {
    static_assert(std::is_floating_point<T>::value, "Type must be floating point");
    return radians * static_cast<T>(180.0) / static_cast<T>(M_PI);
  }
}

// General utilities namespace for shared utility functions
namespace GeneralUtils {
  // Format numeric value with appropriate unit prefixes
  template<typename T>
  std::string format_unit_value(T value, const std::string& base_unit, 
                             const std::vector<std::pair<T, std::string>>& prefixes) {
    static_assert(std::is_arithmetic<T>::value, "Value must be a numeric type");
    
    std::ostringstream oss;
    
    for (const auto& prefix : prefixes) {
      if (value >= prefix.first) {
        oss << std::fixed << std::setprecision(2) << (value / prefix.first) << " " << prefix.second << base_unit;
        return oss.str();
      }
    }
    
    // If no matching prefix, use original value
    oss << std::fixed << std::setprecision(2) << value << " " << base_unit;
    return oss.str();
  }
}

// Format utilities namespace for text formatting functions
namespace FormatUtils {
  // Format resistance value using English notation
  inline std::string format_resistance(double resistance) {
    return GeneralUtils::format_unit_value<double>(resistance, "ohm", {
      {1e6, "M"},
      {1e3, "k"},
      {1.0, ""}
    });
  }

  // Format capacitance value using English notation
  inline std::string format_capacitance(double capacitance) {
    return GeneralUtils::format_unit_value<double>(capacitance, "F", {
      {1.0, ""},
      {1e-3, "m"},
      {1e-6, "u"},  // 'u' for micro
      {1e-9, "n"},
      {1e-12, "p"}
    });
  }

  // Format inductance value using English notation
  inline std::string format_inductance(double inductance) {
    return GeneralUtils::format_unit_value<double>(inductance, "H", {
      {1.0, ""},
      {1e-3, "m"},
      {1e-6, "u"},  // 'u' for micro
      {1e-9, "n"}
    });
  }

  // Format complex value
  template<typename T>
  std::string format_complex(const std::complex<T>& value) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    
    if (value.real() != 0 || value.imag() == 0) {
      oss << value.real();
    }
    
    if (value.imag() > 0) {
      if (value.real() != 0) oss << "+";
      oss << value.imag() << "j";
    } 
    else if (value.imag() < 0) {
      oss << value.imag() << "j";
    }
    
    return oss.str();
  }

  // Format impedance in polar form using English notation
  inline std::string format_impedance_polar(const std::complex<double>& z) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << std::abs(z) << " ohm /_" 
        << std::setprecision(1) << ConversionUtils::rad_to_deg<double>(std::arg(z)) << " deg";
    return oss.str();
  }

  // Format impedance in ASCII text format
  inline std::string format_impedance_ascii(const std::complex<double>& z) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << std::abs(z) << " ohm angle " 
        << std::setprecision(1) << ConversionUtils::rad_to_deg<double>(std::arg(z)) << " deg";
    return oss.str();
  }
}

// Provide backward compatibility by importing common functions to main namespace
using FormatUtils::format_resistance;
using FormatUtils::format_capacitance;
using FormatUtils::format_inductance;
using FormatUtils::format_complex;
using FormatUtils::format_impedance_polar;
using FormatUtils::format_impedance_ascii;
using ConversionUtils::rad_to_deg;

} // namespace CircuitSimulator

#endif