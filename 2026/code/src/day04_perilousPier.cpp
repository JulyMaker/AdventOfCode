#include <days.h>

uint64_t adventDay04P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> lines = parseInput(input, '\n');

    for (const auto& barcode : lines)
    {
        const size_t n = barcode.size();
        bool valid = true;
        int result = 1;

        for (size_t period = 1; period <= n; ++period)
        {
            std::string pattern(period, '?');
            valid = true;
            result = period;

            for (size_t i = 0; i < n; ++i)
            {
                if (barcode[i] == '?') continue;

                size_t pos = i % period;

                if (pattern[pos] == '?')
                {
                    pattern[pos] = barcode[i];
                }
                else if (pattern[pos] != barcode[i])
                {
                    valid = false;
                    break;
                }
            }

            if (valid) break;
        }

        score += (valid) ? result : n;
    }

    return score;
}


uint64_t adventDay04P22026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> lines = parseInput(input, '\n');
    std::string barcode="";
    for (const auto& line : lines)
    {
        barcode += line;
    }

    const size_t n = barcode.size();
    bool valid = true;
    int result = 1;

    for (size_t period = 1; period <= n; ++period)
    {
        std::string pattern(period, '?');
        valid = true;
        result = period;

        for (size_t i = 0; i < n; ++i)
        {
            if (barcode[i] == '?') continue;

            size_t pos = i % period;

            if (pattern[pos] == '?')
            {
                pattern[pos] = barcode[i];
            }
            else if (pattern[pos] != barcode[i])
            {
                valid = false;
                break;
            }
        }

        if (valid) break;
    }

    score += (valid) ? result : n;
    
    return score;
}
