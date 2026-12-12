#include <vector>

constexpr inline int EXIT_SHELL_MISUSE{2};

void cd(const std::vector<char*>& tokens, int& lastStatus);
void exitBuiltin(const std::vector<char*>& tokens, int& lastStatus);
void falseBuiltin(const std::vector<char*>& tokens, int& lastStatus);
void pwd(const std::vector<char*>& tokens, int& lastStatus);
void trueBuiltin(const std::vector<char*>& tokens, int& lastStatus);
