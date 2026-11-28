#pragma once

#include <cstddef>
#include <random>
#include <tuple>
#include <vector>

#include "../shared/agent.h"
#include "../shared/round.h"



class Game
{
  public: 
    Game(int rounds, int nAgents, StrategyName strategy) :
        m_rounds(rounds),
        m_nAgents(nAgents),
        m_strategy(strategy)
    {};

    bool play(std::mt19937& rng);

  private:
    std::vector<Agent> createAgents(std::mt19937& rng);

    void chooseShirt(Agent& a, Agent& b, int round, std::mt19937& rng);
    void updateShirtPoints(Shirt before, Shirt now);

    bool consensus() { return m_blue == 0 || m_red == 0 ? true : false; }

    void addBluePoint() { ++m_blue; }
    void addRedPoint() { ++m_red; }

    void removeBluePoint() { --m_blue; }
    void removeRedPoint() { --m_red; }

  private:
    int m_rounds;
    int m_nAgents;

    int m_blue {0};
    int m_red {0};

    StrategyName m_strategy;
};