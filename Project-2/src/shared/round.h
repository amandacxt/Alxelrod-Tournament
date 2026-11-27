#pragma once

#include <iostream>


enum Shirt
{
    RED,
    BLUE,
};

inline std::ostream& operator<<(std::ostream& os, Shirt s)
{
    switch (s)
    {
        case Shirt::RED:       return os << "RED";
        case Shirt::BLUE:      return os << "BLUE";
    }
    return os << "UNKNOWN";
}

class Round
{
  public:
    Round(Shirt mine, Shirt other) : m_mine(mine), m_other(other) {};

  private:
    Shirt m_mine;
    Shirt m_other;
};