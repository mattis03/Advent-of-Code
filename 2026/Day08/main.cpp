#include "../AoCpp.hpp"

#include <cmath>

std::string seed = aoc::input[0].substr(aoc::input[0].find(' ') + 1);
std::size_t password_start = str::extract_numbers(aoc::input[1])[0];
std::size_t password_length = str::extract_numbers(aoc::input[2])[0];

std::size_t triangular_number(std::size_t n)
{
    return (n * (n + 1)) / 2;
}

std::size_t triangular_root(std::size_t n)
{
    return static_cast<std::size_t>(std::floor(std::sqrt(8 * n + 1) - 1) / 2);
}

char char_at(std::size_t i)
{
    if (i < seed.length())
        return seed[i];

    std::size_t append_index = i - seed.length();

    std::size_t window_start = triangular_root(append_index);
    std::size_t block_start = triangular_number(window_start);
    std::size_t index_in_block = append_index - block_start;

    std::size_t window_end = 2 * window_start;

    return char_at(window_end - index_in_block);
}

int main()
{
    for (std::size_t i = 0; i < password_length; i++)
        aoc::answerstr_part_1 += char_at(password_start - 1 + i);

    password_start += 100000000000000;

    for (std::size_t i = 0; i < password_length; i++)
        aoc::answerstr_part_2 += char_at(password_start - 1 + i);

    return 0;
}