#include <string>
#include <vector>

/**
 * @brief Splits a space-separated string into mutliple tokens.
 *
 * Does nothing if str is empty.
 *
 * @param str The string to split.
 * @param tokens The vector to put the tokens into. Should be empty.
 */
void split(const std::string& str, std::vector<char*>& tokens);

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
