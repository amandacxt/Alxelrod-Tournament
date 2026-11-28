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
    Game(int rounds, int nAgents, StrategyName strategy, double theta = 0.0) :
        m_rounds(rounds),
        m_nAgents(nAgents),
        m_strategy(strategy),
        m_theta(theta)
    {};

    bool play(std::mt19937& rng);

  private:
    std::vector<Agent> createAgents(std::mt19937& rng);

    void chooseShirt(Agent& a, Agent& b, int round, std::mt19937& rng);
    void updateShirtPoints(Shirt before, Shirt now);

    bool consensus() 
    { 
      if (m_strategy == StrategyName::STUBBORN) 
      {
          if (m_blue + m_redStubborns == m_nAgents)
            return true;
          if (m_red + m_blueStubborns == m_nAgents)
            return true;
          return false;
      }
      return m_blue == 0 || m_red == 0 ? true : false; }

    void addBluePoint() { ++m_blue; }
    void addRedPoint() { ++m_red; }

    void removeBluePoint() { --m_blue; }
    void removeRedPoint() { --m_red; }

  private:
    int m_rounds;
    int m_nAgents;

    int m_blue {0};
    int m_red {0};
    int m_blueStubborns {0};
    int m_redStubborns {0};

    double m_theta; // Threshold

    StrategyName m_strategy;
};