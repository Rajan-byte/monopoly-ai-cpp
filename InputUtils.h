
#ifndef INPUTUTILS_H
#define INPUTUTILS_H

#include <string>
#include <cctype>

inline std::string trimInput(const std::string& input)
{
    size_t start = input.find_first_not_of(" \t\r\n");

    if (start == std::string::npos)
    {
        return "";
    }

    size_t end = input.find_last_not_of(" \t\r\n");

    return input.substr(start, end - start + 1);
}

inline std::string normalizeInput(std::string input)
{
    input = trimInput(input);

    for (char& character : input)
    {
        character = static_cast<char>(
            std::toupper(
                static_cast<unsigned char>(character)));
    }

    return input;
}

#endif
