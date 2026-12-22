#include <days.h>

struct Grid {
    std::string tiles;
    int  width   = 0;
    int  height  = 0;
    char outside = '#';

    char& operator()(int x, int y) {
        if (x >= 0 && x < width && y >= 0 && y < height)
            return tiles[y * width + x];
        else
            return outside;
    }
};

struct Trace {
    char tile;
    bool up, down, left, right;
};

Trace traces[] = {
    { '7', 0, 1, 1, 0 },
    { 'F', 0, 1, 0, 1 },
    { 'J', 1, 0, 1, 0 },
    { 'L', 1, 0, 0, 1 },
    { '|', 1, 1, 0, 0 },
    { '-', 0, 0, 1, 1 }
};


bool coonectionAllowed(char neighbour, bool expected, bool actual) {
    if (neighbour == '.')
        return true;

    return expected == actual;
}

std::vector<char> validMoves(Grid& grid, int x, int y)
{
    std::vector<char> moves;

    char tile = grid(x, y);
    if (tile == '.') {
        char up = grid(x, y - 1);
        char down = grid(x, y + 1);
        char left = grid(x - 1, y);
        char right = grid(x + 1, y);

        bool moveUp = up == 'F' || up == '7' || up == '|';
        bool moveDown = down == 'L' || down == 'J' || down == '|';
        bool moveLeft = left == 'F' || left == 'L' || left == '-';
        bool moveRight = right == '7' || right == 'J' || right == '-';

        for (auto& trace : traces)
        {
            if (
                !coonectionAllowed(up, moveUp, trace.up)       ||
                !coonectionAllowed(down, moveDown, trace.down) ||
                !coonectionAllowed(left, moveLeft, trace.left) ||
                !coonectionAllowed(right, moveRight, trace.right)
                ) continue;

            moves.push_back(trace.tile);
        }
    }

    return moves;
}

void solve(Grid& grid)
{
    bool changed =true;

    do {
        changed = false;

        for (int y = 0; y < grid.height; ++y) {
            for (int x = 0; x < grid.width; ++x) {

                if (grid(x, y) == '.')
                {
                    auto moves = validMoves(grid, x, y);

                    if (moves.size() == 1) {
                        grid(x, y) = moves.front();
                        changed = true;
                    }
                }

            }
        }
    } while (changed);
}

size_t printTime(Grid& grid) {
    size_t score = 0;

    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            char tile = grid(x, y);
            if (tile != '.') {
                size_t factor = x * 1000 + (y + 1);
                size_t ms = (tile == '|') ? 2 : (tile == '-') ? 3 : (tile == 'F') ? 5 : (tile == '7') ? 7 : (tile == 'L') ? 11 : (tile == 'J') ? 13 : 0;
                score += ms * factor;
            }
        }
    }

    return score;
}

uint64_t adventDay09P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> in = parseInput(input, '\n');
    
    Grid grid;
    for (auto& line : in)
    {
      grid.width = std::max(grid.width, (int)line.size());
      for (auto c : line)
          grid.tiles.push_back(c);

      grid.height++;
    }
   
    solve(grid);
    score = printTime(grid);

    return score;
}

enum result { unfinished, finished, invalid };
enum dir { left = 0, down, right, up };

bool isValid(char c) {
    return c != '#' && c != '.';
}

bool connects(char c, dir dir) {
    switch (c) {
      case '-': return dir == left || dir == right;
      case '|': return dir == up   || dir == down;
      case 'F': return dir == down || dir == right;
      case '7': return dir == down || dir == left;
      case 'L': return dir == up   || dir == right;
      case 'J': return dir == up   || dir == left;
      default:  return false;
    }
}

result completeCircuit(Grid& grid, uint64_t targetLen)
{
    const int dx[] = { -1, 0, 1, 0 };
    const int dy[] = { 0, 1, 0, -1 };
    const dir opposite[] = { right, up, left, down };

    std::vector<char> visited(grid.tiles.size(), 0);
    std::vector<int> pending;

    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {

            int start = y * grid.width + x;
            if (visited[start] || !isValid(grid(x, y)))
                continue;

            pending.push_back(start);
            visited[start] = 1;

            size_t count = 0;
            bool closed = true;

            while (!pending.empty()) {
                int pos = pending.back();
                pending.pop_back();

                int cx = pos % grid.width;
                int cy = pos / grid.width;
                char tile = grid(cx, cy);
                count++;

                for (int d = 0; d < 4; ++d) {
                    int nx = cx + dx[d];
                    int ny = cy + dy[d];

                    char next = grid(nx, ny);
                    bool out = connects(tile, dir(d));

                    if (next == '.') {
                        if (out)
                          closed = false;
                        
                        continue;
                    }

                    if (out != connects(next, opposite[d])) return invalid;
                    if (!out) continue;

                    int i = ny * grid.width + nx;
                    if (!visited[i]) {
                        visited[i] = 1;
                        pending.push_back(i);
                    }
                }
            }

            if (closed)
                return count == targetLen ? finished : invalid;
        }
    }

    return unfinished;
}

bool solve2(Grid& grid, uint64_t targetLen)
{
    solve(grid);

    switch (completeCircuit(grid, targetLen))
    {
       case finished:    return true;
       case invalid:     return false;
    }

    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            if (grid(x, y) == '.')
            {
                for (auto move : validMoves(grid, x, y)) {
                    Grid next = grid;

                    next(x, y) = move;

                    if (solve2(next, targetLen)) {
                        grid = std::move(next);
                        return true;
                    }
                }

                return false;
            }

        }
    }

    return false;
}

uint64_t adventDay09P22026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> in = parseInput(input, '\n');

    Grid grid;
    for (auto& line : in)
    {
        grid.width = std::max(grid.width, (int)line.size());
        for (auto c : line)
            grid.tiles.push_back(c);

        grid.height++;
    }

    uint64_t targetLen = grid.tiles.size() - std::count(grid.tiles.begin(), grid.tiles.end(), '#');
    solve2(grid, targetLen);
    score = printTime(grid);

    return score;
}