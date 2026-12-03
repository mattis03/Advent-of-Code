#include "../AoCpp.hpp"

int main()
{
    aoc::grid<char> grid = aoc::grid_from_input();

    int square_max_size = grid.width();

    // --- Part 1 ---

    for (int s = 1; s <= square_max_size; s++)
    {
        for (std::size_t x = 0; x < grid.width() - s; x++)
        for (std::size_t y = 0; y < grid.height() - s; y++)
        {
            aoc::point tl(x, y);
            aoc::point tr(x + s, y);
            aoc::point bl(x, y + s);
            aoc::point br(x + s, y + s);

            if (grid.at(tl) == '#' &&
                grid.at(tr) == '#' &&
                grid.at(bl) == '#' &&
                grid.at(br) == '#')
            {
                aoc::answer_part_1++;
            }
        }
    }

    // --- Part 2 ---

    for (int s = 1; s <= square_max_size; s++)
    {
        for (std::size_t x = 0; x < grid.width() - s; x++)
        for (std::size_t y = 0; y < grid.height() - s; y++)
        {
            aoc::point tl(x, y);
            aoc::point tr(x + s, y);
            aoc::point bl(x, y + s);
            aoc::point br(x + s, y + s);

            for (int i = 0; i < s; i++)
            {
                if (grid.at(tl) == '#' &&
                    grid.at(tr) == '#' &&
                    grid.at(bl) == '#' &&
                    grid.at(br) == '#')
                {
                    aoc::answer_part_2++;
                }

                // Rotate the square one step
                tl.x++;
                tr.y++;
                bl.y--;
                br.x--;
            }
        }
    }

    return 0;
}
