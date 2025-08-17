/**
 * @file piece.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/game.hpp"

namespace Model {
    /**
     * @class Piece
     * @brief Represents a chess piece with a name and position.
     */
    class Piece {
    private:
        Data::PieceId _id;   ///< The Id of the piece (e.g., "Pawn", "Knight").
        Data::GameId  _game; ///< The game the piece belongs to (e.g. chess).

    public:
        /**
         * @brief Constructor.
         * @param[in] pId The piece Id.
         */
        Piece(Data::PieceId pId);

        /**
         * @brief Gets the Id of the piece.
         * @return The Id of the piece as a constant reference to PieceId.
         */
        [[nodiscard]] auto GetId() const -> Data::PieceId;

        [[nodiscard]] auto GetName() const -> std::string;

        /**
         * @brief Get the Score of the piece
         * @param[in] piece The piece to get the score of
         * @return PieceScore The score of the piece
         */
        [[nodiscard]] static auto GetScore(const Data::PieceId& piece) -> Data::PieceScore;

        /**
         * @brief Get the GameId of the piece
         * @param[in] piece The piece to get the game Id of
         * @return GameId The game Id of the piece
         */
        [[nodiscard]] static auto ToGameId(const Data::PieceId& piece) -> Data::GameId;
    };
} // namespace Model
