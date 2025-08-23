cmake_minimum_required(VERSION 4.0)

target_sources(lCore PRIVATE
    board.cpp
    piece.cpp
)

add_subdirectory(Game)