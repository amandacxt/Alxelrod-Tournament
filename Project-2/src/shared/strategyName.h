#pragma once

enum StrategyName
{
    SIMPLE_MAJORITY,
    ACCUMULATED_RESPONSE,
    VOTER_MODEL,
    THRESHOLD
};

enum Modification
{
    STUBBORN,    // Stubborn agents dont change their shirt color.
    MEMORY_LOSS,  // For each n rounds, the agents's history of points is erased
    NONE
};

inline const char* label(StrategyName s)
{
    switch (s)
    {
        case StrategyName::SIMPLE_MAJORITY:               return "SIMPLE_MAJORITY";
        case StrategyName::ACCUMULATED_RESPONSE:          return "ACCUMULATED_RESPONSE";
        case StrategyName::VOTER_MODEL:                   return "VOTER_MODEL";
        case StrategyName::THRESHOLD:                     return "THRESHOLD";
    }
}

inline const char* label(Modification m)
{
    switch (m)
    {
        case Modification::STUBBORN:             return "STUBBORN";
        case Modification::MEMORY_LOSS:          return "MEMORY_LOSS";
        case Modification::NONE:                 return "NONE";
    }
}