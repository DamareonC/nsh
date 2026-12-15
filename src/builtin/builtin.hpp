#include <vector>

constexpr inline int ERROR_CODE_OK{0}; // Value when no error occurs
constexpr inline int EXIT_SHELL_MISUSE{2}; // Returns when the user inputs invalid arguments to builtins

/**
 * @brief Implementation of builtin `cd`.
 *
 * Changes the current working directory (cwd). If no directory is specified, cwd is set to the home folder of the user. Resolves symlinks if -P is passed.
 *
 * @param tokens The vector of tokens that contains the command and its arguments.
 * @param lastStatus The int for the last return code.
 */
void cd(const std::vector<char*>& tokens, int& lastStatus);

/**
 * @brief Implementation of builtin `exit`.
 *
 * Exits the shell, returning either `lastStatus` or the error code argument to the parent process.
 *
 * @param tokens The vector of tokens that contains the command and its arguments.
 * @param lastStatus The int for the last return code.
 */
void exitBuiltin(const std::vector<char*>& tokens, int& lastStatus);

/**
 * @brief Implementation of builtin `false`.
 *
 * Simply sets `lastStatus` to 1 (EXIT_FAILURE).
 *
 * @param tokens The vector of tokens that contains the command and its arguments.
 * @param lastStatus The int for the last return code.
 */
void falseBuiltin(const std::vector<char*>& tokens, int& lastStatus);

/**
 * @brief Implementation of builtin `pwd`.
 *
 * Displays the current working directory (cwd). Resolves symlinks if -P is supplied.
 *
 * @param tokens The vector of tokens that contains the command and its arguments.
 * @param lastStatus The int for the last return code.
 */
void pwd(const std::vector<char*>& tokens, int& lastStatus);

/**
 * @brief Implementation of builtin `true`.
 *
 * Simply sets `lastStatus` to 0 (EXIT_SUCCESS).
 *
 * @param tokens The vector of tokens that contains the command and its arguments.
 * @param lastStatus The int for the last return code.
 */
void trueBuiltin(const std::vector<char*>& tokens, int& lastStatus);
