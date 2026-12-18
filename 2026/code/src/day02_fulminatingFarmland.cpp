#include <days.h>

struct Range 
{
    std::size_t start, end;
};

uint64_t adventDay02P12026(std::ifstream& input)
{
    uint64_t score = 0;
    
    const std::array<int, 256> pattern = [] {
        std::array<int, 256> positions;
        positions.fill(-1);

        positions['r'] = 0;
        positions['o'] = 1;
        positions['y'] = 2;
        positions['g'] = 3;
        positions['b'] = 4;
        positions['v'] = 5;

        return positions;
    }();

    std::vector<std::string> colors = parseInput(input,'\n');
    std::string colorsInput = "r" + colors[0];

    for (size_t i = 1; i < colorsInput.size(); ++i)
    {
        int pos1 = pattern[(colorsInput[i - 1])];
        int pos2 = pattern[(colorsInput[i])];

        if (pos1 == -1 || pos2 == -1)
            return -1;

        int distance = pos2 - pos1;

        if (distance <= 0) distance += 6;

        score += distance;
    }

    return score;
}

uint64_t adventDay02P22026(std::ifstream& input)
{
    uint64_t score = 0;

    const std::array<int, 256> pattern = [] {
        std::array<int, 256> positions;
        positions.fill(-1);

        positions['r'] = 0;
        positions['o'] = 1;
        positions['y'] = 2;
        positions['g'] = 3;
        positions['b'] = 4;
        positions['v'] = 5;

        return positions;
    }();

    std::vector<std::string> colors = parseInput(input, '\n');
    std::string colorsInput = colors[0];

    std::map<char, int> repeat;

    for (size_t i = 0; i < colorsInput.size(); ++i)
    {
        repeat[colorsInput[i]]++;
    }

    std::string order = "roygbv";
    int current = 0;

    score += repeat[order[current]] * 6;

    while(!order.empty())
    {
        int distance = 0;
        int op = (current == 0) ? order.size() - 1 : order.size() - 2;

        if (repeat.find(order[op]) != repeat.end())
        {
            int pos1 = pattern[order[current]];
            int pos2 = pattern[order[op]];

            distance = pos2 - pos1;
            if (distance <= 0) distance += 6;

            order.erase(current, 1);
            current = (op == 0) ? 0 : order.size() - 1;
            score += distance + (repeat[order[current]] - 1) * 6;
        }
        else {
            order.erase((op == 0) ? 0 : op, 1);
            current = order.size() - 1;
        }
           
    }

    return score;
}

// Low 5828