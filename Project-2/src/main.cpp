// -------------------------------------------
//
// Master Imagine, Universite de Montpellier
// Guimaraes Caixeta Silva Amanda, 2026
// -------------------------------------------

#include "shared/strategyName.h"

#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ostream>
#include <random>
#include <string>
#include <vector>

#include "core/game.h"

#if true
    #define DEBUG_RESULT(x) std::cout << x << std::endl
#else
    #define DEBUG_RESULT(x) ((void)0)
#endif


namespace
{

const size_t AGENTS  = 100;
const size_t ROUNDS = 1000;
const size_t SEED = 42;


void printUsage(const char* program)
{
    std::cout << "Usage:\n"
              << "  " << program << " <s>          both players use strategy s\n"
              << "  " << program << " <sA> <sB>    player A vs player B\n"
              << "  " << program << " all          round-robin tournament\n"
              << "  " << program << " all inconnu  round-robin tournament with unknown horizon \n"
              << "  " << program << " all bruit    round-robin tournament with noise\n"
              << "Strategies: 0=ALL_D 1=RANDOM 2=TIT_FOR_TAT 3=TESTER 4=JOSS 5=TIT_FOR_TWO_TATS 6=GRUDGER 7=NONE(random)\n";
}



} // end namespace

int main(int argc, char ** argv)
{
    std::mt19937 rng(SEED);

    auto c = 0;
    auto notc = 0;

    for (auto i = 0; i < 100; i++)
    {
        //std::cout << "NEW RUN" <<std::endl;
        auto game = Game(ROUNDS, AGENTS, StrategyName::ACCUMULATED_RESPONSE, Modification::MEMORY_LOSS);
        auto consensus = game.play(rng, 10);

        consensus ? ++c : ++notc;
    }

    DEBUG_RESULT("\n   Final Result : \nConsensus " << c << " No Consensus : " << notc << "\n");

    return 0;
}