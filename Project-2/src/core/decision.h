#pragma once

#include <vector>

#include "../shared/strategyName.h"
#include "../shared/agent.h"

namespace strategies 
{
    void makeDecision(Agent& a,
                      Agent& b,
                      StrategyName strategy,
                      std::mt19937& rng,
                      int round,
                      double theta = 0.0);

    /* Choose the most frequent color used by other agents */
    void runSimpleMajority(Agent& a, Agent& b);

    /* Choose the colors with which the agent matched the most with other agents*/
    void runAccumulatedResponse(Agent& a, Agent& b);

    /* Change to the same shirt as current oponent with a 50% chance*/
    void runVoterModel(Agent& a, Agent& b, std::mt19937& rng);

    /* Change shirt to a certain color if its points have a bigger ratio then a constant theta */
    void runThreshold(Agent& a, Agent& b, double theta);

    /* Stubborn agents dont change their shirt color.
       Not stubborn agents change their color accordingly to accumulated response rule */
    void runStubborn(Agent& a, Agent& b);
};