#include <days.h>

int cicle(int num) // 0-99 
{
  return ((num % 100) + 100) % 100;
}

uint64_t adventDay01P12026(std::ifstream& input)
{
    uint64_t score = 1;

    std::string num;
    std::map<int, int> order;

    const int TOP = 3;
    int maxCount = 0;

    while (input >> num) 
    {
        const int value = std::stoi(num);
        ++order[value];
    }

    std::vector<std::pair<int, int>> sorted(order.begin(), order.end());

    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        });

    
    for (auto i=0; i < TOP; ++i)
    {
        score *= sorted[i].first;
    }

    return score;
}

uint64_t adventDay01P22026(std::ifstream& input)
{
    uint64_t score = 1;

    std::string num;
    std::map<int, int> order;

    const int TOP = 3;
    int maxCount = 0;

    while (input >> num)
    {
        const int value = std::stoi(num);
        ++order[value];
    }

    std::vector<std::pair<int, int>> sorted(order.begin(), order.end());

    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        });


    for (auto i = 0; i < TOP; ++i)
    {
        score *= sorted[sorted.size() - 1 - i].first;
    }

    return score;
}