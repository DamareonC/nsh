#include "util.hpp"

#include <cstring>

constexpr int FLAG_MIN_LENGTH{2};

void freeTokens(const std::vector<char*>& tokens)
{
    for (const char* const token : tokens)
    {
        delete[] token;
    }
}

void splitFlags(std::vector<char*>& tokens)
{
    for (unsigned int i{1}; i < tokens.size(); i++) // i = 0 would be the command to run
    {
        const std::string token{tokens[i]};

        if (std::strlen(tokens[i]) > FLAG_MIN_LENGTH && token[0] == '-' && token[1] != '-')
        {
            delete[] tokens[i];
            tokens.erase(tokens.cbegin() + i);

            for (std::string::size_type flag{token.size()}; flag > 1; flag--) // flag > 1 since 0 would be the - character
            {
                tokens.insert(tokens.cbegin() + i, new char[FLAG_MIN_LENGTH + 1]{});

                tokens[i][0] = '-';
                tokens[i][1] = token[flag - 1];
            }
        }
    }
}

void splitInput(const std::string_view input, std::vector<char*>& tokens)
{
    std::string_view::size_type start{0};

    while (start < input.size())
    {
        start = input.find_first_not_of(' ', start);

        if (start == std::string::npos)
        {
            break;
        }

        std::string_view::size_type end{input.find_first_of(' ', start)};

        if (end == std::string::npos)
        {
            end = input.size();
        }

        const std::string_view::size_type length{end - start};

        tokens.emplace_back(new char[length + 1]{});
        input.copy(tokens.back(), length, start);

        start = end;
    }
}

void trim(std::string& str)
{
    const char* const whitespace{" \t\n\r\f\v"};

    str.erase(str.find_last_not_of(whitespace) + 1); // Remove trailing, done first for efficieny
    str.erase(0, str.find_first_not_of(whitespace)); // Remove leading
}
