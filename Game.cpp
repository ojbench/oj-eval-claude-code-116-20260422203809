#include "src.hpp"
#include <iostream>
#include <string>

int main() {
    int height, width;
    if (!(std::cin >> height >> width)) return 0;

    Map map;
    map.height = height;
    map.width = width;
    map.grid.resize(height);

    int start_x = -1, start_y = -1;
    for (int i = 0; i < height; ++i) {
        std::cin >> map.grid[i];
        for (int j = 0; j < width; ++j) {
            if (map.grid[i][j] == '@') {
                start_x = i;
                start_y = j;
                map.grid[i][j] = '.'; // Clear head from map, we will draw it
            }
        }
    }

    char initial_dir;
    std::cin >> initial_dir;

    Snake snake(start_x, start_y, initial_dir);

    std::string line;
    while (std::cin >> line) {
        instruction instr;
        if (line == "U") instr = instruction::UP;
        else if (line == "D") instr = instruction::DOWN;
        else if (line == "L") instr = instruction::LEFT;
        else if (line == "R") instr = instruction::RIGHT;
        else if (line == "N") instr = instruction::NONE;
        else continue;

        snake.move(instr, &map);
        if (!snake.is_alive) {
            std::cout << "Game Over" << std::endl;
            std::cout << "Score: " << snake.get_score() << std::endl;
            return 0;
        }

        std::cout << "Round: " << snake.rounds << std::endl;
        snake.print_map(&map);
    }

    return 0;
}
