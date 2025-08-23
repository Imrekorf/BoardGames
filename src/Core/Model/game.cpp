/**
 * @file game.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Model/game.hpp"
#include "Data/game.hpp"
#include <algorithm>

using namespace Data;

namespace {

    constexpr auto GetSize(GameId game) -> size_t
    {
        switch (game) {
            case GameId::Chess:        return Chess::BoardSize;
            case GameId::IntrDraughts: return IntrDraughts::BoardSize;
            case GameId::Shogi:        return Shogi::BoardSize;
            default:                   return 0;
        }
    }

    constexpr auto GetPlayerCount(GameId game) -> size_t
    {
        switch (game) {
            case GameId::Chess:        return Chess::PlayerCount;
            case GameId::IntrDraughts: return IntrDraughts::PlayerCount;
            case GameId::Shogi:        return Shogi::PlayerCount;
            default:                   return 0;
        }
    }

    constexpr auto GetPieceList(GameId game, Data::PieceColor color) -> std::vector<Model::Piece>
    {
        std::vector<Model::Piece> ret;
        switch (game) {
            case GameId::Chess:
                std::ranges::for_each(Chess::GamePieceList.begin(), Chess::GamePieceList.end(), [&](auto piece) {
                    ret.emplace_back(Model::Piece(piece, color));
                });
                break;
            case GameId::IntrDraughts:
                for (auto i = 0ul; i < IntrDraughts::BoardSize / 2 * 4; ++i) {
                    ret.emplace_back(IntrDraughts::Piece::Man, color);
                }
                break;
            case GameId::Shogi:
                std::ranges::for_each(Shogi::GamePieceList.begin(), Shogi::GamePieceList.end(), [&](auto piece) {
                    ret.emplace_back(Model::Piece(piece, color));
                });
                break;
            default: return {};
        }
        return ret;
    }
} // namespace

namespace Model {
    Game::Game(GameId game) :
        _board(GetSize(game))
    {
        for (size_t i = 0; i < GetPlayerCount(game); ++i) {
            auto   pieceList = GetPieceList(game, static_cast<Data::PieceColor>(i));
            Player newPlayer{ static_cast<PieceColor>(i), std::move(pieceList) };
            _players.emplace_back(std::move(newPlayer));
        }
    }

    auto Game::GetPlayer(Data::PieceColor color) -> Player*
    {
        for (auto& player : _players) {
            if (player.GetColor() == color) {
                return &player;
            }
        }
        return nullptr;
    }

    auto Game::GetBoard() -> Board& { return _board; }
} // namespace Model
