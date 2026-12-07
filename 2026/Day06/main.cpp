#include "../AoCpp.hpp"

#include <cassert>
#include <functional>

std::unordered_map<int, std::unordered_set<int>> connection_map;

std::unordered_map<int, aoc::point> anchor_points = {
    {1, aoc::point(47, 30)},
    {2, aoc::point(29, 59)},
    {3, aoc::point(56, 35)}
};

bool is_edge(int id)
{
    std::size_t num_connections = connection_map[id].size();
    return num_connections < 4;
}

int manhattan_distance(int start_id, std::function<bool(int)> find_condition)
{
    std::unordered_set<int> visited = { start_id };
    std::vector<int>        queue   = { start_id };

    int distance = 0;

    while (!queue.empty())
    {
        int layer_size = queue.size();

        for (int i = 0; i < layer_size; i++)
        {
            int id = queue.front();
            queue.erase(queue.begin());
    
            if (find_condition(id))
                return distance;
    
            for (int neighbor : connection_map[id])
            {
                if (!visited.contains(neighbor))
                {
                    visited.insert(neighbor);
                    queue.push_back(neighbor);
                }
            }
        }
        
        distance++;
    }

    assert(false);
}

std::unordered_set<aoc::point> manhattan_perimeter(aoc::point p, int radius)
{
    std::unordered_set<aoc::point> points;

    for (int i = 0; i <= radius; i++)
    {
        int dx = i;
        int dy = radius - i;

        points.insert(p + aoc::point( dx,  dy));
        points.insert(p + aoc::point( dx, -dy));
        points.insert(p + aoc::point(-dx,  dy));
        points.insert(p + aoc::point(-dx, -dy));
    }
    
    return points;
}

std::unordered_set<aoc::point> intersection(std::unordered_set<aoc::point>& a, std::unordered_set<aoc::point>& b)
{
    std::unordered_set<aoc::point> new_set;
    for (aoc::point p : a)
        if (b.contains(p))
            new_set.insert(p);
    return new_set;
}

bool try_add_anchor_point(int id)
{
    aoc::point ap1 = anchor_points[1];
    int radius = manhattan_distance(id, [](int id) { return id == 1; });

    std::unordered_set<aoc::point> possible_points = manhattan_perimeter(ap1, radius);

    for (auto [a_id, a_point] : anchor_points)
    {
        radius = manhattan_distance(id, [=](int id) { return id == a_id; });
        std::unordered_set<aoc::point> perimeter = manhattan_perimeter(a_point, radius);
        possible_points = intersection(possible_points, perimeter);

        if (possible_points.size() == 1)
        {
            anchor_points.insert({id, *possible_points.begin()});
            return true;
        }
    }

    return false;
}

int main()
{
    for (std::string_view line : aoc::input)
    {
        std::vector<std::string_view> parts = str::split(line, "-");

        int id = std::stoi(std::string(parts[0]));
        std::vector<std::int64_t> connections = str::extract_numbers(parts[1]);

        connection_map[id].insert(connections.begin(), connections.end());
    }

    for (auto [id, connections] : connection_map)
        for (int neighbor : connections)
            connection_map[neighbor].insert(id);

    // --- Part 1 ---
    
    for (auto [id, connections] : connection_map)
    {
        if (connections.size() != 4)
            continue;

        std::unordered_set<int> distances;
        for (int neighbor : connections)
            distances.insert(manhattan_distance(neighbor, is_edge));

        if (distances.size() == 1)
        {
            aoc::answer_part_1 = id;
            break;
        }
    }
    
    // --- Part 2 ---

    std::unordered_set<int> unknown_ids;
    for (auto [id, connections] : connection_map)
        if (id > 3)
            unknown_ids.insert(id);

    bool found_2026 = false;

    while (!found_2026)
    {
        for (int id : unknown_ids)
        {
            if (!try_add_anchor_point(id))
                continue;

            if (try_add_anchor_point(2026))
            {
                found_2026 = true;
                aoc::point p2026 = anchor_points[2026];
                aoc::answerstr_part_2 = std::format("{},{}", p2026.x, p2026.y);
            }

            unknown_ids.erase(id);
            break;
        }
    }

    return 0;
}
