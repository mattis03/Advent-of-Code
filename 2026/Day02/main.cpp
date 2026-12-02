#include "../AoCpp.hpp"

int main()
{
    std::string waypoints = "roygbv";
    std::string program = aoc::input[0];
    int position = 0;

    auto move_to_waypoint = [&](char target_waypoint) {
        while (waypoints[++position % waypoints.length()] != target_waypoint);
    };

    // --- Part 1 ---

    for (char target_waypoint : program)
        move_to_waypoint(target_waypoint);
    
    aoc::answer_part_1 = position;

    // --- Part 2 ---

    position = 0;
    std::unordered_map<char, int> waypoint_counts;
    for (char waypoint : waypoints)
        waypoint_counts[waypoint] = std::count(program.begin(), program.end(), waypoint);
    
    for (char target_waypoint : "rvbgyo")
        for (int i = 0; i < waypoint_counts[target_waypoint]; i++)
            move_to_waypoint(target_waypoint);
    
    aoc::answer_part_2 = position;

    return 0;
}
