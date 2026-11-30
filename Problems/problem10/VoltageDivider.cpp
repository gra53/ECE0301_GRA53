#include "VoltageDivider.hpp"
#include <stdexcept>

VoltageDivider::VoltageDivider(double v, double res[], int num_res) : Network(num_res + 1, num_res + 1)
{   
    //less than 1 resistor is illegal
    if(num_res < 1)
    {
        throw std::invalid_argument("Voltage Divider circuit must have at least 1 resistor");
    }

    //create the voltage source and set it to the first index of components array. Assign node terminals
    VoltageSource *src = new VoltageSource(); 
    set_component(0, src);
    set_component_value(0, v);
    connect_component_terminal_a(0, 0);
    connect_component_terminal_b(0, 1);

    //set up resister componenets and attatch them to the VoltageDivider networkx
    double R_total = 0; //keep track of total resistance so we can calculate current of the voltage divider circiut (resistors in series, therefore constant current throughout)
    for(int i=1; i<get_num_components()-1; i++)  //loop through all resistors except the last one
    {
        Resistor *r =  new Resistor(); //create and set a new resistor component
        set_component(i, r);
        set_component_value(i, res[i-1]);

        connect_component_terminal_b(i, i); //link its terminals to Nodes
        connect_component_terminal_a(i, i+1);
        
        R_total += res[i-1]; //add to total resistance
    }

    //handle last resistor
    int last_res_idx = get_num_components()-1;
    Resistor *r = new Resistor();
    set_component(last_res_idx, r);
    set_component_value(last_res_idx, res[num_res-1]);
    
    connect_component_terminal_b(last_res_idx, get_num_nodes()-1);  
    connect_component_terminal_a(last_res_idx, 0); //final resistor terminal A is linked back to the beginning

    update_node_voltages();
}

int VoltageDivider::get_num_resistors() const
{
    return get_num_components()-1;
}

double VoltageDivider::get_source_voltage() const
{
    return get_component_value(0);
}

double VoltageDivider::get_resistor_voltage(int res_idx) const
{
    if(res_idx < 0 || res_idx + 1 >= get_num_components())
    {
        throw std::out_of_range("Resistor component index out of range of componenets array");
    }
    return get_component_voltage(res_idx+1);
}

double VoltageDivider::get_resistance(int res_idx) const
{   
    if(res_idx < 0) throw std::out_of_range("Resistance index must be greater than or equal to 0");
    return get_component_value(res_idx + 1); //also validates index is less than size
}

double VoltageDivider::get_loop_current() const
{
    return get_component_current(1);
}

void VoltageDivider::set_source_voltage(double v)
{
    set_component_value(0, v);
    update_node_voltages();
}

void VoltageDivider::set_resistance(int res_idx, double res)
{
    if(res_idx < 0) throw std::out_of_range("Resistance index must be greater than or equal to 0");
    if(res < 0) //validate resistance
    {
        throw std::invalid_argument("Resistance must be positive or zero");
    }
    set_component_value(res_idx + 1, res); //also validates index
    update_node_voltages();
}

void VoltageDivider::update_node_voltages()
{
    //ground
    set_node_voltage(0, 0);

    //calculate total resistance to get new current
    double R_total = 0;
    for(int i=0; i<get_num_components()-1; i++)
    {
        R_total += get_resistance(i);
    }
    double I_updated = get_component_voltage(0) / R_total;
    
    //now iterate thru again to update all the node voltages
    double v = get_component_voltage(0);
    for(int i=1; i<get_num_nodes(); i++)
    {   
        set_node_voltage(i, v);
        v -= I_updated * get_resistance(i-1);
    }
}