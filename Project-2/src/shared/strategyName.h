#pragma once

enum StrategyName
{
    SIMPLE_MAJORITY,
    ACCUMULATED_RESPONSE,
    VOTER_MODEL,
    THRESHOLD,
    STUBBORN
};

inline const char* label(StrategyName s)
{
    switch (s)
    {
        case StrategyName::SIMPLE_MAJORITY:               return "SIMPLE_MAJORITY";
        case StrategyName::ACCUMULATED_RESPONSE:          return "ACCUMULATED_RESPONSE";
        case StrategyName::VOTER_MODEL:                   return "VOTER_MODEL";
        case StrategyName::THRESHOLD:                     return "THRESHOLD";
        case StrategyName::STUBBORN:                      return "STUBBORN";
    }
}