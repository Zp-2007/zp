#ifndef TETRIS_H
#define TETRIS_H
#include <vector>
#include <array>
#include <random>
constexpr int GAME_WIDTH  = 10;
constexpr int GAME_HEIGHT = 20;
using BlockShape = std::vector<std::pair<int, int>>;
enum class BlockType { I, J, L, O, S, T, Z };
struct TetrisGame
{
    std::vector<std::vector<int>> board;
    BlockShape current_block;
    int block_x, block_y;
    BlockType cur_type;
    int score;
    bool game_over;
    TetrisGame();
    BlockShape get_shape(BlockType type);
    void rotate_block();
    bool check_collision(int off_x, int off_y, const BlockShape& blk);
    void lock_block();
    void clear_lines();
    void move_down();
    void move_left();
    void move_right();
    void spawn_new_block();
};
#endif