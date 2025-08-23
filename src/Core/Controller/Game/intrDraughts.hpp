/**
 * @file intrDraughts.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Model/board.hpp"

namespace Controller::Game {
    class IntrDraughts {
    public:
        /**
         * @brief Place international draughts pieces on the board.
         * @param[in] board The game board.
         * @param[in] pieces The international draughts pieces to place.
         * @param[in] color The color of the pieces.
         */
        static void PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color);

        /**
         * @brief Check if a move is valid for international draughts.
         * @param[in] board The game board.
         * @param[in] piece The international draughts piece to move.
         * @param[in] oldpos The current position of the piece.
         * @param[in] newpos The target position for the move.
         * @return True if the move is valid, false otherwise.
         */
        static auto MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldpos, const Model::Position& newpos)
            -> bool;

        /**
         * @brief Get the possible moves for a draughts piece.
         * @details This function returns all possible moves, regardless of position for a given draughts piece based on its type.
         * @param[in] piece The draughts piece to get moves for.
         * @return std::vector<Model::Position> A list of possible moves.
         */
        static auto GetMoves(Data::IntrDraughts::Piece piece) -> std::vector<Model::Position>;
    };
} // namespace Controller::Game
