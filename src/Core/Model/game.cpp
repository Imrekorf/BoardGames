/**
 * @file game.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Model/game.hpp"
#include "Data/game.hpp"
#include "piece.hpp"
#include <algorithm>

using namespace Data;

namespace {

    constexpr auto GetSize(GameId game) -> size_t
    {
        switch (game) {
            case GameId::Chess:    return ChessBoardSize;
            case GameId::Checkers: return CheckersBoardSize;
            case GameId::Shogi:    return ShogiBoardSize;
            default:               return 0;
        }
    }

    constexpr auto GetPlayerCount(GameId game) -> size_t
    {
        switch (game) {
            case GameId::Chess:    return ChessPlayerCount;
            case GameId::Checkers: return CheckersPlayerCount;
            case GameId::Shogi:    return ShogiPlayerCount;
            default:               return 0;
        }
    }

    constexpr auto GetPieceList(GameId game) -> std::vector<Model::Piece>
    {
        std::vector<Model::Piece> ret;
        switch (game) {
            case GameId::Chess:
                std::ranges::for_each(ChessPieceList.begin(), ChessPieceList.end(), [&](auto piece) { ret.emplace_back(Model::Piece(piece)); });
            case GameId::Checkers:
                std::ranges::for_each(CheckersPieceList.begin(), CheckersPieceList.end(), [&](auto piece) { ret.emplace_back(Model::Piece(piece)); });
            case GameId::Shogi:
                std::ranges::for_each(ShogiPieceList.begin(), ShogiPieceList.end(), [&](auto piece) { ret.emplace_back(Model::Piece(piece)); });
            default: return {};
        }
    }
} // namespace

namespace Model {
    Game::Game(GameId game) :
        _board(GetSize(game))
    {
        for (size_t i = 0; i < GetPlayerCount(game); ++i) {
            _players.emplace_back(static_cast<PlayerColor>(i), GetPieceList(game));
        }
    }
} // namespace Model
