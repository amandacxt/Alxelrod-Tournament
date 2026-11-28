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

static void decideByThreshold(Agent& p, double theta)
{
    int total = p.bluePoints() + p.redPoints();
    if (total == 0) 
        return;

    double blueRatio = double(p.bluePoints()) / total;
    if (blueRatio > theta)
        p.changeShirt(Shirt::BLUE);
    else if (1.0 - blueRatio > theta)
        p.changeShirt(Shirt::RED);
    // tie: keep the current color
}

static void setPointsForAccumulatedResponse(Agent& a, Agent& b)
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

}


void strategies::makeDecision(Agent& a,
                              Agent& b,
                              StrategyName strategy,
                              Modification mod,
                              std::mt19937& rng,
                              bool looseMemory,
                              double theta)
{
    switch (strategy)
    {
        case StrategyName::SIMPLE_MAJORITY:
            return strategies::runSimpleMajority(a, b, mod, looseMemory);

        case StrategyName::ACCUMULATED_RESPONSE:
            return strategies::runAccumulatedResponse(a, b, mod, looseMemory);
        
        case StrategyName::VOTER_MODEL:
            return strategies::runVoterModel(a, b, rng, mod, looseMemory);
        
        case StrategyName::THRESHOLD:
            return strategies::runThreshold(a, b, theta, mod, looseMemory);

        default:
            return;
    }
}

void strategies::runSimpleMajority(Agent& a, Agent& b, Modification mod, bool looseMemory)
{
    b.shirt() == Shirt::BLUE ? a.addBluePoint() : a.addRedPoint();
    a.shirt() == Shirt::BLUE ? b.addBluePoint() : b.addRedPoint();

    if (mod == Modification::MEMORY_LOSS && looseMemory)
    {
        a.clearPoints();
        b.clearPoints();
    }

    if (!(mod == Modification::STUBBORN && a.isStubborn()))
    {
        decideByPoints(a);
    }

    if (!(mod == Modification::STUBBORN && b.isStubborn()))
    {
        decideByPoints(b);
    }
}

void strategies::runAccumulatedResponse(Agent& a, Agent& b, Modification mod, bool looseMemory)
{
    setPointsForAccumulatedResponse(a, b);

    if (mod == Modification::MEMORY_LOSS && looseMemory)
    {
        a.clearPoints();
        b.clearPoints();
    }

    if (!(mod == Modification::STUBBORN && a.isStubborn()))
    {
        decideByPoints(a);
    }

    if (!(mod == Modification::STUBBORN && b.isStubborn()))
    {
        decideByPoints(b);
    }
}

void strategies::runVoterModel(Agent& a, Agent& b, std::mt19937& rng, Modification mod, bool looseMemory)
{
    std::uniform_real_distribution<double> U(0.0, 1.0);
    Shirt oldA = a.shirt();
    Shirt oldB = b.shirt();

    if (U(rng) < 0.5 && !(mod == Modification::STUBBORN && a.isStubborn())) 
        a.changeShirt(oldB);
    if (U(rng) < 0.5 && !(mod == Modification::STUBBORN && b.isStubborn())) 
        b.changeShirt(oldA);
}

void strategies::runThreshold(Agent& a, Agent& b, double theta, Modification mod, bool looseMemory)
{
    b.shirt() == Shirt::BLUE ? a.addBluePoint() : a.addRedPoint();
    a.shirt() == Shirt::BLUE ? b.addBluePoint() : b.addRedPoint();

    if (mod == Modification::MEMORY_LOSS && looseMemory)
    {
        a.clearPoints();
        b.clearPoints();
    }

    if (!(mod == Modification::STUBBORN && a.isStubborn()))
    {
        decideByThreshold(a, theta);
    }

    if (!(mod == Modification::STUBBORN && b.isStubborn()))
    {
        decideByThreshold(b, theta);
    }
}