#pragma once

#include <iostream>
#include <map>
#include <vector>

#include "round.h"
#include "strategyName.h"


class Agent
{
  public:
    Agent(int id, StrategyName strategy) : m_id(id), m_strategy(strategy)
    {
        m_shirt = rand() / (double)RAND_MAX < 0.5 ?  m_shirt = Shirt::BLUE : m_shirt = Shirt::RED;
    };

    int id() const { return m_id; }

    void changeShirt() { m_shirt == Shirt::RED ? m_shirt = Shirt::BLUE : m_shirt = Shirt::RED; }
    void changeStrategy(StrategyName strategy) { m_strategy = strategy; }

  private:
    int m_id;

    StrategyName m_strategy;
    Shirt m_shirt;

    std::vector<Round> m_rounds;
};