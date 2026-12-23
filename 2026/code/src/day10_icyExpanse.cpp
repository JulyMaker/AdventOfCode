#include <days.h>

struct Point { 
    int x, y;

    auto operator<=>(const Point&) const = default;

    Point  operator+ (const Point& b) { return { x + b.x, y + b.y }; }
    Point& operator+=(const Point& b) { x += b.x; y += b.y; return *this; }
};


struct Grid {
    std::string tiles;
    int width = 0;
    int height = 0;

    char operator()(const Point& p) const { return tiles[p.y * width + p.x]; }
};

using Grids = std::vector<Grid>;
using DistMap = std::map<Point, int>;


std::vector<Point> findTiles(const Grid& grid, char c) {
    std::vector<Point> tiles;
    auto it = grid.tiles.begin();

    while ((it = std::find(it, grid.tiles.end(), c)) != grid.tiles.end()) 
    {
        int dist = (int)std::distance(grid.tiles.begin(), it);
        tiles.push_back({ dist % grid.width, dist / grid.width });
        ++it;
    }

    return tiles;
}

std::array<Point, 4> dirs{ { {0,-1}, {1,0}, {0,1}, {-1,0} } };

DistMap shortestDistances(const Grid& grid, const std::vector<Point>& shelters)
{
    DistMap dists;
    std::queue<Point> q;

    for (auto& pos : shelters) {
        dists[pos] = 0;
        q.push(pos);
    }

    while (!q.empty()) 
    {
        auto curr = q.front();
        q.pop();

        int dist = dists[curr];

        for (auto& dir : dirs)
        {
            auto next = curr + dir;
            if (grid(next) == '#') continue;
            if (dists.count(next)) continue;

            dists[next] = dist + 1;
            q.push(next);
        }
    }

    return dists;
}

uint64_t adventDay10P12026(std::ifstream& input)
{
    uint64_t score = 1;

    std::vector<std::string> in = parseInputEmptyLines(input, '\n');
    Grids gridsVec;
    gridsVec.push_back(Grid());

    for (auto& line : in)
    {
      if (line.empty()) {
          gridsVec.push_back(Grid());
          continue;
      }

      gridsVec.back().width = std::max(gridsVec.back().width, (int)line.size());
      for (auto c : line)
          gridsVec.back().tiles.push_back(c);

      gridsVec.back().height++;
    }

    for (auto& currentGrid : gridsVec) 
    {
        if (currentGrid.tiles.size() == 0) continue;

        std::vector<Point> robots = findTiles(currentGrid, '@');
        std::vector<Point> shelters = findTiles(currentGrid, 'S');

        auto dists = shortestDistances(currentGrid, shelters);

        int gridSum = 0;
        for (auto& robot : robots)
            gridSum += dists[robot];

        score *= gridSum;
    }

    return score;
}

struct State {
    std::vector<Point> robotsPos;
    int traversed = 0;
    int remaining = 0;
    int travel() const { return traversed + remaining; }

    bool operator<(const State& b) const {
        if (travel() == b.travel()) return remaining > b.remaining;
        return travel() > b.travel();
    }
};

auto broadcastDistance(const Grid& grid, const std::vector<Point>& robots, const DistMap& distances)
{
    auto maxDist = [&](const std::vector<Point>& positions) {
        int dist = 0;
        for (auto& p : positions)
            dist = std::max(dist, distances.at(p));

        return dist;
    };

    std::priority_queue<State> q;
    q.push({ robots, 0, maxDist(robots) });

    std::set<std::vector<Point>> visited;

    while (!q.empty())
    {
        auto curr = q.top();
        q.pop();

        if (visited.count(curr.robotsPos)) continue;
        visited.insert(curr.robotsPos);

        if (curr.remaining == 0) return curr.traversed;

        for (auto& dir : dirs)
        {
            auto newPos = curr.robotsPos;
            for (auto& pos : newPos) 
            {
                if (grid(pos + dir) != '#') pos += dir;
            }

            q.push({ newPos, curr.traversed + 1, maxDist(newPos) });
        }
    }

    return -1;
}


uint64_t adventDay10P22026(std::ifstream& input)
{
    uint64_t score = 1;

    std::vector<std::string> in = parseInputEmptyLines(input, '\n');
    Grids gridsVec;
    gridsVec.push_back(Grid());

    for (auto& line : in)
    {
        if (line.empty()) {
            gridsVec.push_back(Grid());
            continue;
        }

        gridsVec.back().width = std::max(gridsVec.back().width, (int)line.size());
        for (auto c : line)
            gridsVec.back().tiles.push_back(c);

        gridsVec.back().height++;
    }
 
    for (auto& currentGrid : gridsVec) 
    {
        if (currentGrid.tiles.size() == 0) continue;

        std::vector<Point> robots = findTiles(currentGrid, '@');
        std::vector<Point> shelters = findTiles(currentGrid, 'S');

        auto dists = shortestDistances(currentGrid, shelters);
        score *= broadcastDistance(currentGrid, robots, dists);
    }

    return score;
}