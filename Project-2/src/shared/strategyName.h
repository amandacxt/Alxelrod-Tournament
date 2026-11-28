#pragma once

enum StrategyName
{
    SIMPLE_MAJORITY,
    ACCUMULATED_RESPONSE
};

inline const char* label(StrategyName s)
{
    switch (s)
    {
        case StrategyName::SIMPLE_MAJORITY:               return "SIMPLE_MAJORITY";
        case StrategyName::ACCUMULATED_RESPONSE:          return "ACCUMULATED_RESPONSE";
    }
}