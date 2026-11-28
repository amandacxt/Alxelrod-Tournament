#include "decision.h"

#include "../shared/round.h"


static void decideByPoints(Agent& p)
{
    if (p.bluePoints() > p.redPoints())
        p.changeShirt(Shirt::BLUE);

    else if (p.bluePoints() < p.redPoints()) 
        p.changeShirt(Shirt::RED);
    // tie: keep the current color
}

void strategies::makeDecision(Agent& a,
                              Agent& b,
                              StrategyName strategy,
                              std::mt19937& rng,
                              int round)
{
    switch (strategy)
    {
        case StrategyName::SIMPLE_MAJORITY:
            return strategies::runSimpleMajority(a, b);

        case StrategyName::ACCUMULATED_RESPONSE:
            return strategies::runAccumulatedResponse(a, b);

        default:
            return;
    }
}

void strategies::runSimpleMajority(Agent& a, Agent& b)
{
    b.shirt() == Shirt::BLUE ? a.addBluePoint() : a.addRedPoint();
    a.shirt() == Shirt::BLUE ? b.addBluePoint() : b.addRedPoint();

    decideByPoints(a);
    decideByPoints(b);
}


void strategies::runAccumulatedResponse(Agent& a, Agent& b)
{
    Shirt wornA =  a.shirt();
    Shirt wornB = b.shirt();

    if (wornA == wornB) 
    {
        if(wornA == Shirt::BLUE)
        {
            a.addBluePoint();
            b.addBluePoint();
        }
        else
        {
            a.addRedPoint();
            b.addRedPoint();
        }
    }
    else 
    {
        if(wornA == Shirt::BLUE)
        {
            a.removeBluePoint();
        }
        else 
        {
            a.removeRedPoint();
        }

        if(wornB == Shirt::BLUE)
        {
            b.removeBluePoint();
        }
        else 
        {
            b.removeRedPoint();
        }
    }

    decideByPoints(a);
    decideByPoints(b);

}