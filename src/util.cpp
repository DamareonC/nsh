#include "util.hpp"

void split(const std::string& str, std::vector<char*>& tokens)
{
    size_t start{};

    while (start < str.size())
    {
        start = str.find_first_not_of(' ', start);

        if (start == std::string::npos)
        {
            break;
        }

        size_t end{str.find_first_of(' ', start)};

        if (end == std::string::npos)
        {
            end = str.size();
        }

        const size_t length{end - start};
        
        tokens.emplace_back(new char[length + 1]{});
        str.copy(tokens.back(), length, start);

        start = end;
    }
}

void trim(std::string& str)
{
    const char* const whitespace{" \t\n\r\f\v"};

    str.erase(str.find_last_not_of(whitespace) + 1); // Remove trailing, done first for efficieny
    str.erase(0, str.find_first_not_of(whitespace)); // Remove leading
}

void freeTokens(const std::vector<char*>& tokens)
{
    for (const char* const token : tokens)
    {
        delete[] token;
    }
}
