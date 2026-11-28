#include "decision.h"

void strategies::makeDecision(Agent& a,
                              Agent& b,
                              StrategyName strategy,
                              int round)
{
    switch (strategy)
    {
        case StrategyName::SIMPLE_MAJORITY:
            return strategies::runSimpleMajority(a, b);
        
        default:
            return;
    }
}

void strategies::runSimpleMajority(Agent& a, Agent& b)
{
    b.shirt() == Shirt::BLUE ? a.addBluePoint() : a.addRedPoint();
    a.shirt() == Shirt::BLUE ? b.addBluePoint() : b.addRedPoint();

    if(a.bluePoints() > a.redPoints())
    {
        a.changeShirt(Shirt::BLUE);
    } 
    else if(a.bluePoints() < a.redPoints())
    {
        a.changeShirt(Shirt::RED);
    }

    if(b.bluePoints() > b.redPoints())
    {
        b.changeShirt(Shirt::BLUE);
    } 
    else if(b.bluePoints() < b.redPoints())
    {
        b.changeShirt(Shirt::RED);
    }
}