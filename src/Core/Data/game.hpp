/**
 * @file game.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/piece.hpp"
#include "piece.hpp"

namespace Data {
    /**
     * @brief Enumeration of game IDs.
     */
    enum class GameId : char {
        Chess,
        Shogi,
        Checkers,
    };

    constexpr auto ChessBoardSize    = 8ul;
    constexpr auto CheckersBoardSize = 10ul;
    constexpr auto ShogiBoardSize    = 9ul;

    constexpr auto ChessPlayerCount    = 2ul;
    constexpr auto ShogiPlayerCount    = 2ul;
    constexpr auto CheckersPlayerCount = 2ul;

    constexpr auto ChessPieceCount    = 16ul; // 8 Pawns, 2 Knights, 2 Bishops, 2 Rooks, 1 Queen, 1 King
    constexpr auto ShogiPieceCount    = 20ul; // 9 Pawns, 2 Lances, 2 Knights, 2 Silver Generals, 2 Gold Generals, 2 Bishops, 2 Rooks, 1 King
    constexpr auto CheckersPieceCount = 20ul; // 12 Men

    constexpr auto ChessPieceList = std::array<Data::PieceId, ChessPieceCount>{
        Data::ChessPiece::Pawn, Data::ChessPiece::Pawn,   Data::ChessPiece::Pawn,   Data::ChessPiece::Pawn,
        Data::ChessPiece::Pawn, Data::ChessPiece::Pawn,   Data::ChessPiece::Pawn,   Data::ChessPiece::Pawn,
        Data::ChessPiece::Rook, Data::ChessPiece::Knight, Data::ChessPiece::Bishop, Data::ChessPiece::Queen,
        Data::ChessPiece::King, Data::ChessPiece::Bishop, Data::ChessPiece::Knight, Data::ChessPiece::Rook
    };

    constexpr auto ShogiPieceList = std::array<Data::PieceId, ShogiPieceCount>{
        Data::ShogiPiece::Pawn,        Data::ShogiPiece::Pawn,          Data::ShogiPiece::Pawn,        Data::ShogiPiece::Pawn,
        Data::ShogiPiece::Pawn,        Data::ShogiPiece::Pawn,          Data::ShogiPiece::Pawn,        Data::ShogiPiece::Pawn,
        Data::ShogiPiece::Pawn,        Data::ShogiPiece::Bishop,        Data::ShogiPiece::Rook,        Data::ShogiPiece::Lance,
        Data::ShogiPiece::Knight,      Data::ShogiPiece::SilverGeneral, Data::ShogiPiece::GoldGeneral, Data::ShogiPiece::King,
        Data::ShogiPiece::GoldGeneral, Data::ShogiPiece::SilverGeneral, Data::ShogiPiece::Knight,      Data::ShogiPiece::Lance
    };

    constexpr auto CheckersPieceList = std::array<Data::PieceId, CheckersPieceCount>{
        Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man,
        Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man,
        Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man,
        Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man, Data::CheckersPiece::Man,
    };
} // namespace Data
