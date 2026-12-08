#include "../AoCpp.hpp"

int main()
{
    std::unordered_map<std::string, aoc::point> locations;

    bool done = false;
    while (!done)
    {
        done = true;
        for (std::string_view line : aoc::input)
        {
            std::vector<std::int64_t> numbers = str::extract_numbers(line);
            aoc::point coordinate;
            if (numbers.size() == 2)
                coordinate = aoc::point(numbers[0], numbers[1]);
            std::vector<std::string> tokens;
            for (std::string_view s : str::split(line))
                tokens.push_back(std::string(s));

            if (!locations.contains(tokens[0]))
                done = false;
    
            if (line.find("at") != std::string_view::npos)
            {
                locations[tokens[0]] = coordinate;
            }
            else if (line.find("from") != std::string_view::npos)
            {
                if (locations.contains(tokens.back()))
                {
                    locations[tokens[0]] = locations[tokens.back()] + coordinate;
                }
            }
            else if (line.find("between") != std::string_view::npos)
            {
                if (locations.contains(tokens[3]) && locations.contains(tokens[5]))
                {
                    aoc::point p1 = locations[tokens[3]];
                    aoc::point p2 = locations[tokens[5]];
                    aoc::point p((p1.x + p2.x) / 2, (p1.y + p2.y) / 2);
                    locations[tokens[0]] = p;
                }
            }

            if (locations.contains("SHOVEL"))
            {
                done = true;
            }
        }
    }

    aoc::point p = locations["SHOVEL"];
    aoc::answerstr_part_1 = std::format("{},{}", p.x, p.y);

    return 0;
}
