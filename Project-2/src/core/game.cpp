#include "game.h"

#include <algorithm>
#include <vector>

#include "decision.h"

#if false
    #define DEBUG_POINTS(x) std::cout << x << std::endl
#else
    #define DEBUG_POINTS(x) ((void)0)
#endif

#if false
    #define DEBUG_AGENT_POINTS(x) std::cout << x << std::endl
#else
    #define DEBUG_AGENT_POINTS(x) ((void)0)
#endif

bool Game::play(std::mt19937& rng, int keepMemoryFor)
{
    int round = 0;
    auto agents = createAgents(rng);

    while (!consensus() && round < m_rounds) 
    {
        DEBUG_AGENT_POINTS("-------------- Round : " << round << "-----------\n");
        std::shuffle(agents.begin(), agents.end(), rng);

        for (int i = 0; i + 1 < m_nAgents; i += 2) 
        {
            auto aShirt = agents[i].shirt();
            auto bShirt = agents[i+1].shirt();
            DEBUG_AGENT_POINTS("Before \n Agent A: " << aShirt << "  Agent B: " << bShirt << "\n");

            bool looseMemory = false;
            if (round + 1 == keepMemoryFor)
            {
                looseMemory = true;
            }

            chooseShirt(agents[i], agents[i + 1], round, rng, looseMemory);
            updateShirtPoints(aShirt, agents[i].shirt());
            updateShirtPoints(bShirt, agents[i+1].shirt());

            DEBUG_AGENT_POINTS("\n   Agent A is Stubborn : " << agents[i].isStubborn() << "\n");
            DEBUG_AGENT_POINTS("\n   Agent A Blue : " << agents[i].bluePoints() << " Red : " << agents[i].redPoints() << "\n");
            DEBUG_AGENT_POINTS("\n   Agent B is Stubborn : " << agents[i+1].isStubborn() << "\n");
            DEBUG_AGENT_POINTS("\n   Agent B Blue : " << agents[i+1].bluePoints() << " Red : " << agents[i+1].redPoints() << "\n");
            DEBUG_AGENT_POINTS("After \n Agent A: " << agents[i].shirt() << "  Agent B: " << agents[i+1].shirt() << "\n"
                         << " Blue Points: " << m_blue << "  Red Points: " << m_red << "\n");
        }
        ++round;
    }


    DEBUG_POINTS("-------------- Final Round : " << round << "-----------\n");

    if (m_blue > m_red)
    {
        DEBUG_POINTS(" BLUE WIN " << m_blue << "\n");
    }
    if (m_blue < m_red)
    {
        DEBUG_POINTS(" RED WIN " << m_red << "\n");
    }
    
    return consensus();
}

std::vector<Agent> Game::createAgents(std::mt19937& rng)
{
    std::vector<Agent> agents;
    for (auto i = 0; i < m_nAgents; ++i) 
    {
        auto agent = Agent(i);
        auto shirt = getShirtRandom(0.5, rng);
        auto isStubborn = getStubbornessRandom(0.1, rng);
        
        if (isStubborn && shirt == Shirt::BLUE) 
        {
            ++m_blueStubborns;
        }
        if (isStubborn && shirt == Shirt::RED) 
        {
            ++m_redStubborns;
        }

        agent.changeShirt(shirt);
        agent.setSttuborn(isStubborn);
        shirt == Shirt::BLUE ? ++m_blue : ++m_red;
        agents.push_back(agent);
    }

    DEBUG_POINTS(" N BLUE STUBBORNS : " << m_blueStubborns << " N RED STUBBORNS : " << m_redStubborns << "\n");
    DEBUG_POINTS(" START BLUE : " << m_blue << " START RED : " << m_red << "\n");

    return agents;
}

void Game::chooseShirt(Agent& a, Agent& b, int round, std::mt19937& rng, bool looseMemory)
{
    strategies::makeDecision(a, b, m_strategy, m_mode, rng, looseMemory, m_theta);
}

void Game::updateShirtPoints(Shirt before, Shirt now)
{
    if (before == now)
    {
        return;
    }

    if (before == Shirt::BLUE && now == Shirt::RED)
    {
        removeBluePoint();
        addRedPoint();
        return;
    }

    if (before == Shirt::RED && now == Shirt::BLUE)
    {
        removeRedPoint();
        addBluePoint();
        return;
    }
}