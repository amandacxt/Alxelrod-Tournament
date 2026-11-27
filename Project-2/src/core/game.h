#pragma once

#include <cstddef>
#include <tuple>
#include <vector>

#include "../shared/agent.h"
#include "../shared/round.h"



class Game
{
  public: 
    Game(size_t rounds, int nAgents, StrategyName strategy) :
        m_rounds(rounds),
        m_nAgents(nAgents),
        m_strategy(strategy)
    {};

    bool play();

  private:
    size_t m_rounds;
    int m_nAgents;

    StrategyName m_strategy;
};