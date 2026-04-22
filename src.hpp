#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <vector>
#include <string>
#include <deque>
#include <utility>

enum class instruction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

struct Map {
    int height;
    int width;
    std::vector<std::string> grid;
};

bool is_food(Map* map, int x, int y) {
    if (x < 0 || x >= map->height || y < 0 || y >= map->width) return false;
    return map->grid[x][y] == '*';
}

bool is_wall(Map* map, int x, int y) {
    if (x < 0 || x >= map->height || y < 0 || y >= map->width) return true;
    return map->grid[x][y] == '#';
}

void eat_food(Map* map, int x, int y) {
    if (x >= 0 && x < map->height && y >= 0 && y < map->width) {
        map->grid[x][y] = '.';
    }
}

int get_height(Map* map) {
    return map->height;
}

int get_width(Map* map) {
    return map->width;
}

class Snake {
public:
    std::deque<std::pair<int, int>> body;
    instruction current_direction;
    bool is_alive;
    int rounds;

    Snake(int start_x, int start_y, char dir) : is_alive(true), rounds(0) {
        body.push_back({start_x, start_y});
        switch (dir) {
            case 'U': current_direction = instruction::UP; break;
            case 'D': current_direction = instruction::DOWN; break;
            case 'L': current_direction = instruction::LEFT; break;
            case 'R': current_direction = instruction::RIGHT; break;
            default: current_direction = instruction::NONE; break;
        }
    }

    bool is_opposite(instruction new_dir) {
        if (current_direction == instruction::UP && new_dir == instruction::DOWN) return true;
        if (current_direction == instruction::DOWN && new_dir == instruction::UP) return true;
        if (current_direction == instruction::LEFT && new_dir == instruction::RIGHT) return true;
        if (current_direction == instruction::RIGHT && new_dir == instruction::LEFT) return true;
        return false;
    }

    void move(instruction next_instr, Map* map) {
        if (!is_alive) return;

        instruction move_dir = next_instr;
        if (move_dir == instruction::NONE) {
            move_dir = current_direction;
        }

        if (is_opposite(move_dir)) {
            is_alive = false;
            return;
        }

        current_direction = move_dir;
        std::pair<int, int> head = body.front();
        int next_x = head.first;
        int next_y = head.second;

        if (move_dir == instruction::UP) next_x--;
        else if (move_dir == instruction::DOWN) next_x++;
        else if (move_dir == instruction::LEFT) next_y--;
        else if (move_dir == instruction::RIGHT) next_y++;

        rounds++;

        if (is_wall(map, next_x, next_y)) {
            is_alive = false;
            return;
        }

        for (const auto& segment : body) {
            if (segment.first == next_x && segment.second == next_y) {
                if (is_food(map, next_x, next_y)) {
                    is_alive = false;
                    return;
                } else {
                    if (!(next_x == body.back().first && next_y == body.back().second)) {
                        is_alive = false;
                        return;
                    }
                }
            }
        }

        if (is_food(map, next_x, next_y)) {
            eat_food(map, next_x, next_y);
            body.push_front({next_x, next_y});
        } else {
            body.push_front({next_x, next_y});
            body.pop_back();
        }
    }

    void print_map(Map* map) {
        std::vector<std::string> output_grid = map->grid;
        for (size_t i = 1; i < body.size(); ++i) {
            output_grid[body[i].first][body[i].second] = 'o';
        }
        output_grid[body[0].first][body[0].second] = '@';
        for (const auto& row : output_grid) {
            std::cout << row << std::endl;
        }
    }

    std::pair<int, std::pair<int, int> *> get_snake() {
        int len = body.size();
        std::pair<int, int> *arr = new std::pair<int, int>[len];
        for (int i = 0; i < len; ++i) {
            arr[i] = body[i];
        }
        return {len, arr};
    }

    int get_score() {
        return body.size() + rounds;
    }
};

#endif
