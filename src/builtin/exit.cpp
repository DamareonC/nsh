#include "../util.hpp"
#include "builtin.hpp"

#include <format>
#include <iostream>

void exitBuiltin(const std::vector<char*>& tokens, int& lastStatus)
{
    if (tokens.size() == 1)
    {
        freeTokens(tokens);
        std::exit(lastStatus);
    }
    else if (tokens.size() == 2)
    {
        int status{0};
        const std::string_view arg{tokens[1]};
        const auto [ptr, errorCode]{std::from_chars(arg.data(), arg.data() + arg.size(), status)};

        if (errorCode == std::errc{}) // Not using a switch since there is no success enumerator in std::errc
        {
            freeTokens(tokens);
            std::exit(status);
        }
        else if (errorCode == std::errc::invalid_argument)
        {
            std::cerr << std::format("nsh: exit: '{}' is not a valid integer\n", tokens[1]);
        }
        else if (errorCode == std::errc::result_out_of_range)
        {
            std::cerr << std::format("nsh: exit: '{}' is out of range\n", tokens[1]);
        }
        else
        {
            std::cerr << "nsh: exit: an error has occured\n";
        }
    }
    else
    {
        std::cerr << "nsh: exit: too many arguments\n";
    }

    freeTokens(tokens);
    lastStatus = EXIT_SHELL_MISUSE;
}
