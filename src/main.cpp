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
                        continue;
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
                        continue;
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
                    continue;
                }
            }
            else if (tokens.size() == 2)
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
            bool resolveSymlink{false};
            lastStatus = EXIT_SUCCESS;

            for (int i = 1; i < tokens.size(); i++)
            {
                if (std::strcmp(tokens[i], "-L") == 0)
                {
                    resolveSymlink = false;
                }
                else if (std::strcmp(tokens[i], "-P") == 0)
                {
                    resolveSymlink = true;
                }
                else
                {
                    std::cerr << std::format("nsh: pwd: '{}' is not a valid flag\n", tokens[i]);
                    freeTokens(tokens);

                    lastStatus = EXIT_SHELL_MISUSE;
                    break;
                }
            }

            if (lastStatus == EXIT_SHELL_MISUSE)
            {
                continue;
            }

            std::error_code errorCode{};
            const fs::path currentPath{fs::current_path(errorCode)};

            if (errorCode.value() != 0)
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
                        continue;
                    }
                    else if (errorCode.value() != 0)
                    {
                        std::cerr << std::format("nsh: pwd: error reading current working directory: {}\n", errorCode.message());
                        freeTokens(tokens);

                        lastStatus = EXIT_FAILURE;
                        continue;
                    }
                }

                std::cout << currentPath.c_str() << "\n"; // Using c_str() since the implicit string conversion includes quotes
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
