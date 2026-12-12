#include "../util.hpp"
#include "builtin.hpp"

#include <cstring>
#include <filesystem>
#include <format>
#include <iostream>

#include <pwd.h>
#include <unistd.h>

namespace fs = std::filesystem;

void cd(const std::vector<char*>& tokens, int& lastStatus)
{
    if (tokens.size() == 1)
    {
        const char* const homeEV{std::getenv("HOME")};

        if (homeEV == nullptr || homeEV[0] == '\0')
        {
            errno = 0;

            const uid_t uid{getuid()};
            const passwd* const passwd{getpwuid(uid)};

            if (passwd == nullptr)
            {
                if (errno != 0)
                {
                    std::cerr << std::format("nsh: cd: error reading pwuid for uid {}: {}\n", uid, std::strerror(errno));
                }
                else
                {
                    std::cerr << std::format("nsh: cd: found no matching pwuid for uid {}\n", uid);
                }

                freeTokens(tokens);
                lastStatus = EXIT_FAILURE;
            }
            else
            {
                const fs::path homeDir{passwd->pw_dir};
                std::error_code errorCode{};

                fs::current_path(homeDir, errorCode);

                if (errorCode.value() != 0)
                {
                    std::cerr << std::format("nsh: cd: error changing directory to {}: {}\n", passwd->pw_dir, errorCode.message());
                }

                freeTokens(tokens);
                lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
            }
        }
        else
        {
            const fs::path homeDir{homeEV};
            std::error_code errorCode{};

            fs::current_path(homeDir, errorCode);

            if (errorCode.value() != 0)
            {
                std::cerr << std::format("nsh: cd: error changing directory to {}: {}\n", homeEV, errorCode.message());
            }

            freeTokens(tokens);
            lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
        }
    }
    else
    {
        const fs::path cwd{tokens[1]};
        std::error_code errorCode{};

        fs::current_path(cwd, errorCode);

        if (errorCode.value() != 0)
        {
            std::cerr << std::format("nsh: cd: error changing directory to {}: {}\n", tokens[1], errorCode.message());
        }

        freeTokens(tokens);
        lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
    }
}
