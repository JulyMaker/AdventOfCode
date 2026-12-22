#include <days.h>

std::string parseValue(const std::string& line)
{
    auto pos = line.find(':');

    if (pos == std::string::npos)
        return "";

    return line.substr(pos + 2);
}

uint64_t adventDay08P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> in = parseInput(input,'\n');

    std::string seed = parseValue(in[0]);
    int start  = std::stoi(parseValue(in[1]));
    int length = std::stoi(parseValue(in[2]));

    const uint64_t lengthNeed = start + length;
    int N = 1;

    while (seed.size() < lengthNeed) 
    {
        int final = (N - 1) + (N - 1);
        int until = (N - 1);

        for(int i = final; i >= until; i--)
            seed += seed[i];

        N ++;
    }

    std::string password = seed.substr(start -1, length);
    std::cout << password << std::endl;

    return score;
}

char getCharacter(const std::string& seed, uint64_t pos)
{
    while (pos >= seed.size())
    {
        uint64_t realPos = pos - seed.size() + 1;

        uint64_t low = 1;
        uint64_t high = 1ULL << 33;

        while (low < high)
        {
            uint64_t mid = low + (high - low) / 2;

            // T(mid) = mid * (mid + 1) / 2
            uint64_t a = mid;
            uint64_t b = mid + 1;

            if (a % 2 == 0)
                a /= 2;
            else
                b /= 2;

            if (a > (realPos - 1) / b)
                high = mid;
            else
                low = mid + 1;
        }

        uint64_t N = low;

        uint64_t a = N - 1;
        uint64_t b = N;

        if (a % 2 == 0)
            a /= 2;
        else
            b /= 2;

        uint64_t previous = a * b;
        uint64_t offset = realPos - previous - 1;

        pos = 2 * (N - 1) - offset;
    }

    return seed[pos];
}

uint64_t adventDay08P22026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> in = parseInput(input, '\n');

    std::string seed = parseValue(in[0]);

    uint64_t start = std::stoull(parseValue(in[1]));
    uint64_t length = std::stoull(parseValue(in[2]));

    start += 100000000000000ULL;

    std::string password;
    for (uint64_t i = 0; i < length; ++i)
    {
        password += getCharacter(seed, start - 1 + i);
    }

    std::cout << password << std::endl;

    return score;
}