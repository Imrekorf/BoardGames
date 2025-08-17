/**
 * @file chess.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/piece.hpp"
#include <array>
#include <string>

namespace Data::Chess {

    /**
     * @brief Enum for chess piece types.
     */
    enum class Piece : char {
        Pawn,   ///< Pawn
        Knight, ///< Knight
        Bishop, ///< Bishop
        Rook,   ///< Rook
        Queen,  ///< Queen
        King,   ///< King
    };

    enum Constants : char {
        BoardSize      = 8, ///< Size of the board
        PlayerCount    = 2, ///< Number of players
        PieceTypeCount = 6, ///< Number of chess piece types.
        PawnCount      = 8, ///< Number of pawns.
        KnightCount    = 2, ///< Number of knights.
        BishopCount    = 2, ///< Number of bishops.
        RookCount      = 2, ///< Number of rooks.
        QueenCount     = 1, ///< Number of queens.
        KingCount      = 1, ///< Number of kings.
        /// @brief Total number of chess pieces.
        PieceCount     = PawnCount + KnightCount + BishopCount + RookCount + QueenCount + KingCount,
    };

    /**
     * @brief List containing all pieces for a chess game
     */
    constexpr auto GamePieceList = std::array<Piece, PieceCount>{
        Piece::Pawn, Piece::Pawn,   Piece::Pawn,   Piece::Pawn,  Piece::Pawn, Piece::Pawn,   Piece::Pawn,   Piece::Pawn,
        Piece::Rook, Piece::Knight, Piece::Bishop, Piece::Queen, Piece::King, Piece::Bishop, Piece::Knight, Piece::Rook,
    };

    /**
     * @brief Lookup table for chess piece scores.
     */
    constexpr std::array<std::pair<Piece, PieceScore>, PieceTypeCount> PieceScoreLookup = {
        std::pair{ Piece::Pawn,   1u },
        std::pair{ Piece::Knight, 3u },
        std::pair{ Piece::Bishop, 3u },
        std::pair{ Piece::Rook,   5u },
        std::pair{ Piece::Queen,  9u },
        std::pair{ Piece::King,   0u }
    };

    /**
     * @brief Lookup table for chess piece names.
     */
    constexpr std::array<std::string, PieceTypeCount> PieceNameLookup = {
        "Pawn", "Knight", "Bishop", "Rook", "Queen", "King",
    };

} // namespace Data::Chess
