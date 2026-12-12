#include "../util.hpp"
#include "builtin.hpp"

void trueBuiltin(const std::vector<char*>& tokens, int& lastStatus)
{
    freeTokens(tokens);
    lastStatus = EXIT_SUCCESS;
}
