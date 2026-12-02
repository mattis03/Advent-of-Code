#include "../AoCpp.hpp"

int main()
{
    std::string pattern = "roygbv";
    int position = 0;

    for (char c : aoc::input[0])
    {
        if (c == pattern[position % pattern.length()])
        {
            aoc::answer_part_1++;
            position++;
        }

        while (c != pattern[position % pattern.length()])
        {
            position++;
            aoc::answer_part_1++;
        }
    }


    std::unordered_map<char, int> waypoints = {{'r', 0},
                                               {'o', 0},
                                               {'y', 0},
                                               {'g', 0},
                                               {'b', 0},
                                               {'v', 0}};

    int waypoints_remaining = 0;                                            
    for (char c : aoc::input[0])
    {
        waypoints[c]++;
        waypoints_remaining++;
    }

    position = 0;

    while (waypoints_remaining > 0)
    {
        char best_instruction = ' ';
        int best_instruction_distance = 0;

        for (char instruction : "roygbv")
        {
            if (waypoints[instruction] == 0)
                continue;

            int distance = 0;

            if (instruction == pattern[(position + distance) % pattern.length()])
                distance++;

            while (instruction != pattern[(position + distance) % pattern.length()])
                distance++;

            if (distance > best_instruction_distance)
            {
                best_instruction_distance = distance;
                best_instruction = instruction;
            }
        }

        waypoints[best_instruction]--;
        waypoints_remaining--;
        position += best_instruction_distance;

        aoc::answer_part_2 += best_instruction_distance;
    }
    

    return 0;
}
