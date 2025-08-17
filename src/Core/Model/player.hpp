/**
 * @file player.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#include "Data/player.hpp"
#include "Model/piece.hpp"
#include <vector>

#pragma once

namespace Model {
    class Player {
    private:
        Data::PlayerColor  _color;
        std::vector<Piece> _pieces;

    public:
        /**
         * @brief Construct a new Player object
         *
         * @param[in] color the color of the player
         * @param[in] pieces the pieces of the player
         */
        Player(Data::PlayerColor color, std::vector<Piece> pieces);

        /**
         * @brief Get the color of the player
         * @return Data::PlayerColor
         */
        [[nodiscard]] auto GetColor() const -> Data::PlayerColor;

        /**
         * @brief Get the Pieces of the player
         * @return const std::vector<Piece>&
         */
        [[nodiscard]] auto GetPieces() const -> const std::vector<Piece>&;
    };
}; // namespace Model
