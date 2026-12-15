#include "Squirrel.hpp"
#include <algorithm>

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

Squirrel::Squirrel()
{
  energy = 4 * MOVE_ENERGY;
  lifetime = 0;
}

Squirrel::Squirrel(int e)
{
  energy = e;
  lifetime = 0;
}

AgentType Squirrel::get_type() const
{
  return SQUL;
}

int Squirrel::get_energy() const
{
  return energy;
}

void Squirrel::energize(int e)
{
  energy += e;
}

Direction Squirrel::action() const
{
  switch(lifetime % MOVES)
  {
    case(0):
      return UP;
    default:
      return LEFT;
  }
}

Direction Squirrel::next_action()
{
  lifetime++;
  return action();
}

bool Squirrel::can_act() const
{
  return energy > 0;
}

bool Squirrel::act()
{
  if(can_act())
  {
    energy = std::max(0, energy - MOVE_ENERGY);
    next_action();
    return true;
  }
  return false;
}