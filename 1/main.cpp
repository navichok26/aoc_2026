#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <cstdint>
#include <tuple>
#include <limits>

int main() 
{
    std::ifstream file("input.txt");

    std::string line;
    uint32_t num = 0;
    std::array<uint32_t, 1000> numbers_count = {0};
    while (std::getline(file, line)) 
    {
        num = std::stoi(line);
        std::cout << "Read number: " << num << std::endl;
        numbers_count[num]++;
    }

    std::array<std::tuple<uint32_t, uint32_t>, 3> top_numbers = {
        std::make_tuple(0, std::numeric_limits<uint32_t>::max()),
        std::make_tuple(0, std::numeric_limits<uint32_t>::max()),
        std::make_tuple(0, std::numeric_limits<uint32_t>::max())
    };
    for (size_t i = 0; i < 1000; ++i) 
    {
        if (numbers_count[i] == 0) 
        {
            continue;
        }
        const auto current = std::make_tuple(
            static_cast<uint32_t>(i), numbers_count[i]
        );

        if (numbers_count[i] < std::get<1>(top_numbers[0]))
        {
            top_numbers[2] = top_numbers[1];
            top_numbers[1] = top_numbers[0];
            top_numbers[0] = current;
        }
        else if (numbers_count[i] < std::get<1>(top_numbers[1]))
        {
            top_numbers[2] = top_numbers[1];
            top_numbers[1] = current;
        }
        else if (numbers_count[i] < std::get<1>(top_numbers[2]))
        {
            top_numbers[2] = current;
        }

    }
    std::cout << "Top 3 numbers: " << std::get<0>(top_numbers[0]) << ", " << std::get<0>(top_numbers[1]) << ", " << std::get<0>(top_numbers[2]) << std::endl;
    std::cout << "Result: " << std::get<0>(top_numbers[0]) * std::get<0>(top_numbers[1]) * std::get<0>(top_numbers[2]) << std::endl;
    return EXIT_SUCCESS;
}