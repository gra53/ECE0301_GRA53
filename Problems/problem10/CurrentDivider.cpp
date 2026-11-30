#include "CurrentDivider.hpp"
#include <stdexcept>

CurrentDivider::CurrentDivider(double c, double res[], int num_res) : Network(2, num_res + 1)
{
    //must have at least one resistor
    if(num_res < 1)
    {
        throw std::invalid_argument("CurrentDivider must be constructed with at least one resistor.");
    }

    //create current source 
    CurrentSource *src = new CurrentSource();
    set_component(0, src);
    set_component_value(0, c);
    connect_component_terminal_a(0, 0);
    connect_component_terminal_b(0, 1);
    
    //set up resistors in series
    for(int i=1; i<get_num_components(); i++)
    {
        Resistor *r = new Resistor();
        set_component(i, r);
        set_component_value(i, res[i-1]);
        connect_component_terminal_a(i, 0);
        connect_component_terminal_b(i, 1);
    }
    
    //resistors in parallel: V = I_total (source current) * R_e1    
    set_node_voltage(0, 0); //node 0 is grounded
    set_node1_voltage(); // calcualte R_eq to find voltage across CurrentSource component
}

int CurrentDivider::get_num_resistors() const
{
    return get_num_components() - 1;
}

double CurrentDivider::get_source_current() const
{
    return get_component_value(0);
}

double CurrentDivider::get_resistance(int res_idx) const
{
    if(res_idx < 0 || res_idx + 1 >= get_num_components())
    {
        throw std::out_of_range("Resistor index out of range for CurrentDivider");
    }
    return get_component_value(res_idx+1);
}

double CurrentDivider::get_resistor_voltage() const
{
    return get_component_voltage(0); //voltage acroess resistors is the same for all resitors in parallel
}

double CurrentDivider::get_resistor_current(int res_idx) const
{
    if(res_idx < 0 || res_idx + 1 >= get_num_components())
    {
        throw std::out_of_range("Resistor index out of range for CurrentDivider");
    }
    return get_component_current(res_idx+1);
}

void CurrentDivider::set_source_current(double c)
{
    set_component_value(0, c);
    set_node1_voltage();
}

void CurrentDivider::set_resistance(int res_idx, double r)
{
    if(res_idx < 0 || res_idx + 1 >= get_num_components())
    {
        throw std::out_of_range("Resistor index out of range for CurrentDivider");
    }
    if(r < 0)
    {
        throw std::invalid_argument("Resistance cannot be negative");
    }
    set_component_value(res_idx+1, r);
    set_node1_voltage();
}

void CurrentDivider::set_node1_voltage()
{
    double R_eq_inverse = 0;
    for(int i=0; i<get_num_components()-1; i++)
    {
        R_eq_inverse += 1 / get_resistance(i);
    }                           
    double R_eq = 1 / R_eq_inverse;
    
    set_node_voltage(1, R_eq * get_source_current());
}