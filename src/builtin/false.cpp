#include "../util.hpp"
#include "builtin.hpp"

void falseBuiltin(const std::vector<char*>& tokens, int& lastStatus)
{
    freeTokens(tokens);
    lastStatus = EXIT_SUCCESS;
}
