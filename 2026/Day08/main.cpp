#include "../AoCpp.hpp"

int main()
{
    std::string seed = std::string(str::split(aoc::input[0])[1]);
    int password_start = str::extract_numbers(aoc::input[1])[0];
    int password_length = str::extract_numbers(aoc::input[2])[0];

    std::string password(seed);

    for (std::size_t i = 0; password.length() < password_start + password_length; i++)
        for (int j = i; j >= 0; j--)
            password += password[i + j];

    aoc::answerstr_part_1 = password.substr(password_start - 1, password_length);
    
    return 0;
}