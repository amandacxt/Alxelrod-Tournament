#pragma once

#include <iostream>
#include <random>


enum Shirt
{
    RED,
    BLUE,
};

static Shirt getShirtRandom(double probability, std::mt19937& rng)
{
    std::uniform_real_distribution<double> U(0.0, 1.0);
    return U(rng) < probability ? Shirt::BLUE : Shirt::RED;
}

static bool getStubbornessRandom(double probability, std::mt19937& rng)
{
    std::uniform_real_distribution<double> U(0.0, 1.0);
    return U(rng) < probability ? true : false;
}

static Shirt opposite(Shirt s)
{
    return s == Shirt::RED ? Shirt::BLUE : Shirt::RED;
}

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