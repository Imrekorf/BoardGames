/**
 * @file piece.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Model/piece.hpp"
#include "Util/overloaded.hpp"

namespace Model {

    using namespace Data;

    Piece::Piece(PieceId pId) :
        _id(pId),
        _game(ToGameId(pId))
    {
    }

    auto Piece::GetId() const -> PieceId { return _id; }

    auto Piece::GetScore(const PieceId& piece) -> PieceScore
    {
        return std::visit(Visit::Overloaded{ [](ChessPiece arg) { return ChessPieceScoreLookup.at(static_cast<size_t>(arg)).second; },
                                             [](ShogiPiece arg) { return ShogiPieceScoreLookup.at(static_cast<size_t>(arg)).second; },
                                             [](CheckersPiece arg) { return CheckersPieceScoreLookup.at(static_cast<size_t>(arg)).second; } },
                          piece);
    }

    auto Piece::ToGameId(const PieceId& piece) -> GameId
    {
        return std::visit(Visit::Overloaded{ [](ChessPiece) { return GameId::Chess; },
                                             [](ShogiPiece) { return GameId::Shogi; },
                                             [](CheckersPiece) { return GameId::Checkers; } },
                          piece);
    }
} // namespace Model
