#pragma once

#include <vector>

#include "../shared/strategyName.h"
#include "../shared/agent.h"

namespace strategies 
{
    void makeDecision(Agent& a,
                      Agent& b,
                      StrategyName strategy,
                      Modification mod,
                      std::mt19937& rng,
                      bool looseMemory = false,
                      double theta = 0.0);

    /* Choose the most frequent color used by other agents */
    void runSimpleMajority(Agent& a, Agent& b, Modification mod, bool looseMemory);

    /* Choose the colors with which the agent matched the most with other agents*/
    void runAccumulatedResponse(Agent& a, Agent& b, Modification mod, bool looseMemory);

    /* Change to the same shirt as current oponent with a 50% chance*/
    void runVoterModel(Agent& a, Agent& b, std::mt19937& rng, Modification mod, bool looseMemory);

    /* Change shirt to a certain color if its points have a bigger ratio then a constant theta */
    void runThreshold(Agent& a, Agent& b, double theta, Modification mod, bool looseMemory);
};