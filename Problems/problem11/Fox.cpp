#include "Fox.hpp"
#include <cmath>

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

Fox::Fox()
{
  energy = 7 * MOVE_ENERGY;
  lifetime = 0;
}

Fox::Fox(int e)
{
  energy = e;
  lifetime = 0;
}

AgentType Fox::get_type() const
{
  return FOX;
}

int Fox::get_energy() const
{
  return energy;
}

void Fox::energize(int e)
{
  energy += e;
}

Direction Fox::action() const
{
  switch(lifetime % MOVES)
  {
    case(3):
      return LEFT;
    default:
      return UP;
  }
}

Direction Fox::next_action()
{
  lifetime++;
  return action();
}

bool Fox::can_act() const
{
  return energy > 0;
}

bool Fox::act()
{
  if(can_act())
  {
    energy = std::max(0, energy - MOVE_ENERGY);
    next_action();
    return true;
  }
  return false;
}