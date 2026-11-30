#include "PracticalVsCircuit.hpp"
#include <cmath>
#include <vector>
#include <iostream>

PracticalVsCircuit::PracticalVsCircuit(double vs, double rs, double rl) : VoltageDivider(vs, std::vector<double>{rs, rl}.data(), 2)
{
} 

double PracticalVsCircuit::get_source_voltage() const
{
    return VoltageDivider::get_source_voltage() - get_resistor_voltage(0); //get_resistor_voltage(0) gets voltage across the source resistor
}

void PracticalVsCircuit::set_load(double rl)
{
    set_resistance(1, rl);
}

double PracticalVsCircuit::get_load_power() const
{
    if (std::abs(get_resistance(1) - 0.0) < 1e-9 ) 
    {
        std::cout << "Load has resistance of 0.0 Ohms therefore power cannot be calculated." << std::endl;
        return -1.0;
    }
    return std::pow(get_resistor_voltage(1), 2) / get_resistance(1);
}

bool PracticalVsCircuit::maximum_power_transfer(double rl)
{
    set_load(rl);
    double p_max = std::pow(VoltageDivider::get_source_voltage(), 2) / (4.0 * get_resistance(0));  
    return std::abs(p_max - get_load_power()) < 1e-9; //compare doubles 
}