/**
 * @file piece.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Model/piece.hpp"
#include "Util/overloaded.hpp"

namespace {
    auto GetMovesChess(const Data::Chess::Piece piece) -> std::vector<Model::Position>
    {
        std::vector<Model::Position> moves{};
        switch (piece) {
            case Data::Chess::Piece::Pawn:
                moves.append_range(std::vector<Model::Position>{
                    { 0ll,  1ll },
                    { -1ll, 1ll },
                    { 1ll,  1ll },
                    { 0ll,  2ll },
                });
                break;
            case Data::Chess::Piece::Knight:
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, -2ll },
                    { -2ll, -1ll },
                    { -2ll, 1ll  },
                    { -1ll, 2ll  },
                    { 1ll,  2ll  },
                    { 2ll,  1ll  },
                    { 2ll,  -1ll },
                    { 1ll,  -2ll },
                });
                break;
            case Data::Chess::Piece::Bishop:
                moves.reserve((Data::Chess::BoardSize - 1) * 4);
                for (auto i = 1ll; i < Data::Chess::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,  i  },
                        { i,  -i },
                        { -i, -i },
                        { -i, i  },
                    });
                }
                break;
            case Data::Chess::Piece::Rook:
                moves.reserve((Data::Chess::BoardSize - 1) * 4);
                for (auto i = 1ll; i < Data::Chess::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,   0ll },
                        { -i,  0ll },
                        { 0ll, i   },
                        { 0ll, -i  },
                    });
                }
                break;
            case Data::Chess::Piece::Queen:
                // NOLINTNEXTLINE(readability-magic-numbers)
                moves.reserve((Data::Chess::BoardSize - 1) * 8);
                for (auto i = 1ll; i < Data::Chess::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,   i   },
                        { i,   -i  },
                        { -i,  -i  },
                        { -i,  i   },
                        { i,   0ll },
                        { -i,  0ll },
                        { 0ll, i   },
                        { 0ll, -i  },
                    });
                }
                break;
            case Data::Chess::Piece::King:
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, -1ll },
                    { -1ll, 0ll  },
                    { -1ll, 1ll  },
                    { 0ll,  1ll  },
                    { 1ll,  1ll  },
                    { 1ll,  0ll  },
                    { 1ll,  -1ll },
                    { 0ll,  -1ll },
                });
                break;
            default: break;
        }

        return moves;
    }

    auto GetMovesShogi(const Data::Shogi::Piece piece) -> std::vector<Model::Position>
    {
        std::vector<Model::Position> moves{};
        switch (piece) {
            case Data::Shogi::Piece::Pawn: moves.emplace_back(0ll, 1ll); break;
            case Data::Shogi::Piece::Lance:
                moves.reserve(Data::Shogi::BoardSize - 1);
                for (auto i = 1ll; i < Data::Shogi::BoardSize; ++i) {
                    moves.emplace_back(0ll, i);
                }
                break;
            case Data::Shogi::Piece::Knight:
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, 2ll },
                    { 1ll,  2ll }
                });
                break;
            case Data::Shogi::Piece::SilverGeneral:
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, -1ll },
                    { -1ll, 1ll  },
                    { 0ll,  1ll  },
                    { 1ll,  1ll  },
                    { 1ll,  -1ll },
                    { 0ll,  -1ll },
                });
                break;
            case Data::Shogi::Piece::Bishop:
                moves.reserve((Data::Shogi::BoardSize - 1) * 4);
                for (auto i = 1ll; i < Data::Shogi::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,  i  },
                        { i,  -i },
                        { -i, -i },
                        { -i, i  },
                    });
                }
                break;
            case Data::Shogi::Piece::Rook:
                moves.reserve((Data::Shogi::BoardSize - 1) * 4);
                for (auto i = 1ll; i < Data::Shogi::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,   0ll },
                        { -i,  0ll },
                        { 0ll, i   },
                        { 0ll, -i  },
                    });
                }
                break;
            case Data::Shogi::Piece::King:
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, -1ll },
                    { -1ll, 0ll  },
                    { -1ll, 1ll  },
                    { 0ll,  1ll  },
                    { 1ll,  1ll  },
                    { 1ll,  0ll  },
                    { 1ll,  -1ll },
                    { 0ll,  -1ll },
                });
                break;
            case Data::Shogi::Piece::PromotedPawn:
            case Data::Shogi::Piece::PromotedLance:
            case Data::Shogi::Piece::PromotedKnight:
            case Data::Shogi::Piece::PromotedSilver:
            case Data::Shogi::Piece::GoldGeneral:
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, 0ll  },
                    { -1ll, 1ll  },
                    { 0ll,  1ll  },
                    { 1ll,  1ll  },
                    { 1ll,  0ll  },
                    { 0ll,  -1ll },
                });

                break;
            case Data::Shogi::Piece::DragonHorse:
                moves.reserve(((Data::Shogi::BoardSize - 1) * 4) + 4);
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, 0ll  },
                    { 0ll,  1ll  },
                    { 1ll,  0ll  },
                    { 0ll,  -1ll },
                });
                for (auto i = 1ll; i < Data::Shogi::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,  i  },
                        { i,  -i },
                        { -i, -i },
                        { -i, i  },
                    });
                }
                break;
            case Data::Shogi::Piece::Dragon:
                moves.reserve(((Data::Shogi::BoardSize - 1) * 4) + 4);
                moves.append_range(std::vector<Model::Position>{
                    { -1ll, -1ll },
                    { -1ll, 1ll  },
                    { 1ll,  1ll  },
                    { 1ll,  -1ll },
                });
                for (auto i = 1ll; i < Data::Shogi::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { i,   0ll },
                        { -i,  0ll },
                        { 0ll, i   },
                        { 0ll, -i  },
                    });
                }
                break;
        }
        return moves;
    }

    auto GetMovesIntrDraughts(const Data::IntrDraughts::Piece piece) -> std::vector<Model::Position>
    {
        std::vector<Model::Position> moves{};
        switch (piece) {
            case Data::IntrDraughts::Piece::Man:
                moves.append_range(std::vector<Model::Position>{
                    { -1, 1  },
                    { 1,  1  },

                    { -3, -3 },
                    { -3, 3  },
                    { 3,  3  },
                    { 3,  -3 },
                });
                break;
            case Data::IntrDraughts::Piece::King: {
                moves.reserve(((Data::IntrDraughts::BoardSize - 1) * 4));
                for (auto i = 1ll; i < Data::IntrDraughts::BoardSize; ++i) {
                    moves.append_range(std::vector<Model::Position>{
                        { -i, -i },
                        { -i, i  },
                        { i,  i  },
                        { i,  -i },
                    });
                }
            }
        }
        return moves;
    }

} // namespace

namespace Model {

    using namespace Data;

    Piece::Piece(PieceId pId, PieceColor color) :
        _id(pId),
        _game(ToGameId(pId)),
        _color(color)
    {
    }

    auto Piece::GetId() const -> PieceId { return _id; }

    auto Piece::GetColor() const -> PieceColor { return _color; }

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

    auto Piece::GetMoves() -> std::vector<Position>
    {
        return std::visit(Util::Visit::Overloaded{ [](Chess::Piece arg) { return GetMovesChess(arg); },
                                                   [](Shogi::Piece arg) { return GetMovesShogi(arg); },
                                                   [](IntrDraughts::Piece arg) { return GetMovesIntrDraughts(arg); } },
                          _id);
    }
} // namespace Model
