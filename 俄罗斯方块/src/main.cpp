#include <ftxui/screen/screen.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include "tetris.h"
using namespace ftxui;
int main()
{
    TetrisGame game;
    auto screen = ScreenInteractive::TerminalOutput();
    auto render_game = [&](){
        Elements lines;
        for(int y = 0; y < GAME_HEIGHT; y++)
        {
            Elements row;
            for(int x = 0; x < GAME_WIDTH; x++)
            {
                bool fill = game.board[y][x] != 0;
                for(auto [dx, dy] : game.current_block)
                {
                    int bx = game.block_x + dx;
                    int by = game.block_y + dy;
                    if(bx == x && by == y) fill = true;
                }
                row.push_back(text(fill ? "■" : " ") | borderEmpty);
            }
            lines.push_back(hbox(std::move(row)));
        }
        return vbox(std::move(lines)) | border | bgcolor(Color::Black);
    };
    auto ui = Renderer([&](){
        return hbox(
            render_game() | size(WIDTH, EQUAL, 20),
            vbox(
                text("俄罗斯方块 FTXUI") | bold | center,
                separator(),
                text("得分: " + std::to_string(game.score)),
                text(game.game_over ? "游戏结束" : "运行中"),
                separator(),
                text("← → 左右移动"),
                text("↓ 下移"),
                text("↑ 旋转"),
                text("ESC 退出")
            ) | size(WIDTH, EQUAL, 15) | border
        );
    });
    ui |= CatchEvent([&](Event e){
        if(game.game_over) return false;
        if(e == Event::ArrowLeft) game.move_left();
        else if(e == Event::ArrowRight) game.move_right();
        else if(e == Event::ArrowDown) game.move_down();
        else if(e == Event::ArrowUp) game.rotate_block();
        else if(e == Event::Escape) screen.ExitLoopClosure()();
        else return false;
        return true;
    });
    screen.Post([&](){
        while(!game.game_over)
        {
            using namespace std::chrono_literals;
            std::this_thread::sleep_for(400ms);
            game.move_down();
            screen.PostEvent(Event::Custom);
        }
    });
    screen.Loop(ui);
    return 0;
}