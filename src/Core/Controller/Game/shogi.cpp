/**
 * @file shogi.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#include "Controller/Game/shogi.hpp"

namespace Controller::Game {
    void Shogi::PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color)
    {
        struct {
            unsigned int pawns;
            bool         rook;
            bool         bishop;
            unsigned int lances;
            unsigned int knights;
            unsigned int silvers;
            unsigned int golds;
            bool         king;
        } placed = {};

        if (pieces.size() != Data::Shogi::PieceCount) {
            throw std::runtime_error("Invalid number of shogi pieces for initial placement");
        }
        if (board.GetWidth() != Data::Shogi::BoardSize) {
            throw std::runtime_error("Invalid shogi board size");
        }

        // NOLINTBEGIN(readability-magic-numbers)
        unsigned int pawnRow   = color == Data::PieceColor::White ? 2 : 6;
        unsigned int dragonRow = color == Data::PieceColor::White ? 1 : 7;
        unsigned int kingRow   = color == Data::PieceColor::White ? 0 : 8;

        for (const auto& piece : pieces) {
            switch (std::get<Data::Shogi::Piece>(piece.GetId())) {
                case Data::Shogi::Piece::Pawn:
                    if (placed.pawns >= Data::Shogi::PawnCount) {
                        throw std::runtime_error("Too many pawns placed");
                    }
                    board.GetField(placed.pawns, pawnRow).SetPiece(piece);

                    placed.pawns++;
                    break;
                case Data::Shogi::Piece::Rook:
                    if (placed.rook) {
                        throw std::runtime_error("Rook has already been placed");
                    }

                    board.GetField(color == Data::PieceColor::White ? 7 : 1, dragonRow).SetPiece(piece);
                    placed.rook = true;

                    break;
                case Data::Shogi::Piece::Bishop:
                    if (placed.bishop) {
                        throw std::runtime_error("Bishop has already been placed");
                    }

                    board.GetField(color == Data::PieceColor::White ? 1 : 7, dragonRow).SetPiece(piece);
                    placed.bishop = true;

                    break;
                case Data::Shogi::Piece::Lance:
                    if (placed.lances >= Data::Shogi::LanceCount) {
                        throw std::runtime_error("Too many lances placed");
                    }
                    board.GetField(placed.lances > 0 ? 8 : 0, kingRow).SetPiece(piece);
                    placed.lances++;
                    break;
                case Data::Shogi::Piece::Knight:
                    if (placed.knights >= Data::Shogi::KnightCount) {
                        throw std::runtime_error("Too many knights placed");
                    }
                    board.GetField(placed.knights > 0 ? 7 : 1, kingRow).SetPiece(piece);
                    placed.knights++;
                    break;
                case Data::Shogi::Piece::SilverGeneral:
                    if (placed.silvers >= Data::Shogi::SilverCount) {
                        throw std::runtime_error("Too many silvers placed");
                    }
                    board.GetField(placed.silvers > 0 ? 6 : 2, kingRow).SetPiece(piece);
                    placed.silvers++;
                    break;
                case Data::Shogi::Piece::GoldGeneral:
                    if (placed.golds >= Data::Shogi::GoldCount) {
                        throw std::runtime_error("Too many golds placed");
                    }
                    board.GetField(placed.golds > 0 ? 5 : 3, kingRow).SetPiece(piece);
                    placed.golds++;
                    break;
                case Data::Shogi::Piece::King:
                    if (placed.king) {
                        throw std::runtime_error("King has already been placed");
                    }
                    board.GetField(4, kingRow).SetPiece(piece);
                    placed.king = true;

                    break;
                default: throw std::runtime_error("Invalid Shogi piece type in initial placement");
            }
        }
        // NOLINTEND(readability-magic-numbers)
    }

    auto Shogi::MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldpos, const Model::Position& newpos)
        -> bool
    {
        // TODO: implement this
        (void)board;  // Unused parameter
        (void)piece;  // Unused parameter
        (void)oldpos; // Unused parameter
        (void)newpos; // Unused parameter
        return false;
    }
} // namespace Controller::Game
