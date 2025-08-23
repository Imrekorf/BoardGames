/**
 * @file intrDraughts.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#include "Controller/Game/intrDraughts.hpp"
#include "intrDraughts.hpp"

namespace Controller::Game {
    void IntrDraughts::PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color)
    {
        auto rowI = 0ull;
        auto colJ = 0ull;

        if (pieces.size() != board.GetWidth() / 2 * 4) {
            throw std::runtime_error("Invalid number of draughts pieces for initial placement");
        }
        if (board.GetWidth() != Data::IntrDraughts::BoardSize) {
            throw std::runtime_error("Invalid draughts board size");
        }

        rowI = color == Data::PieceColor::White ? 0 : board.GetWidth() - 1;
        colJ = static_cast<decltype(colJ)>(color == Data::PieceColor::White);

        for (const auto& piece : pieces) {
            if (std::get<Data::IntrDraughts::Piece>(piece.GetId()) != Data::IntrDraughts::Piece::Man) {
                throw std::runtime_error("Invalid draughts piece type in initial placement");
            }

            if (colJ >= board.GetWidth()) {
                rowI = (color == Data::PieceColor::White ? rowI + 1 : rowI - 1);
                colJ = static_cast<decltype(colJ)>(0 == (rowI & 1));
            }

            board.GetField(colJ, rowI).SetPiece(piece);
            colJ += 2;
        }
    }

    auto IntrDraughts::MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldPos, const Model::Position& newPos)
        -> bool
    {
        // TODO: implement this
        (void)board;  // Unused parameter
        (void)piece;  // Unused parameter
        (void)oldPos; // Unused parameter
        (void)newPos; // Unused parameter
        return false;
    }
} // namespace Controller::Game
