// -------------------------------------------
// HAI716I - Projet 2 (partie 2), Sujet B : le jeu du tee-shirt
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
const size_t GAMES = 100;
const size_t SEED = 42;

struct Options
{
    StrategyName strategy = StrategyName::ACCUMULATED_RESPONSE;
    Modification mod = Modification::NONE;
    double   theta  = 0.6;   // only used by "threshold"
    int      period = 10;    // only used by "memory loss"

    bool thetaGiven  = false;   // true if --theta was passed
    bool periodGiven = false;   // true if --period was passed
};

bool parseStrategy(const std::string& s, Options& o)
{
    if (s == "simple")              o.strategy = StrategyName::SIMPLE_MAJORITY;
    else if (s == "accumulated")    o.strategy = StrategyName::ACCUMULATED_RESPONSE;
    else if (s == "voter")          o.strategy = StrategyName::VOTER_MODEL;
    else if (s == "threshold")      o.strategy = StrategyName::THRESHOLD;
    else return false;

    return true;
}

bool parseMod(const std::string& s, Options& o)
{
    if (s == "none")            o.mod = Modification::NONE;
    else if (s == "stubborn")   o.mod = Modification::STUBBORN;
    else if (s == "memory")     o.mod = Modification::MEMORY_LOSS;
    else return false;

    return true;
}

void printUsage(const char* program)
{
    std::cout
        << "Usage: " << program << " <strategy> [options]\n\n"
        << "Strategies:\n"
        << "  simple        simple majority\n"
        << "  accumulated   highest accumulated reward\n"
        << "  voter         imitate the last partner\n"
        << "  threshold     majority with threshold theta\n\n"
        << "Options:\n"
        << "  --mod <none|stubborn|memory>   game modification (default: none)\n"
        << "  --theta <x>      threshold in [0.5, 1); only with 'threshold' (default: 0.6)\n"
        << "  --period <k>     memory reset every k rounds; only with --mod memory (default: 10)\n\n"
        << "Fixed protocol: " << AGENTS << " agents, " << ROUNDS << " max rounds, "
        << GAMES << " games, seeds " << SEED << "\n\n"
        << "Examples:\n"
        << "  " << program << " accumulated\n"
        << "  " << program << " threshold --theta 0.7\n"
        << "  " << program << " simple --mod stubborn\n"
        << "  " << program << " accumulated --mod memory --period 5\n";
}

void printProtocol(const Options& o)
{
    std::cout << "=== HAI716I Projet 2 (partie 2), Sujet B : jeu du tee-shirt ===\n"
              << "strategy     : " << label(o.strategy) << "\n"
              << "modification : " << label(o.mod) << "\n"
              << "agents       : " << AGENTS << "\n"
              << "max rounds   : " << ROUNDS << "\n"
              << "games        : " << GAMES << "\n";

    if (o.strategy == StrategyName::THRESHOLD)
        std::cout << "theta        : " << o.theta << "\n";
    if (o.mod == Modification::MEMORY_LOSS)
        std::cout << "reset period : " << o.period << " rounds\n";
    std::cout << "================================================================\n";
}

// Returns false (and prints why) if the command line is invalid
bool parseArgs(int argc, char** argv, Options& o)
{
    if (argc < 2 || !parseStrategy(argv[1], o))
    {
        std::cout << "Unknown or missing strategy.\n\n";
        return false;
    }

    for (int i = 2; i < argc; ++i)
    {
        std::string key = argv[i];
        if (i + 1 >= argc)
        {
            std::cout << "Missing value for " << key << "\n\n";
            return false;
        }
        std::string value = argv[++i];

        try
        {
            if (key == "--mod")
            {
                if (!parseMod(value, o)) { std::cout << "Unknown modification: " << value << "\n\n"; return false; }
            }
            else if (key == "--theta")  { o.theta  = std::stod(value); o.thetaGiven  = true; }
            else if (key == "--period") { o.period = std::stoi(value); o.periodGiven = true; }
            else { std::cout << "Unknown option: " << key << "\n\n"; return false; }
        }
        catch (const std::exception&)
        {
            std::cout << "Invalid value for " << key << ": " << value << "\n\n";
            return false;
        }
    }

    // --theta only makes sense with the threshold strategy
    if (o.thetaGiven && o.strategy != StrategyName::THRESHOLD)
    {
        std::cout << "--theta can only be used with the 'threshold' strategy\n\n";
        return false;
    }

    // --period only makes sense with the memory modification
    if (o.periodGiven && o.mod != Modification::MEMORY_LOSS)
    {
        std::cout << "--period can only be used with --mod memory\n\n";
        return false;
    }

    if (o.periodGiven && o.period < 1)
    {
        std::cout << "--period must be >= 1\n\n";
        return false;
    }
    if (o.thetaGiven && (o.theta < 0.5 || o.theta >= 1.0))
    {
        std::cout << "--theta must be in [0.5, 1)\n\n";
        return false;
    }
    return true;
}

} // end namespace

int main(int argc, char** argv)
{
    Options opt;
    if (!parseArgs(argc, argv, opt))
    {
        printUsage(argv[0]);
        return 1;
    }

    printProtocol(opt);

    std::mt19937 rng(SEED);

    int consensus = 0;
    int noConsensus = 0;
    std::string log;

    for (int i = 0; i < GAMES; ++i)
    {
        Game game(ROUNDS, AGENTS, opt.strategy, opt.mod, opt.theta);
        bool ok = game.play(rng, log, opt.period);

        ok ? ++consensus : ++noConsensus;
    }

    std::cout << "\n" << log;

    std::cout << "\nFinal result:\n"
              << "  consensus    : " << consensus << "\n"
              << "  no consensus : " << noConsensus << "\n";
    return 0;
}
