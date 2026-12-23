#include <days.h>

struct Instruction {
    enum { ADD = 0, SUB } op;
    enum { NONE = 0, LESS, GREATER } condition;
    std::optional<int64_t> a, b, c;
};


uint64_t adventDay11P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> in = parseInput(input, '\n');
    std::vector<Instruction> instructions;
    
    for (auto& line : in)
    {
        instructions.push_back(Instruction());

        std::vector<std::string> cond = parseInputReg(line, R"(^acc\s*=\s*(?:(acc)\s*([+-])\s*(-?\d+)|(-?\d+)\s*([-+])\s*(acc))(?:\s+if\s+(acc)\s*([<>])\s*(-?\d+))?$)");

        instructions.back().op = (cond[2].empty())? Instruction::SUB : Instruction::ADD;
        instructions.back().condition = (cond[8].empty()) ? Instruction::NONE : ((cond[8] == "<" ? Instruction::LESS : Instruction::GREATER));
        
        std::string aux = (instructions.back().op == Instruction::ADD) ? cond[1] : cond[4];
        if (strcmp(aux.c_str(), "acc") != 0) instructions.back().a = std::stoll(std::string(aux));
        
        aux = (instructions.back().op == Instruction::ADD) ? cond[3] : cond[6];
        if (strcmp(aux.c_str(), "acc") != 0) instructions.back().b = std::stoll(std::string(aux));
        
        if (instructions.back().condition != Instruction::NONE) instructions.back().c = std::stoll(std::string(cond[9]));
    }
    
    int64_t acc = 2026;
    for (auto& i : instructions) 
    {
        if (i.condition  == Instruction::NONE ||
          ((i.condition  == Instruction::LESS) && acc < i.c) ||
          ((i.condition  == Instruction::GREATER) && acc > i.c))
        {
            int64_t a = i.a.value_or(acc);
            int64_t b = i.b.value_or(acc);
            acc = (i.op == Instruction::ADD) ? (a + b) : (a - b);
        }
    }

    score = acc;

    return score;
}

constexpr int64_t MIN = std::numeric_limits<int64_t>::min();
constexpr int64_t MAX = std::numeric_limits<int64_t>::max();

struct Interval 
{
    int64_t lo, hi;
    uint64_t count = 1;

    Interval intersect(int64_t lower, int64_t upper) const {
        return { std::max(lo, lower), std::min(hi, upper), count };
    }

    Interval operator+(int64_t value) const {
        Interval clipped = intersect(value < 0 ? MIN - value : MIN, value > 0 ? MAX - value : MAX);
        if (clipped.lo > clipped.hi) return clipped;
        return { clipped.lo + value, clipped.hi + value, count };
    }

    Interval operator-(int64_t value) const {
        Interval clipped = intersect(value > 0 ? MIN + value : MIN, value < 0 ? MAX + value : MAX);
        if (clipped.lo > clipped.hi) return clipped;
        return { clipped.lo - value, clipped.hi - value, count };
    }

    friend Interval operator-(int64_t value, Interval interval) {
        Interval clipped = interval.intersect(value >= 0 ? value - MAX : MIN, value < 0 ? value - MIN : MAX);
        if (clipped.lo > clipped.hi) return clipped;
        return { value - clipped.hi, value - clipped.lo, clipped.count };
    }
};

uint64_t adventDay11P22026(std::ifstream& input)
{
    uint64_t score = 0;
	
    std::vector<std::string> in = parseInput(input, '\n');
    std::vector<Instruction> instructions;

    for (auto& line : in)
    {
        instructions.push_back(Instruction());

        std::vector<std::string> cond = parseInputReg(line, R"(^acc\s*=\s*(?:(acc)\s*([+-])\s*(-?\d+)|(-?\d+)\s*([-+])\s*(acc))(?:\s+if\s+(acc)\s*([<>])\s*(-?\d+))?$)");

        instructions.back().op = (cond[2].empty()) ? Instruction::SUB : Instruction::ADD;
        instructions.back().condition = (cond[8].empty()) ? Instruction::NONE : ((cond[8] == "<" ? Instruction::LESS : Instruction::GREATER));

        std::string aux = (instructions.back().op == Instruction::ADD) ? cond[1] : cond[4];
        if (strcmp(aux.c_str(), "acc") != 0) instructions.back().a = std::stoll(std::string(aux));

        aux = (instructions.back().op == Instruction::ADD) ? cond[3] : cond[6];
        if (strcmp(aux.c_str(), "acc") != 0) instructions.back().b = std::stoll(std::string(aux));

        if (instructions.back().condition != Instruction::NONE) instructions.back().c = std::stoll(std::string(cond[9]));
    }

    std::vector<Interval> intervals{ { MIN, MAX } };

    for (auto& ins : instructions)
    {
        std::map<int64_t, uint64_t> countChanges;

        auto recordInterval = [&](Interval r) {
            if (r.lo > r.hi) return;
            countChanges[r.lo] += r.count;
            if (r.hi != MAX)
                countChanges[r.hi + 1] -= r.count;
        };

        for (Interval r : intervals)
        {
            if (ins.condition == Instruction::LESS) 
            {
                recordInterval(r.intersect(*ins.c, MAX));
                if (*ins.c == MIN) continue;
                r = r.intersect(MIN, *ins.c - 1);
            }
            else if (ins.condition == Instruction::GREATER) 
            {
                recordInterval(r.intersect(MIN, *ins.c));
                if (*ins.c == MAX) continue;
                r = r.intersect(*ins.c + 1, MAX);
            }

            Interval newInterval;
            if (ins.op == Instruction::ADD)
                newInterval = r + (ins.a ? *ins.a : *ins.b);
            else
                newInterval = ins.a ? (*ins.a - r) : (r - *ins.b);

            recordInterval(newInterval);
        }

        intervals.clear();

        uint64_t count = 0;
        int64_t start = MIN;

        for (auto [pos, delta] : countChanges) 
        {
            if (delta == 0) continue;
            if (count && start < pos)
                intervals.push_back({ start, pos - 1, count });

            count += delta;
            start = pos;
        }

        if (count > 0) intervals.push_back({ start, MAX, count });
    }

    for (auto& interval : intervals) 
    {
        if (interval.lo <= 2026 && 2026 <= interval.hi)
            return interval.count;
    }
   
    return score;
}