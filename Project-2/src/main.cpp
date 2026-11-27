// -------------------------------------------
// The program handles the prisoner's dilemma,
// a classic concept in game theory showing why two rational people might not cooperate,
// even when it is in their best interest to do so.
// It was created as the second project of the POA subject,
// Master Imagine, Universite de Montpellier
// Guimaraes Caixeta Silva Amanda, 2026
// -------------------------------------------

#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>


namespace
{

const size_t TOURS  = 5;
const size_t ROUNDS = 200;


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
    const unsigned int SEED = 42;
    srand(SEED);

    

    return 0;
}