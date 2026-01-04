#include <cstdint>
#include <iostream>
#include <string>

enum Direction {
  Left = 0,
  Right = 1,
};

struct DialCmd {
  Direction direction;
  int32_t rotations_amount;
};

std::vector<DialCmd> parse_commands() {
  std::vector<DialCmd> out{};

  for (std::string line; std::getline(std::cin, line);) {
    DialCmd cmd;
    char raw_direction = line[0];
    if (raw_direction == 'R')
      cmd.direction = Right;
    if (raw_direction == 'L')
      cmd.direction = Left;

    std::string rotations = line.substr(1);
    cmd.rotations_amount = std::stoi(rotations);
    out.push_back(cmd);
  }

  return out;
}

const int32_t MAX_POS = 99;
const int32_t MIN_POS = 0;

// 99 +1 -> 0
class Dial {
private:
  int32_t position;

public:
  Dial(int32_t initial_pos) { this->position = initial_pos; }

  int32_t rotate(DialCmd cmd, std::function<void(int current_pos)> onRotation) {
    for (; cmd.rotations_amount > 0; cmd.rotations_amount--) {
      if (cmd.direction == Left) {
        this->position--;
        if (this->position == MIN_POS - 1) {
          this->position = MAX_POS;
        }
      } else if (cmd.direction == Right) {
        this->position++;
        if (this->position == MAX_POS + 1) {
          this->position = MIN_POS;
        }
      }

      onRotation(this->position);
    }

    return this->position;
  }

  int apply_commands(std::vector<DialCmd> &cmds) {
    int32_t zero_hits = 0;
    for (auto cmd : cmds) {
      int32_t pos = this->rotate(cmd, [&zero_hits](int current_pos) {
        if (current_pos == 0) {
          zero_hits++;
        }
      });
    }

    return zero_hits;
  }

  int32_t pos() { return this->position; }
};

int main() {
  std::vector<DialCmd> cmds = parse_commands();
  Dial d = Dial(50);
  int32_t zero_hits = d.apply_commands(cmds);
  printf("solution: [%d]\n", zero_hits);
  return 0;
}
