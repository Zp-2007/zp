#include "tetris.h"
TetrisGame::TetrisGame()
{
    board.assign(GAME_HEIGHT, std::vector<int>(GAME_WIDTH, 0));
    score = 0;
    game_over = false;
    spawn_new_block();
}
BlockShape TetrisGame::get_shape(BlockType type)
{
    switch(type)
    {
        case BlockType::I: return {{0,1},{1,1},{2,1},{3,1}};
        case BlockType::J: return {{0,0},{0,1},{1,1},{2,1}};
        case BlockType::L: return {{2,0},{0,1},{1,1},{2,1}};
        case BlockType::O: return {{0,0},{1,0},{0,1},{1,1}};
        case BlockType::S: return {{1,0},{2,0},{0,1},{1,1}};
        case BlockType::T: return {{1,0},{0,1},{1,1},{2,1}};
        case BlockType::Z: return {{0,0},{1,0},{1,1},{2,1}};
        default: return {};
    }
}
bool TetrisGame::check_collision(int off_x, int off_y, const BlockShape& blk)
{
    for(auto [dx, dy] : blk)
    {
        int nx = block_x + dx + off_x;
        int ny = block_y + dy + off_y;
        if(nx < 0 || nx >= GAME_WIDTH) return true;
        if(ny >= GAME_HEIGHT) return true;
        if(ny >= 0 && board[ny][nx] != 0) return true;
    }
    return false;
}
void TetrisGame::rotate_block()
{
    BlockShape rotated;
    for(auto [x, y] : current_block)
        rotated.emplace_back(-y, x);
    if(!check_collision(0, 0, rotated))
        current_block = rotated;
}
void TetrisGame::lock_block()
{
    for(auto [dx, dy] : current_block)
    {
        int x = block_x + dx;
        int y = block_y + dy;
        if(y >= 0) board[y][x] = 1;
    }
    clear_lines();
    spawn_new_block();
}
void TetrisGame::clear_lines()
{
    int clear_cnt = 0;
    for(int y = GAME_HEIGHT - 1; y >= 0; y--)
    {
        bool full = true;
        for(int x = 0; x < GAME_WIDTH; x++)
            if(board[y][x] == 0) full = false;
        if(full)
        {
            clear_cnt++;
            for(int k = y; k > 0; k--)
                board[k] = board[k-1];
            board[0].assign(GAME_WIDTH, 0);
            y++;
        }
    }
    score += clear_cnt * 100;
}
void TetrisGame::move_down()
{
    if(check_collision(0, 1, current_block))
        lock_block();
    else block_y += 1;
}
void TetrisGame::move_left()
{
    if(!check_collision(-1, 0, current_block))
        block_x -= 1;
}
void TetrisGame::move_right()
{
    if(!check_collision(1, 0, current_block))
        block_x += 1;
}
void TetrisGame::spawn_new_block()
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<> dist(0,6);
    cur_type = static_cast<BlockType>(dist(rng));
    current_block = get_shape(cur_type);
    block_x = GAME_WIDTH / 2 - 2;
    block_y = 0;
    if(check_collision(0,0,current_block))
        game_over = true;
}