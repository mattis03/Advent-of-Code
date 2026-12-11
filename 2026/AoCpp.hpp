#pragma once

#include <vector>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <cstdint>

#include <string>
#include <string_view>

#include <fstream>
#include <iostream>
#include <iomanip>

#include <chrono>

namespace aoc
{
    std::vector<std::string> input{};

    std::int64_t answer_part_1 = 0;
    std::int64_t answer_part_2 = 0;

    std::string answerstr_part_1 = "";
    std::string answerstr_part_2 = "";

    struct point
    {
        int x = 0;
        int y = 0;

        point operator+(point p) const { return {x + p.x, y + p.y}; }
        point operator-(point p) const { return {x - p.x, y - p.y}; }
        point operator*(int i)   const { return {x * i, y * i}; }

        void operator+=(point p) { x += p.x; y += p.y; }
        void operator-=(point p) { x -= p.x; y -= p.y; }
        void operator*=(int i)   { x *= i; y *= i; }

        friend point operator*(int i, point p) { return p * i; }

        bool operator==(const point&) const = default;

        static point north() { return point{ 0, -1}; }
        static point south() { return point{ 0,  1}; }
        static point east()  { return point{ 1,  0}; }
        static point west()  { return point{-1,  0}; }
    };

    template <typename T>
    class grid
    {
    public:
        grid(std::size_t width, std::size_t height)
            : m_width(width)
            , m_height(height)
            , m_data(width * height, T{})
        {}

        std::size_t width()  const { return m_width;  }
        std::size_t height() const { return m_height; }

              T& at(std::size_t x, std::size_t y)       { return m_data.at(x + y * m_width); }
        const T& at(std::size_t x, std::size_t y) const { return m_data.at(x + y * m_width); }

              T& at(aoc::point p)       { return (*this).at(p.x, p.y); }
        const T& at(aoc::point p) const { return (*this).at(p.x, p.y); }

    private:
        std::size_t m_width;
        std::size_t m_height;
        std::vector<T> m_data;
    };

    grid<char> grid_from_input(std::size_t start = 0,
                               std::size_t stop  = aoc::input.size(),
                               std::size_t width = aoc::input[0].size())
    {
        if (stop <= start || width == 0)
            return grid<char>(0, 0);

        std::size_t height = stop - start;
        grid<char> grid(width, height);

        for (std::size_t y = 0; y < height; y++)
            for (std::size_t x = 0; x < width; x++)
                grid.at(x, y) = input[start + y][x];

        return grid;
    }

    std::ostream& operator<<(std::ostream& out, const aoc::grid<char>& grid)
    {
        for (std::size_t y = 0; y < grid.height(); y++)
        {
            for (std::size_t x = 0; x < grid.width(); x++)
                out << grid.at(x, y);

            if (y < grid.height() - 1)
                out << "\n";
        }
        return out;
    }

    void progress_bar(int percentage)
    {
        percentage = std::clamp(percentage, 0, 100);
        std::string out("\r[");

        for (int i = 0; i < percentage / 2; i++)
            out.append("=");

        for (int i = 0; i < 50 - (percentage / 2); i++)
            out.append(" ");

        std::cout << out << "] " << percentage << "%" << std::flush;

        if (percentage == 100)
            std::cout << "\n";
    }
}

template <>
struct std::hash<aoc::point>
{
    std::size_t operator()(aoc::point p) const
    {
        std::uint64_t x = static_cast<std::uint32_t>(p.x);
        std::uint64_t y = static_cast<std::uint32_t>(p.y);
        return (x << 32) | y;
    }
};

namespace str
{
    std::string_view trim(std::string_view s)
    {
        std::size_t start = s.find_first_not_of(' ');

        if (start == std::string::npos)
            return {};

        std::size_t end = s.find_last_not_of(' ');

        return s.substr(start, end + 1 - start);
    }

    std::vector<std::string_view> split(std::string_view s, std::string_view delimiters = " ")
    {
        std::vector<std::string_view> substrings;

        while (true)
        {
            std::size_t start = s.find_first_not_of(delimiters);
            std::size_t end   = s.find_first_of(delimiters, start);

            if (start == std::string::npos)
                return substrings;

            std::size_t length = end == std::string::npos
                ? s.length() - start
                : end - start;

            substrings.push_back(s.substr(start, length));

            s.remove_prefix(start + length);
        }
    }

    std::pair<std::string_view, std::string_view> split_at(std::string_view s, std::size_t i)
    {
        return std::pair<std::string_view, std::string_view>(
            s.substr(0, i),
            s.substr(i, s.length() - i)
        );
    }

    std::vector<std::int64_t> extract_numbers(std::string_view s)
    {        
        std::vector<std::int64_t> numbers;
        
        while (true)
        {
            std::size_t start = s.find_first_of("0123456789");
            std::size_t end   = s.find_first_not_of("0123456789", start);
            
            if (start == std::string::npos)
                return numbers;
           
            if (start > 0 && s.at(start - 1) == '-')
                start--;

            std::size_t length = end == std::string::npos
                ? s.length() - start
                : end - start;
            
            std::int64_t number;
            std::from_chars(s.begin() + start, s.begin() + end, number);
            numbers.push_back(number);
            
            s.remove_prefix(start + length);
        }
    }

    std::size_t count(std::string_view s, std::string_view pattern)
    {
        if (pattern.length() == 0)
            return 0;

        std::size_t count = 0;

        while (true)
        {
            std::size_t pattern_start = s.find(pattern);

            if (pattern_start == std::string::npos)
                return count;

            count++;
            
            s.remove_prefix(pattern_start + pattern.length());
        }
    }
}

namespace 
{
    struct A
    {
        std::chrono::steady_clock::time_point start_time;

        A() // This executes before main()
        {
            start_time = std::chrono::steady_clock::now();

            std::ifstream file("input.txt");

            if (!file.is_open())
                file.open("../input.txt");

            if (!file.is_open())
                file.open("../../input.txt");

            if (!file.is_open())
            {
                std::cerr << "Failed to open \"input.txt\"\n";
                exit(1);
            }

            std::string line;
            while (std::getline(file, line))
                aoc::input.push_back(line);
        }

        ~A() // This executes after main()
        {
            std::chrono::steady_clock::time_point stop_time = std::chrono::steady_clock::now();
            double seconds = std::chrono::duration<double>(stop_time - start_time).count();

            std::cout << ":::::::::::::::::::::\n";

            if (!aoc::answerstr_part_1.empty())
                std::cout << "* Part 1: " << aoc::answerstr_part_1 << "\n";

            else if (aoc::answer_part_1 != 0)
                std::cout << "* Part 1: " << aoc::answer_part_1 << "\n";

            if (!aoc::answerstr_part_2.empty())
                std::cout << "* Part 2: " << aoc::answerstr_part_2 << "\n";

            else if (aoc::answer_part_2 != 0)
                std::cout << "* Part 2: " << aoc::answer_part_2 << "\n";

            std::cout << ":::::::::::::::::::::\n";
            std::cout << "Program execution took " << std::setprecision(3);
            
            if (seconds < 1.0e-6)
                std::cout << seconds * 1e9 << "ns\n";

            else if (seconds < 1.0e-3)
                std::cout << seconds * 1e6 << "µs\n";

            else if (seconds < 1.0)
                std::cout << seconds * 1e3 << "ms\n";

            else
                std::cout << seconds << "s\n";
        }
    } a;
}
