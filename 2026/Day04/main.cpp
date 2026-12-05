#include "../AoCpp.hpp"

bool test_color(std::string_view barcode, int color_index, int pattern_length)
{
    if (barcode[color_index] == '?')
        return true;
    
    char color = barcode[color_index];
    int start = color_index % pattern_length;

    for (std::size_t i = start; i < barcode.length(); i += pattern_length)
        if (barcode[i] != color && barcode[i] != '?')
            return false;

    return true;
}

bool pattern_length_possible(std::string_view barcode, int pattern_length)
{
    for (std::size_t i = 0; i < barcode.length(); i++)
        if (!test_color(barcode, i, pattern_length))
            return false;

    return true;
}

int shortest_pattern(std::string_view barcode)
{
    for (std::size_t length = 1; length < barcode.length(); length++)
        if (pattern_length_possible(barcode, length))
            return length;

    return barcode.length();
}

int main()
{
    // --- Part 1 ---
    
    for (std::string_view barcode : aoc::input)
        aoc::answer_part_1 += shortest_pattern(barcode);
    
    // --- Part 2 ---

    std::string long_barcode;
    
    for (std::string_view barcode : aoc::input)
        long_barcode += barcode;

    aoc::answer_part_2 = shortest_pattern(long_barcode);

    return 0;
}
