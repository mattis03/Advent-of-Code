#include "../AoCpp.hpp"

enum Instruction {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE
};

int pow(int a, int b)
{
    if (a == 0)
        return 1;
    int res = 1;
    for (int i = 0; i < b; i++)
        res *= a;
    return res;
}

struct button {
    Instruction instruction;
    int operand_1;
    int operand_2;

    int push(int x)
    {
        std::string s = std::to_string(x);
        int res = 0;
        int n = 0;

        switch (instruction)
        {
        case APPEND:
            return x * 10 + operand_1;
        case MULTIPLY:
            return x * operand_1;
        case DIVIDE:
            return x / operand_1;
        case REPLACE:
            while (s.find(operand_1 + '0') != std::string::npos)
                s[s.find(operand_1 + '0')] = operand_2 + '0';
            return std::stoi(s);
        case OCTAL:
            while (x > 0)
            {
                res += (x % 8) * pow(10, n);
                x /= 8;
                n++;
            }
            return res;

        case BACKSPACE:
            return x / 10;
        };

        return 0;
    }
};

std::vector<button> buttons;

std::vector<std::vector<button>> permute(int n)
{
    std::vector<std::vector<button>> permutations;

    for (int i = 0; i < pow(buttons.size(), n); i++)
    {
        std::vector<button> permutation;
        for (int j = 0; j < n; j++)
        {
            int index = (i / pow(buttons.size(), j)) % buttons.size();
            permutation.push_back(buttons[index]);
        }

        permutations.push_back(permutation);
    }

    return permutations;
}

std::set<int> numbers;

void dfs(int number)
{
    for (button b : buttons)
    {
        int next_number = b.push(number);

        if (next_number > 9999)
            continue;

        if (numbers.contains(next_number))
            continue;

        numbers.insert(next_number);

        dfs(next_number);
    }
}

int main()
{
    for (std::string_view s : str::split(aoc::input[0]))
    {
        button b;
        if (s.length() == 3)
        {
            b.instruction = APPEND;
            b.operand_1 = s[1] - '0';
        }
        else if (s.find('*') != std::string::npos)
        {
            b.instruction = MULTIPLY;
            b.operand_1 = s[2] - '0';
        }
        else if (s.find('/') != std::string::npos)
        {
            b.instruction = DIVIDE;
            b.operand_1 = s[2] - '0';
        }
        else if (s.find("->") != std::string::npos)
        {
            b.instruction = REPLACE;
            b.operand_1 = s[1] - '0';
            b.operand_2 = s[4] - '0';
        }
        else if (s.find("oct") != std::string::npos)
        {
            b.instruction = OCTAL;
        }
        else
        {
            b.instruction = BACKSPACE;
        }

        buttons.push_back(b);
    }



    for (std::vector<button> b : permute(3))
    {
        int number = 0;
        number = b[0].push(number);
        number = b[1].push(number);
        number = b[2].push(number);
        numbers.insert(number);
    }
    for (std::vector<button> b : permute(2))
    {
        int number = 0;
        number = b[0].push(number);
        number = b[1].push(number);
        numbers.insert(number);
    }
    for (std::vector<button> b : permute(1))
    {
        int number = 0;
        number = b[0].push(number);
        numbers.insert(number);
    }

    for (int i : numbers)
        aoc::answer_part_1 += i;

    numbers.clear();
    dfs(0);

    for (int i : numbers)
        aoc::answer_part_2 += i;
    

    return 0;
}
