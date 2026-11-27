#include "util.hpp"

#include <cstring>
#include <format>
#include <iostream>
#include <sys/wait.h>

#define INITIAL_TOKENS_CAPACITY 10
#define EXIT_SHELL_MISUSE 2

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
        split(input, tokens);

        if (std::strcmp(tokens[0], "exit") == 0)
        {
            if (tokens.size() == 1)
            {
                freeTokens(tokens);
                return lastStatus;
            }

            if (tokens.size() == 2)
            {
                int status;
                const std::string_view arg{tokens[1]};
                const auto [ptr, errorCode]{std::from_chars(arg.data(), arg.data() + arg.size(), status)};

                if (errorCode == std::errc())
                {
                    freeTokens(tokens);
                    return status;
                }
                else if (errorCode == std::errc::invalid_argument)
                {
                    std::cerr << std::format("exit: '{}' is not a valid integer\n", tokens[1]);
                }
                else if (errorCode == std::errc::result_out_of_range)
                {
                    std::cerr << std::format("exit: '{}' is out of range\n", tokens[1]);
                }
                else
                {
                    std::cerr << "exit: an error has occured\n";
                }
            }
            else
            {
                std::cerr << "exit: too many arguments\n";
            }

            freeTokens(tokens);

            lastStatus = EXIT_SHELL_MISUSE;
            continue;
        }

        if (std::strcmp(tokens[0], "false") == 0)
        {
            freeTokens(tokens);

            lastStatus = EXIT_FAILURE;
            continue;
        }

        if (std::strcmp(tokens[0], "true") == 0)
        {
            freeTokens(tokens);

            lastStatus = EXIT_SUCCESS;
            continue;
        }

        const pid_t pid{fork()};

        if (pid == -1)
        {
            std::perror("Error creating new process");
        }
        else if (pid == 0)
        {
            const int status{execvp(tokens[0], tokens.data())};

            std::fprintf(stderr, "Error running program %s: %s\n", tokens[0], std::strerror(errno));
            _exit(EXIT_FAILURE);
        }
        else
        {
            int status;
            const pid_t cpid{waitpid(pid, &status, 0)};

            if (cpid == -1)
            {
                std::perror("Error waiting for child process");
            }

            if (WIFEXITED(status))
            {
                lastStatus = WEXITSTATUS(status);
            }

            freeTokens(tokens);
        }
    }
}
