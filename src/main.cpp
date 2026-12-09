#include "util.hpp"

#include <cstring>
#include <filesystem>
#include <format>
#include <iostream>

#include <pwd.h>
#include <sys/wait.h>

namespace fs = std::filesystem;

constexpr int INITIAL_TOKENS_CAPACITY{10};
constexpr int EXIT_SHELL_MISUSE{2};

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

        if (std::strcmp(tokens[0], "cd") == 0)
        {
            if (tokens.size() == 1)
            {
                errno = 0;

                const uid_t uid{getuid()};
                const passwd* const passwd{getpwuid(uid)};

                if (!passwd)
                {
                    if (errno != 0)
                    {
                        std::cerr << std::format("cd: error reading pwuid for uid {}: {}\n", uid, std::strerror(errno));
                    }
                    else
                    {
                        std::cerr << std::format("cd: found no matching pwuid for uid {}\n", uid);
                    }

                    freeTokens(tokens);

                    lastStatus = EXIT_FAILURE;
                    continue;
                }
                else
                {
                    const fs::path homeDir{passwd->pw_dir};
                    std::error_code errorCode{};

                    fs::current_path(homeDir, errorCode);

                    if (errorCode.value())
                    {
                        std::cerr << std::format("cd: error changing directory to {}: {}\n", passwd->pw_dir, errorCode.message());
                    }

                    freeTokens(tokens);

                    lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
                    continue;
                }
            }
            else if (tokens.size() == 2)
            {
                const fs::path cwd{tokens[1]};
                std::error_code errorCode{};

                fs::current_path(cwd, errorCode);

                if (errorCode.value())
                {
                    std::cerr << std::format("cd: error changing directory to {}: {}\n", tokens[1], errorCode.message());
                }

                freeTokens(tokens);

                lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
                continue;
            }
        }

        if (std::strcmp(tokens[0], "exit") == 0)
        {
            if (tokens.size() == 1)
            {
                freeTokens(tokens);
                return lastStatus;
            }

            if (tokens.size() == 2)
            {
                int status{};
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

        if (std::strcmp(tokens[0], "pwd") == 0)
        {
            std::error_code errorCode{};

            if (const fs::path pwd{fs::current_path(errorCode)}; errorCode.value())
            {
                std::cerr << std::format("pwd: error reading current working directory: {}\n", errorCode.message());
            }
            else
            {
                std::cout << pwd.c_str() << "\n"; // Using c_str() since the implicit string conversion includes quotes
            }

            freeTokens(tokens);

            lastStatus = errorCode ? EXIT_FAILURE : EXIT_SUCCESS;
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
            execvp(tokens[0], tokens.data());
            std::cerr << std::format("Error running program {}: {}\n", tokens[0], std::strerror(errno));
            _exit(EXIT_FAILURE);
        }
        else
        {
            int status{};

            if (const pid_t cpid{waitpid(pid, &status, 0)}; cpid == -1)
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
