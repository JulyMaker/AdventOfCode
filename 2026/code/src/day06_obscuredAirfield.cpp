#include <days.h>

uint64_t adventDay06P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::map<int, std::set<int>> grid;

    std::vector<std::string> in = parseInput(input, '\n');
    for (auto& line : in) {
        std::vector<std::string> connect = parseInputReg(line, R"((\d+)-(\d+(?:,\d+)*))");
        int first = std::stod(connect[1]);
        std::vector<std::string> second = splitS(connect[2], ",");

        for (int i = 0; i < second.size(); ++i)
        {
            grid[first].insert(std::stod(second[i]));
            grid[std::stod(second[i])].insert(first);
        }
    }
   
    int square = 0;
    for (const auto& [node, connections] : grid)
    {
        if (connections.size() == 2)
        {
            square = node;
            break;
        }
    }

    int current = square;
    std::vector<int> diagonal = { square };
    std::unordered_set<int> visited = { square };

    bool oppositeSquare = true;
    while (oppositeSquare) 
    {
        std::vector<int> candidates;
        for (auto& node : grid[current]) 
        {
            if (visited.count(node) == 0)
            {
                candidates.push_back(node);
                visited.insert(node);
            }
        }

        std::set<int> set1 = grid[candidates[0]];
        std::set<int> set2 = grid[candidates[1]];

        auto it = std::find_if(set1.begin(), set1.end(),
            [&](int node)
            {
                return set2.count(node) > 0 &&
                visited.count(node) == 0;
            });

        current= *it;
        visited.insert(current);
        oppositeSquare = !(grid[current].size() == 2);
        diagonal.push_back(current);
    }

    score = diagonal[diagonal.size() / 2];

    return score;
}

std::map<int, int> getDistances(const std::map<int, std::set<int>>& grid, int start)
{
    std::map<int, int> distances;
    std::queue<int> pending;

    distances[start] = 0;
    pending.push(start);

    while (!pending.empty())
    {
        int current = pending.front();
        pending.pop();

        for (int neighbor : grid.at(current))
        {
            if (distances.count(neighbor))
                continue;

            distances[neighbor] = distances[current] + 1;
            pending.push(neighbor);
        }
    }

    return distances;
}

std::pair<int, int> findCoordinates(const std::map<int, std::set<int>>& grid, int target)
{
    std::vector<int> corners;
    for (const auto& [node, connections] : grid)
    {
        if (connections.size() == 2) corners.push_back(node);
    }

    int origin = corners[0];
    auto distOrigin = getDistances(grid, origin);

    int opposite = -1;
    int maxDistance = -1;
    for (int corner : corners)
    {
        if (corner == origin) continue;

        if (distOrigin[corner] > maxDistance)
        {
            maxDistance = distOrigin[corner];
            opposite = corner;
        }
    }

    std::vector<int> adjacent;
    for (int corner : corners)
    {
        if (corner != origin && corner != opposite) adjacent.push_back(corner);
    }

    auto distX = getDistances(grid, adjacent[0]);
    auto distY = getDistances(grid, adjacent[1]);
    int width = distOrigin[adjacent[0]];
    int height = distOrigin[adjacent[1]];


    std::map<int, std::pair<int, int>> positions;
    for (const auto& [node, connections] : grid)
    {
        int d0 = distOrigin[node];
        int dx = distX[node];
        int dy = distY[node];

        int x = (d0 - dx + width) / 2;
        int y = (d0 - dy + height) / 2;

        positions[node] = { x, y };
    }

    const std::pair<int, int> p1 = { 47, 30 };
    const std::pair<int, int> p2 = { 29, 59 };
    const std::pair<int, int> p3 = { 56, 35 };
    auto transform = [](int x, int y, int sx, int sy, bool swap)
    {
        if (swap) std::swap(x, y);

        return std::pair<int, int>{ sx* x, sy* y };
    };

    std::pair<int, int> result;
    for (bool swap : { false, true })
    {
        for (int sx : { -1, 1 })
        {
            for (int sy : { -1, 1 })
            {
                auto t1 = transform( positions[1].first, positions[1].second, sx, sy, swap);
                auto t2 = transform( positions[2].first, positions[2].second, sx, sy, swap);
                auto t3 = transform( positions[3].first, positions[3].second, sx, sy, swap);

                if (t2.first - t1.first != p2.first - p1.first ||
                    t2.second - t1.second != p2.second - p1.second)
                    continue;

                if (t3.first - t1.first != p3.first - p1.first ||
                    t3.second - t1.second != p3.second - p1.second)
                    continue;

                auto pTarget = transform( positions[target].first, positions[target].second, sx, sy, swap);

                result = { p1.first + pTarget.first - t1.first, p1.second + pTarget.second - t1.second };
            }
        }
    }

    return result;
}

uint64_t adventDay06P22026(std::ifstream& input)
{
    uint64_t score = 0;
   
    std::map<int, std::set<int>> grid;

    std::vector<std::string> in = parseInput(input, '\n');
    for (auto& line : in) {
        std::vector<std::string> connect = parseInputReg(line, R"((\d+)-(\d+(?:,\d+)*))");
        int first = std::stod(connect[1]);
        std::vector<std::string> second = splitS(connect[2], ",");

        for (int i = 0; i < second.size(); ++i)
        {
            grid[first].insert(std::stod(second[i]));
            grid[std::stod(second[i])].insert(first);
        }
    }

    auto [x, y] = findCoordinates(grid, 2026);
    std::cout << x << "," << y <<std::endl;

    return score; 
}