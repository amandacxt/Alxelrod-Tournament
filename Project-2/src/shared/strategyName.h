#pragma once

enum StrategyName
{
    SIMPLE_MAJORITY
};

inline const char* label(StrategyName s)
{
    switch (s)
    {
        case StrategyName::SIMPLE_MAJORITY:               return "SIMPLE_MAJORITY";
    }
}