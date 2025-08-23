/**
 * @file board.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Controller/board.hpp"
#include "Controller/Game/chess.hpp"
#include "Controller/Game/intrDraughts.hpp"
#include "Controller/Game/shogi.hpp"
#include "Util/overloaded.hpp"
#include <stdexcept>

namespace Controller {

    void Board::PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color)
    {
        if (pieces.empty()) {
            throw std::runtime_error("No pieces provided for placement");
        }
        std::visit(Util::Visit::Overloaded{ [&](Data::Chess::Piece) { Game::Chess::PlacePieces(board, pieces, color); },
                                            [&](Data::Shogi::Piece) { Game::Shogi::PlacePieces(board, pieces, color); },
                                            [&](Data::IntrDraughts::Piece) { Game::IntrDraughts::PlacePieces(board, pieces, color); } },
                   pieces.front().GetId());
    }

    auto Board::MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldPos, const Model::Position& newPos)
        -> bool
    {
        return std::visit(Util::Visit::Overloaded{
                              [&](Data::Chess::Piece) { return Game::Chess::MoveIsValid(board, piece, oldPos, newPos); },
                              [&](Data::Shogi::Piece) { return Game::Shogi::MoveIsValid(board, piece, oldPos, newPos); },
                              [&](Data::IntrDraughts::Piece) { return Game::IntrDraughts::MoveIsValid(board, piece, oldPos, newPos); } },
                          piece.GetId());
    }
} // namespace Controller
