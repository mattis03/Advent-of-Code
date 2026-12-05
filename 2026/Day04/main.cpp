#include "../AoCpp.hpp"

int powi(int a, int exp)
{
    if (exp == 0)
        return 1;

    int res = a;
    for (int i = 0; i < exp - 1; i++)
        res *= a;
    return res;
}

std::vector<std::string> permute(std::string_view barcode)
{
    if (barcode.find_first_of('?') == std::string_view::npos)
    {
        std::vector<std::string> v;
        v.emplace_back(barcode);
        return v;
    }

    std::unordered_set<char> unique_colors;
    std::vector<int> illegible_indices;

    for (int i = 0; i < barcode.length(); i++)
    {
        if (barcode[i] == '?')
            illegible_indices.push_back(i);
        else
            unique_colors.insert(barcode[i]);
    }

    std::string colors = "";
    for (char c : unique_colors)
        colors += c;

    int num_permutations = powi(unique_colors.size(), illegible_indices.size());

    std::vector<std::string> permutations;

    for (int i = 0; i < num_permutations; i++)
    {
        std::string permutation(barcode);

        for (int j = 0; j < illegible_indices.size(); j++)
        {
            int index = illegible_indices[j];
            int color_index = (i / powi(colors.length(), j)) % colors.length();
            permutation[index] = colors[color_index];
        }

        permutations.push_back(permutation);
    }

    return permutations;
}

int shortest_pattern(std::string_view repaired_barcode)
{
    for (int i = 1; i < repaired_barcode.length(); i++)
    {
        std::string_view pattern = repaired_barcode.substr(0, i);
        
        bool match = true;
        for (int start = 0; start < repaired_barcode.length(); start+=pattern.length())
        {
            for (int j = 0; j < pattern.length(); j++)
            {
                if (start + j >= repaired_barcode.length())
                    break;

                if (repaired_barcode[start + j] != pattern[j])
                {
                    match = false;
                    break;
                }

            }
            if (!match)
                break;
        }

        if (match)
            return i;
    }

    return repaired_barcode.length();
}

int main()
{
    for (std::string_view barcode : aoc::input)
    {
        bool completely_illegible = std::count_if(barcode.begin(), barcode.end(), [](char c){ return c != '?'; }) == 0;
        if (completely_illegible)
        {
            aoc::answer_part_1++;
            continue;
        }

        std::vector<std::string> permutations = permute(barcode);

        int min = shortest_pattern(permutations[0]);

        for (const std::string& repaired_barcode : permutations)
        {
            int shortest = shortest_pattern(repaired_barcode);
            min = std::min(min, shortest);
        }

        aoc::answer_part_1 += min;
    }

    return 0;
}
