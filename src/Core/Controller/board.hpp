/**
 * @file board.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Model/board.hpp"
#include "Model/piece.hpp"
#include <vector>

#pragma once

namespace Controller {

    class Board {
    public:
        /**
         * @brief Place pieces on the board.
         *
         * @param[in, out] board The board to place pieces on.
         * @param[in] pieces The pieces to place on the board.
         * @param[in] color The color of the player
         */
        static void PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color);

        /**
         * @brief Checks if a move is valid for a given piece on the board.
         * @param[in] board The game board.
         * @param[in] piece The piece to move.
         * @param[in] oldpos The current position of the piece.
         * @param[in] newpos The target position for the move.
         * @return True if the move is valid, false otherwise.
         */
        static auto MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldpos, const Model::Position& newpos)
            -> bool;

        /**
         * @brief Checks if a position is valid on the board.
         * @param[in] board The game board.
         * @param[in] pos The position to check.
         * @return true if the position is valid, false otherwise.
         */
        static auto IsValidPosition(const Model::Board& board, const Model::Position& pos) -> bool;

        /**
         * @brief Checks if a position is valid on the board.
         * @param[in] board The game board.
         * @param[in] column The x-coordinate of the position.
         * @param[in] row The y-coordinate of the position.
         * @return true if the position is valid, false otherwise.
         */
        static auto IsValidPosition(const Model::Board& board, Model::Axis column, Model::Axis row) -> bool;
    };
} // namespace Controller
