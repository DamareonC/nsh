#include <string>
#include <vector>

/**
 * @brief Splits the space-separated input into mutliple tokens.
 *
 * Does nothing if input is empty.
 *
 * @param input The string to split.
 * @param tokens The vector to put the tokens into. Should be empty.
 */
void splitInput(const std::string& input, std::vector<char*>& tokens);

/**
 * @brief Removes the leading and trailing whitespace of a string.
 *
 * @param str The string to trim.
 */
void trim(std::string& str);

/**
 * @brief Frees all the char* elements in the tokens vector.
 *
 * No need to clear the vector, since this function is called before the next iteration of the loop.
 *
 * @param tokens The vector to free the char* elements of.
 */
void freeTokens(const std::vector<char*>& tokens);

/**
 * @brief Splits combined flags into separate flags.
 *
 * For example, if -LP is passed in, this function splits it into -L -P.
 *
 * @param tokens The vector of tokens with flags to split.
*/
void splitFlags(std::vector<char*>& tokens);
