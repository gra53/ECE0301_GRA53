#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

Acorn::Acorn()
{
    energy = PHOTO_ENERGY;
    lifetime = 0;
}

Acorn::Acorn(int e)
{
    energy = e;
    lifetime = 0;
}

AgentType Acorn::get_type() const
{
    return ACORN;
}

int Acorn::get_energy() const
{
    return energy;
}

void Acorn::energize(int e)
{
    energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{
    switch(lifetime % 4)
    {
        case 0:
            return LEFT;
        case 1:
            return UP;
        case 2:
            return RIGHT;
        case 3:
            return DOWN;
    }
    return LEFT;
}

Direction Acorn::next_action()
{
    lifetime++;
    return action();
}

bool Acorn::can_act() const
{
    return energy >= GROW_ENERGY;
}

bool Acorn::act()
{
    if(can_act())
    {
        energy -= GROW_ENERGY;
        lifetime++;
        return true;
    }
    return false;
}