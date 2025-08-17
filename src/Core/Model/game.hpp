/**
 * @file game.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Model/board.hpp"
#include "Model/player.hpp"

namespace Model {
    class Game {
    private:
        std::vector<Player> _players;
        Board               _board;

    public:
        /**
         * @brief Construct a new Game object
         * @param[in] game The game to construct
         */
        Game(Data::GameId game);

        /**
         * @brief Get the board of the game
         * @return Board& The board
         */
        auto GetBoard() -> Board&;

        /**
         * @brief Get a player of the game
         * @param[in] color the color of the player
         * @return Player& The player
         */
        auto GetPlayer(Data::PlayerColor color) -> Player*;
    };

} // namespace Model
