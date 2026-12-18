#include <days.h>


uint64_t adventDay03P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> lines = parseInput(input, '\n');
    int lineX = 0;

    for (auto& line : lines)
    {
        for (size_t a = 0; a < line.size() - 1; ++a)
        {
            if (line[a] == '#')
            {
                int dist = 0;
                for (size_t b = a + 1; b < line.size(); ++b)
                {
                    dist++;
                    if (line[b] == '#' && (lineX + dist) < lines.size())
                    {
                        score += (lines[lineX + dist][a] == '#' && lines[lineX + dist][b] == '#') ? 1 : 0;
                    }
                }
            }
        }

        lineX++;
    }
   
        
    return score;
}

uint64_t adventDay03P22026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> lines = parseInput(input, '\n');

    int height = static_cast<int>(lines.size());
    int width = static_cast<int>(lines[0].size());

    std::vector<std::pair<int, int>> points;

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            if (lines[y][x] == '#')
                points.emplace_back(x, y);
        }
    }

    for (size_t i = 0; i < points.size(); ++i)
    {
        for (size_t j = i + 1; j < points.size(); ++j)
        {
            int x1 = points[i].first;
            int y1 = points[i].second;

            int x2 = points[j].first;
            int y2 = points[j].second;

            int dx = x2 - x1;
            int dy = y2 - y1;

            for (int direction : { -1, 1 })
            {
                int rx = -direction * dy;
                int ry = direction * dx;

                int x3 = x1 + rx;
                int y3 = y1 + ry;

                int x4 = x2 + rx;
                int y4 = y2 + ry;

                if (x3 < 0 || x3 >= width || y3 < 0 || y3 >= height ||
                    x4 < 0 || x4 >= width || y4 < 0 || y4 >= height)
                    continue;

                if (lines[y3][x3] == '#' && lines[y4][x4] == '#')
                    ++score;
            }
        }
    }
    
    score /= 4;

    return score;
}