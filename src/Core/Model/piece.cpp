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

    auto Piece::GetName() const -> std::string
    {
        return std::visit(Util::Visit::Overloaded{
                              [](Chess::Piece arg) { return Chess::PieceNameLookup.at(static_cast<size_t>(arg)); },
                              [](Shogi::Piece arg) { return Shogi::PieceNameLookup.at(static_cast<size_t>(arg)); },
                              [](IntrDraughts::Piece arg) { return IntrDraughts::PieceNameLookup.at(static_cast<size_t>(arg)); } },
                          _id);
    }

    auto Piece::GetScore(const PieceId& piece) -> PieceScore
    {
        return std::visit(Util::Visit::Overloaded{
                              [](Chess::Piece arg) { return Chess::PieceScoreLookup.at(static_cast<size_t>(arg)).second; },
                              [](Shogi::Piece arg) { return Shogi::PieceScoreLookup.at(static_cast<size_t>(arg)).second; },
                              [](IntrDraughts::Piece arg) { return IntrDraughts::PieceScoreLookup.at(static_cast<size_t>(arg)).second; } },
                          piece);
    }

    auto Piece::ToGameId(const PieceId& piece) -> GameId
    {
        return std::visit(Util::Visit::Overloaded{ [](Chess::Piece) { return GameId::Chess; },
                                                   [](Shogi::Piece) { return GameId::Shogi; },
                                                   [](IntrDraughts::Piece) { return GameId::IntrDraughts; } },
                          piece);
    }
} // namespace Model
