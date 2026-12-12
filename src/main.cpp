#include "builtin/builtin.hpp"
#include "util.hpp"

#include <cstring>
#include <format>
#include <functional>
#include <iostream>

#include <pwd.h>
#include <sys/wait.h>

constexpr int INITIAL_TOKENS_CAPACITY{10};

const static std::unordered_map<std::string_view, const std::function<void(const std::vector<char*>&, int&)>> builtins{// Using std::string_view instead of const char* so unordered_map will compare the contents of strings and not the pointers
                                                                                                                       {"cd", cd},
                                                                                                                       {"exit", exitBuiltin},
                                                                                                                       {"false", falseBuiltin},
                                                                                                                       {"pwd", pwd},
                                                                                                                       {"true", trueBuiltin}
};

int main(const int argc, char* const argv[])
{
    int lastStatus{EXIT_SUCCESS};

    while (true)
    {
        std::string input{};
        std::vector<char*> tokens{};

        std::cout << "nsh> ";
        std::getline(std::cin, input);
        trim(input);

        if (input.empty())
        {
            continue;
        }

        tokens.reserve(INITIAL_TOKENS_CAPACITY);
        splitInput(input, tokens);
        splitFlags(tokens);

        if (builtins.contains(tokens[0]))
        {
            builtins.at(tokens[0])(tokens, lastStatus);
            continue;
        }

        const pid_t pid{fork()};

        if (pid == -1)
        {
            std::perror("nsh: error creating new process");
        }
        else if (pid == 0)
        {
            execvp(tokens[0], tokens.data());
            std::cerr << std::format("nsh: error running program {}: {}\n", tokens[0], std::strerror(errno));
            _exit(EXIT_FAILURE);
        }
        else
        {
            int status{};
            const pid_t cpid{waitpid(pid, &status, 0)};

            if (cpid == -1)
            {
                std::perror("nsh: error waiting for child process");
            }

            if (WIFEXITED(status))
            {
                lastStatus = WEXITSTATUS(status);
            }

            freeTokens(tokens);
        }
    }
}
