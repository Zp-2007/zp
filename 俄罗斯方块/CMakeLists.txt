cmake_minimum_required(VERSION 3.16)
project(Tetris_FTXUI LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
  GIT_TAG main
)
FetchContent_MakeAvailable(ftxui)
file(GLOB SOURCES src/*.cpp src/*.h)
add_executable(tetris_game ${SOURCES})
target_link_libraries(tetris_game
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)


          
          
        

        

          
          
          
          
          
          


        

        
        
      

    


1