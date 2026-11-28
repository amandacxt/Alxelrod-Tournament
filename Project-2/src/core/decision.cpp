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


void strategies::runAccumulatedResponse(Agent& a, Agent& b)
{
    if (a.shirt() == b.shirt()) 
    {
        if(a.shirt() == Shirt::BLUE)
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


    a.bluePoints() > a.redPoints() ? a.changeShirt(Shirt::BLUE)
                                    : a.changeShirt(Shirt::RED);


    b.bluePoints() > b.redPoints() ? b.changeShirt(Shirt::BLUE)
                                    : b.changeShirt(Shirt::RED);

}