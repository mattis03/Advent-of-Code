#include "../AoCElf.hpp"

using namespace std;

int main()
{
    unordered_map<int, int> ids;

    for (string_view line : aoc::input)
    {
        int id = stoll(line.data());

        if (ids.contains(id))
            ids[id]++;
        else
            ids[id] = 1;
    }

    // Put ID-count pairs in a vector so they can be sorted
    vector<pair<int, int>> id_count;
    for (pair<int, int> e : ids)
        id_count.push_back(e);

    // Sort by number of occurences (most common ID first)
    sort(id_count.begin(), id_count.end(),
        [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.second > b.second;
        }
    );

    // Extract the ID's and store them in a new vector
    vector<int> sorted_ids;
    for (pair<int, int> e : id_count)
        sorted_ids.push_back(e.first);



    aoc::answer_part_1 = sorted_ids[0] * sorted_ids[1] * sorted_ids[2];

    int last = sorted_ids.size() - 1;
    aoc::answer_part_2 = sorted_ids[last] * sorted_ids[last - 1] * sorted_ids[last - 2];

    return 0;
}
