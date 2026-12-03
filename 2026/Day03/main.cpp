#include "../AoCpp.hpp"

int main()
{
    aoc::grid<char> grid = aoc::grid_from_input();

    int square_max_size = grid.width();

    int num_squares = 0;

    for (int s = square_max_size; s >= 1; s--)
    {
        for (std::size_t x = 0; x < grid.width() - s; x++)
        {
            for (std::size_t y = 0; y < grid.height() - s; y++)
            {
                aoc::point tl(x, y);
                aoc::point tr(x + s, y);
                aoc::point bl(x, y + s);
                aoc::point br(x + s, y + s);

                if (grid.at(tl.x, tl.y) == '#' &&
                    grid.at(tr.x, tr.y) == '#' &&
                    grid.at(bl.x, bl.y) == '#' &&
                    grid.at(br.x, br.y) == '#')
                    num_squares++;
            }
        }
    }

    aoc::answer_part_1 = num_squares;



    num_squares = 0;

    for (int s = square_max_size; s >= 1; s--)
    {
        for (std::size_t x = 0; x < grid.width() - s; x++)
        {
            for (std::size_t y = 0; y < grid.height() - s; y++)
            {
                aoc::point tl(x, y);
                aoc::point tr(x + s, y);
                aoc::point bl(x, y + s);
                aoc::point br(x + s, y + s);

                for (int i = 0; i < s; i++)
                {
                    if (grid.at(tl.x, tl.y) == '#' &&
                        grid.at(tr.x, tr.y) == '#' &&
                        grid.at(bl.x, bl.y) == '#' &&
                        grid.at(br.x, br.y) == '#')
                        num_squares++;

                    tl.x++;
                    tr.y++;
                    bl.y--;
                    br.x--;
                }
            }
        }
    }

    aoc::answer_part_2 = num_squares;

    return 0;
}
