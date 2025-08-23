/**
 * @file chess.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Model/board.hpp"

namespace Controller::Game {
    class Chess {
    private:
        static auto IsDiagonalMovement(const Model::Position& oldPos, const Model::Position& newPos) -> bool;
        static auto IsStraightMovement(const Model::Position& oldPos, const Model::Position& newPos) -> bool;
        static auto HasPieceInBetween(const Model::Board& board, const Model::Position& oldPos, const Model::Position& newPos) -> bool;

    public:
        /**
         * @brief Place chess pieces on the board.
         * @param[in] board The game board.
         * @param[in] pieces The chess pieces to place.
         * @param[in] color The color of the pieces.
         */
        static void PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color);

        /**
         * @brief Check if a move is valid for chess.
         * @param[in] board The game board.
         * @param[in] piece The chess piece to move.
         * @param[in] oldpos The current position of the piece.
         * @param[in] newpos The target position for the move.
         * @return True if the move is valid, false otherwise.
         */
        static auto MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldpos, const Model::Position& newpos)
            -> bool;

        /**
         * @brief Check if the king is in Check.
         * @param[in] board The game board.
         * @param[in] kingPosition The position of the king.
         * @param[in] kingColor The color of the king.
         * @return true if the king is in check, false otherwise.
         */
        static auto IsCheck(const Model::Board& board, const Model::Position& kingPosition, Data::PieceColor kingColor) -> bool;

        /**
         * @brief Check if the king is in checkmate.
         * @param[in] board The game board.
         * @param[in] kingPosition The position of the king.
         * @param[in] kingColor The color of the king.
         * @return true if the king is in checkmate, false otherwise.
         */
        static auto IsMate(const Model::Board& board, const Model::Position& kingPosition, Data::PieceColor kingColor) -> bool;

        /**
         * @brief Get the possible moves for a chess piece.
         * @details This function returns all possible moves, regardless of position for a given chess piece based on its type.
         * @param[in] piece The chess piece to get moves for.
         * @return std::vector<Model::Position> A list of possible moves.
         */
        static auto GetMoves(Data::Chess::Piece piece) -> std::vector<Model::Position>;
    };
} // namespace Controller::Game
