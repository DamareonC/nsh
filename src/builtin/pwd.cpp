#include "../util.hpp"
#include "builtin.hpp"

#include <cstring>
#include <filesystem>
#include <format>
#include <iostream>

namespace fs = std::filesystem;

void pwd(const std::vector<char*>& tokens, int& lastStatus)
{
    bool resolveSymlink{false};
    lastStatus = EXIT_SUCCESS;

    for (int i = 1; i < tokens.size(); i++)
    {
        if (std::strcmp(tokens[i], "-L") == 0)
        {
            resolveSymlink = false;
            continue;
        }
        else if (std::strcmp(tokens[i], "-P") == 0)
        {
            resolveSymlink = true;
            continue;
        }
        else if (tokens[i][0] == '-')
        {
            std::cerr << std::format("nsh: pwd: '{}' is not a valid flag\n", tokens[i]);
        }
        else
        {
            std::cerr << std::format("nsh: pwd: '{}' is an argument, not a flag\n", tokens[i]);
        }

        freeTokens(tokens);

        lastStatus = EXIT_SHELL_MISUSE;
        return;
    }

    std::error_code errorCode{};
    const fs::path currentPath{fs::current_path(errorCode)};

    if (errorCode.value() != ERROR_CODE_OK)
    {
        std::cerr << std::format("nsh: pwd: error reading current working directory: {}\n", errorCode.message());
    }
    else
    {
        const char* const pwdEV{std::getenv("PWD")};

        if (pwdEV == nullptr || pwdEV[0] == '\0')
        {
            setenv("PWD", currentPath.c_str(), 1);
        }
        else
        {
            if (fs::is_symlink(pwdEV, errorCode))
            {
                std::cout << (resolveSymlink ? currentPath.c_str() : pwdEV) << "\n"; // Using c_str() since the implicit string conversion includes quotes
                freeTokens(tokens);

                lastStatus = EXIT_SUCCESS;
                return;
            }
            else if (errorCode.value() != ERROR_CODE_OK)
            {
                std::cerr << std::format("nsh: pwd: error reading current working directory: {}\n", errorCode.message());
                freeTokens(tokens);

                lastStatus = EXIT_FAILURE;
                return;
            }
        }

        std::cout << currentPath.c_str() << "\n"; // Using c_str() since the implicit string conversion includes quotes
    }

    freeTokens(tokens);
    lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
}
