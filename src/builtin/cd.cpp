#include "../util.hpp"
#include "builtin.hpp"

#include <cstring>
#include <filesystem>
#include <format>
#include <iostream>

#include <pwd.h>
#include <unistd.h>

namespace fs = std::filesystem;

static void setCurrentDir(const std::vector<char*>& tokens, int& lastStatus, const char* const dir, const bool resolveSymlink)
{
    fs::path newDir{dir};
    std::error_code errorCode{};

    fs::current_path(newDir, errorCode);

    if (errorCode.value() != ERROR_CODE_OK)
    {
        std::cerr << std::format("nsh: cd: error changing directory to {}: {}\n", newDir.c_str(), errorCode.message());
    }
    else
    {
        if (resolveSymlink)
        {
            newDir = fs::read_symlink(newDir, errorCode);

            if (errorCode.value() != ERROR_CODE_OK)
            {
                std::cerr << std::format("nsh: cd: error changing directory to {}: {}\n", newDir.c_str(), errorCode.message());
                freeTokens(tokens);

                lastStatus = EXIT_FAILURE;
                return;
            }
        }

        setenv("PWD", newDir.c_str(), 1);
    }

    freeTokens(tokens);
    lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
}

void cd(const std::vector<char*>& tokens, int& lastStatus)
{
    bool resolveSymlink{false};
    unsigned int dirIndex{0};

    for (unsigned int i = 1; i < tokens.size(); i++)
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
            std::cerr << std::format("nsh: cd: '{}' is not a valid flag\n", tokens[i]);
        }
        else
        {
            if (dirIndex == 0)
            {
                dirIndex = i;
                continue;
            }
            else
            {
                std::cerr << std::format("nsh: cd: cannot pass more than one directory\n", tokens[i]);
            }
        }

        freeTokens(tokens);

        lastStatus = EXIT_SHELL_MISUSE;
        return;
    }

    if (dirIndex == 0)
    {
        const char* const homeEV{std::getenv("HOME")};

        if (homeEV == nullptr || homeEV[0] == '\0')
        {
            errno = ERROR_CODE_OK;

            const uid_t uid{getuid()};
            const passwd* const passwd{getpwuid(uid)};

            if (passwd == nullptr)
            {
                if (errno != ERROR_CODE_OK)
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
                setCurrentDir(tokens, lastStatus, passwd->pw_dir, resolveSymlink);
            }
        }
        else
        {
            setCurrentDir(tokens, lastStatus, homeEV, resolveSymlink);
        }
    }
    else
    {
        setCurrentDir(tokens, lastStatus, tokens[dirIndex], resolveSymlink);
    }
}
