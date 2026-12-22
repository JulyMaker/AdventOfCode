#include <days.h>
#include "auxi/matrix.h"


struct Instruction
{
    enum Type
    {
        Absolute,
        Relative,
        Between
    };

    Type type;

    int64_t x = 0;
    int64_t y = 0;

    std::string first;
    std::string second;
};

using Point = std::pair<int64_t, int64_t>;

Point findLocation(std::map<std::string, Instruction>& instructions, const std::string& target = "SHOVEL")
{
    auto midpoint = [](int64_t a, int64_t b) -> int64_t
    {
        return a / 2 + b / 2 + (a % 2 + b % 2) / 2;
    };

    // 0 = not visited, 1 = currently resolving, 2 = resolved.
    std::map<std::string, int> state;
    std::map<std::string, Point> cache;
    std::function<Point(const std::string&)> resolve;

    resolve = [&](const std::string& name) -> Point
    {
        if (state[name] == 2) return cache.at(name);
        if (state[name] == 1) throw std::runtime_error("Circular dependency: " + name);
        state[name] = 1;

        auto it = instructions.find(name);
        if (it == instructions.end())
            throw std::runtime_error("Unknown location: " + name);

        const Instruction& instruction = it->second;
        Point result;

        switch (instruction.type)
        {
            case Instruction::Absolute:
            {
                result = { instruction.x, instruction.y };
                break;
            }
            case Instruction::Relative:
            {
                Point origin = resolve(instruction.first);
                result = {origin.first + instruction.x, origin.second + instruction.y};
                break;
            }
            case Instruction::Between:
            {
                Point a = resolve(instruction.first);
                Point b = resolve(instruction.second);
            
                result = { midpoint(a.first, b.first), midpoint(a.second, b.second)
                };
            
                break;
            }
        }

        state[name] = 2;
        cache[name] = result;

        return result;
    };

    return resolve(target);
}

uint64_t adventDay07P12026(std::ifstream& input)
{
    uint64_t score = 0;
;
    std::vector<std::string> in = parseInput(input, '\n');
    const std::string absolutePattern(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$)");
    const std::string relativePattern(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)");
    const std::string betweenPattern(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$)");

    std::map<std::string, Instruction> instructions;
    
    for(auto& line : in)
    {
        Instruction instruction;
        std::string name;

        std::vector<std::string> inst1 = parseInputReg(line, absolutePattern);
        if (inst1.size() > 0)
        {
            name = inst1[1];

            instruction.type = Instruction::Absolute;
            instruction.x = std::stoll(inst1[2]);
            instruction.y = std::stoll(inst1[3]);
        }
        else 
        {
            std::vector<std::string> inst2 = parseInputReg(line, relativePattern);
            if (inst2.size() > 0)
            {
              name = inst2[1];

              instruction.type = Instruction::Relative;
              instruction.x = std::stoll(inst2[2]);
              instruction.y = std::stoll(inst2[3]);
              instruction.first = inst2[4];
            }
            else {
                std::vector<std::string> inst3 = parseInputReg(line, betweenPattern);

                name = inst3[1];

                instruction.type = Instruction::Between;
                instruction.first = inst3[2];
                instruction.second = inst3[3];
            }
        }
       
        instructions.emplace(name, instruction);
    }

    auto [x, y] = findLocation(instructions, "SHOVEL");
    std::cout << x << "," << y << std::endl;

    return score;
}

void findLocationMatrix(const std::multimap<std::string, Instruction>& instructions, const std::string& target = "X")
{
    std::map<std::string, int> indexMap;

    for (auto& [label, ins] : instructions) {
        indexMap.try_emplace(label, (int)indexMap.size());

        switch (ins.type) {
           case Instruction::Absolute:
               break; 
           case Instruction::Relative:
               indexMap.try_emplace(ins.first, (int)indexMap.size());
               break;
           
           case Instruction::Between:
               indexMap.try_emplace(ins.first, (int)indexMap.size());
               indexMap.try_emplace(ins.second, (int)indexMap.size());
               break;
        }
    }

    using R = rational<long long>;

    int rows = (int)instructions.size();
    int cols = (int)indexMap.size();

    matrix<R> A(rows, cols);

    std::vector<R> bx(rows);
    std::vector<R> by(rows);

    int r = 0;

    for (const auto& [label, ins] : instructions) {
        int i = indexMap[label];

        switch (ins.type) {
           case Instruction::Absolute:
               // p = (x, y)
               A(r, i) = 1;
               bx[r] = ins.x;
               by[r] = ins.y;
               break;
           
           case Instruction::Relative:
               // p = q + (dx, dy)
               // p - q = (dx, dy)
               A(r, i) += 1;
               A(r, indexMap.at(ins.first)) -= 1;
               bx[r] = ins.x;
               by[r] = ins.y;
               break;
           
           case Instruction::Between:
               // p = (q + r) / 2
               // 2p - q - r = 0
               A(r, i) += 2;
               A(r, indexMap[ins.first]) -= 1;
               A(r, indexMap[ins.second]) -= 1;
               break;
        }

        r++;
    }

    auto Ax = augment(A, bx);
    auto Ay = augment(A, by);

    rref(Ax);
    rref(Ay);

    auto sx = extractSolution(Ax);
    auto sy = extractSolution(Ay);

    auto printPos = [&](const std::string& label) {
        auto it = indexMap.find(label);
        if (it == indexMap.end()) {
            return;
        }
        std::cout << (sx.particular[it->second].num / sx.particular[it->second].den) << "," << (sy.particular[it->second].num / sy.particular[it->second].den) << std::endl;
    };

    printPos(target);
}

uint64_t adventDay07P22026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<std::string> in = parseInput(input, '\n');
    const std::string absolutePattern(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$)");
    const std::string relativePattern(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)");
    const std::string betweenPattern(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$)");

    std::multimap<std::string, Instruction> instructions;

    for (auto& line : in)
    {
        Instruction instruction;
        std::string name;

        std::vector<std::string> inst1 = parseInputReg(line, absolutePattern);
        if (inst1.size() > 0)
        {
            name = inst1[1];

            instruction.type = Instruction::Absolute;
            instruction.x = std::stoll(inst1[2]);
            instruction.y = std::stoll(inst1[3]);
        }
        else
        {
            std::vector<std::string> inst2 = parseInputReg(line, relativePattern);
            if (inst2.size() > 0)
            {
                name = inst2[1];

                instruction.type = Instruction::Relative;
                instruction.x = std::stoll(inst2[2]);
                instruction.y = std::stoll(inst2[3]);
                instruction.first = inst2[4];
            }
            else {
                std::vector<std::string> inst3 = parseInputReg(line, betweenPattern);

                name = inst3[1];

                instruction.type = Instruction::Between;
                instruction.first = inst3[2];
                instruction.second = inst3[3];
            }
        }

        instructions.emplace(name, instruction);
    }

    findLocationMatrix(instructions, "X");

    return score;
}