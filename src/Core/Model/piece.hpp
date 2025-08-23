/**
 * @file piece.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/game.hpp"
#include "Model/position.hpp"
#include <vector>

namespace Model {
    /**
     * @class Piece
     * @brief Represents a chess piece with a name and position.
     */
    class Piece {
    private:
        Data::PieceId    _id;    ///< The Id of the piece (e.g., "Pawn", "Knight").
        Data::GameId     _game;  ///< The game the piece belongs to (e.g. chess).
        Data::PieceColor _color; ///< The color of the piece (e.g., white or black).

    public:
        /**
         * @brief Constructor.
         * @param[in] pId The piece Id.
         * @param[in] color The color of the piece.
         */
        Piece(Data::PieceId pId, Data::PieceColor color);

        /**
         * @brief Gets the Id of the piece.
         * @return The Id of the piece as a constant reference to PieceId.
         */
        [[nodiscard]] auto GetId() const -> Data::PieceId;

        /**
         * @brief Get the Color of the piece
         * @return Data::PieceColor the color of the piece
         */
        [[nodiscard]] auto GetColor() const -> Data::PieceColor;

        /**
         * @brief Get the Name of the piece
         * @return std::string the name of the piece
         */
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

        /**
         * @brief Get moves of the piece, does not take into account board boundaries or other pieces.
         * @return std::vector<Model::Position> All moves of the piece
         */
        [[nodiscard]] auto GetMoves() -> std::vector<Model::Position>;
    };
} // namespace Model
