#include <days.h>

using Rules = std::map<int, std::set<uint64_t>>;
using Update = std::vector<int>;

enum class ButtonType
{
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace
};

struct Button
{
    ButtonType type;
    uint64_t a = 0;
    uint64_t b = 0;
};

Button parseButton(const std::string& str)
{
    if (str == "oct")  return { ButtonType::Octal };
    if (str == "bksp") return { ButtonType::Backspace };
    if (str[0] == '*') return { ButtonType::Multiply, std::stoull(str.substr(1)) };
    if (str[0] == '/') return { ButtonType::Divide, std::stoull(str.substr(1)) };

    size_t pos = str.find("->");
    if (pos != std::string::npos)
    {
        return {
            ButtonType::Replace,
            std::stoull(str.substr(0, pos)),
            std::stoull(str.substr(pos + 2))
        };
    }

    return { ButtonType::Append, std::stoull(str) };
}

uint64_t applyButton(uint64_t value, const Button& button)
{
    switch (button.type)
    {
      case ButtonType::Append:
          return value * 10 + button.a;
      
      case ButtonType::Multiply:
          return value * button.a;
      
      case ButtonType::Divide:
          return value / button.a;
      
      case ButtonType::Backspace:
          return value / 10;
      
      case ButtonType::Octal:
      {
          uint64_t result = 0;
          uint64_t factor = 1;
      
          do
          {
              result += (value % 8) * factor;
              value /= 8;
              factor *= 10;
          } while (value > 0);
      
          return result;
      }
      
      case ButtonType::Replace:
      {
          std::string str = std::to_string(value);
      
          char from = '0' + static_cast<char>(button.a);
          char to = '0' + static_cast<char>(button.b);
      
          for (char& c : str)
          {
              if (c == from)
                  c = to;
          }
      
          return std::stoull(str);
      }
    }

    return value;
}

uint64_t adventDay05P12026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<Button> buttons;
    std::vector<std::string> lines = searchInputReg(input, R"(\[([^\]]+)\])");

    for (const auto& str : lines)
        buttons.push_back(parseButton(str.substr(1, str.size() - 2)));

    std::unordered_set<uint64_t> reachable = { 0 };
    std::unordered_set<uint64_t> current = { 0 };

    for (int depth = 0; depth < 3; ++depth)
    {
        std::unordered_set<uint64_t> next;

        for (uint64_t value : current)
        {
            for (const auto& button : buttons)
            {
                uint64_t result = applyButton(value, button);

                if (reachable.insert(result).second) next.insert(result);
            }
        }

        current = std::move(next);
    }

    for (uint64_t value : reachable)
        score += value;

    return score;
}


uint64_t adventDay05P22026(std::ifstream& input)
{
    uint64_t score = 0;

    std::vector<Button> buttons;
    std::vector<std::string> lines = searchInputReg(input, R"(\[([^\]]+)\])");

    for (const auto& str : lines)
        buttons.push_back(parseButton(str.substr(1, str.size() - 2)));

    std::unordered_set<uint64_t> reachable = { 0 };
    std::unordered_set<uint64_t> current = { 0 };

    while (!current.empty())
    {
        std::unordered_set<uint64_t> next;

        for (uint64_t value : current)
        {
            for (const auto& button : buttons)
            {
                uint64_t result = applyButton(value, button);
                if (result >= 10000) result = value;

                if (reachable.insert(result).second) next.insert(result);
            }
        }

        current = std::move(next);
    }

    for (uint64_t value : reachable)
        score += value;

    return score;
}