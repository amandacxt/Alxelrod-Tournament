#pragma once

#include <iostream>
#include <map>
#include <vector>

#include "round.h"
#include "strategyName.h"


class Agent
{
  public:
    Agent(int id) : m_id(id)
    {
    };

    int id() const { return m_id; }

    Shirt shirt() const { return m_shirt; }
    int bluePoints() const { return m_blue; }
    int redPoints() const { return m_red; }

    void changeShirt(Shirt shirt) { m_shirt = shirt; }

    void addBluePoint() { ++m_blue; }
    void addRedPoint() { ++m_red; }

    void removeBluePoint() { --m_blue; }
    void removeRedPoint() { --m_red; }

  private:
    int m_id;
    Shirt m_shirt;
    int m_blue {0}; // number of blue shirts seen so far
    int m_red {0};  // number of red shirts seen so far

    std::vector<Round> m_history;
};