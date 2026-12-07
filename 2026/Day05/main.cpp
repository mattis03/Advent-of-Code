#include "../AoCpp.hpp"

#include <cassert>

int replace(int n, int a, int b)
{
    std::string s = std::to_string(n);
    char ca = a + '0';
    char cb = b + '0';

    for (std::size_t i = 0; i < s.length(); i++)
        if (s[i] == ca)
            s[i] = cb;

    return std::stoi(s);
}

int octal(int n)
{
    int result = 0;
    int i = 1;

    while (n > 0)
    {
        result += (n % 8) * i;
        n /= 8;
        i *= 10;
    }

    return result;
}

enum class Instruction {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE
};

struct button {
    Instruction instruction;
    int A;
    int B;

    int push(int x)
    {
        switch (instruction)
        {
        case Instruction::APPEND:    return x * 10 + A;
        case Instruction::MULTIPLY:  return x * A;
        case Instruction::DIVIDE:    return x / A;
        case Instruction::REPLACE:   return replace(x, A, B);
        case Instruction::OCTAL:     return octal(x);
        case Instruction::BACKSPACE: return x / 10;
        };

        assert(false);
    }
};

std::vector<button> buttons;
std::unordered_set<int> unique_numbers;

void dfs_part_1(int number = 0, int depth = 0)
{
    unique_numbers.insert(number);

    if (depth == 3)
        return;
        
    for (button b : buttons)
    {
        int next_number = b.push(number);
        dfs_part_1(next_number, depth + 1);
    }
}

void dfs_part_2(int number = 0)
{
    if (unique_numbers.contains(number) || number > 9999)
        return;

    unique_numbers.insert(number);

    for (button b : buttons)
    {
        int next_number = b.push(number);
        dfs_part_2(next_number);
    }
}

int main()
{
    for (std::string_view s : str::split(aoc::input[0]))
    {
        std::vector<std::int64_t> numbers = str::extract_numbers(s);

        button b;
        b.A = numbers.size() >= 1 ? numbers[0] : 0;
        b.B = numbers.size() >= 2 ? numbers[1] : 0;

        if (s.find('*') != std::string::npos)
            b.instruction = Instruction::MULTIPLY;
        else if (s.find('/') != std::string::npos)
            b.instruction = Instruction::DIVIDE;
        else if (s.find("->") != std::string::npos)
            b.instruction = Instruction::REPLACE;
        else if (s.find("oct") != std::string::npos)
            b.instruction = Instruction::OCTAL;
        else if (s.find("bksp") != std::string::npos)
            b.instruction = Instruction::BACKSPACE;
        else
            b.instruction = Instruction::APPEND;

        buttons.push_back(b);
    }

    // --- Part 1 ---

    dfs_part_1();
    for (int i : unique_numbers)
        aoc::answer_part_1 += i;

    // --- Part 2 ---

    unique_numbers.clear();
    dfs_part_2();
    for (int i : unique_numbers)
        aoc::answer_part_2 += i;

    return 0;
}
