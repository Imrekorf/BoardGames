/**
 * @file board.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Controller/board.hpp"
#include "Util/overloaded.hpp"
#include <stdexcept>

namespace Controller {

    void Board::PlaceChessPieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color)
    {
        struct {
            unsigned int pawns;
            unsigned int rooks;
            unsigned int knights;
            unsigned int bishops;
            bool         king;
            bool         queen;
        } placed = {};

        if (pieces.size() != Data::Chess::PieceCount) {
            throw std::runtime_error("Invalid number of chess pieces for initial placement");
        }
        if (board.GetWidth() != Data::Chess::BoardSize) {
            throw std::runtime_error("Invalid chess board size");
        }

        // NOLINTBEGIN(readability-magic-numbers)
        unsigned int kingRow = color == Data::PlayerColor::White ? 0 : 7;
        unsigned int pawnRow = color == Data::PlayerColor::White ? 1 : 6;

        for (const auto& piece : pieces) {
            switch (std::get<Data::Chess::Piece>(piece.GetId())) {
                case Data::Chess::Piece::Pawn:
                    if (placed.pawns >= Data::Chess::PawnCount) {
                        throw std::runtime_error("Too many pawns placed");
                    }
                    board.GetField(pawnRow, placed.pawns).SetPiece(piece);
                    placed.pawns++;

                    break;
                case Data::Chess::Piece::Rook:
                    if (placed.rooks >= Data::Chess::RookCount) {
                        throw std::runtime_error("Too many rooks placed");
                    }
                    board.GetField(kingRow, placed.rooks > 0 ? 7 : 0).SetPiece(piece);
                    placed.rooks++;

                    break;
                case Data::Chess::Piece::Knight:
                    if (placed.knights >= Data::Chess::KnightCount) {
                        throw std::runtime_error("Too many knights placed");
                    }
                    board.GetField(kingRow, placed.knights > 0 ? 6 : 1).SetPiece(piece);
                    placed.knights++;
                    break;
                case Data::Chess::Piece::Bishop:
                    if (placed.bishops >= Data::Chess::BishopCount) {
                        throw std::runtime_error("Too many bishops placed");
                    }
                    board.GetField(kingRow, placed.bishops > 0 ? 5 : 2).SetPiece(piece);
                    placed.bishops++;
                    break;
                case Data::Chess::Piece::Queen:
                    if (placed.queen) {
                        throw std::runtime_error("Queen has already been placed");
                    }
                    board.GetField(kingRow, 3).SetPiece(piece);
                    placed.queen = true;

                    break;
                case Data::Chess::Piece::King:
                    if (placed.king) {
                        throw std::runtime_error("King has already been placed");
                    }
                    board.GetField(kingRow, 4).SetPiece(piece);
                    placed.king = true;

                    break;
            }
        }

        // NOLINTEND(readability-magic-numbers)
    }

    void Board::PlaceShogiPieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color)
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
        unsigned int pawnRow   = color == Data::PlayerColor::White ? 2 : 6;
        unsigned int dragonRow = color == Data::PlayerColor::White ? 1 : 7;
        unsigned int kingRow   = color == Data::PlayerColor::White ? 0 : 8;

        for (const auto& piece : pieces) {
            switch (std::get<Data::Shogi::Piece>(piece.GetId())) {
                case Data::Shogi::Piece::Pawn:
                    if (placed.pawns >= Data::Shogi::PawnCount) {
                        throw std::runtime_error("Too many pawns placed");
                    }
                    board.GetField(pawnRow, placed.pawns).SetPiece(piece);

                    placed.pawns++;
                    break;
                case Data::Shogi::Piece::Rook:
                    if (placed.rook) {
                        throw std::runtime_error("Rook has already been placed");
                    }

                    board.GetField(dragonRow, color == Data::PlayerColor::White ? 7 : 1).SetPiece(piece);
                    placed.rook = true;

                    break;
                case Data::Shogi::Piece::Bishop:
                    if (placed.bishop) {
                        throw std::runtime_error("Bishop has already been placed");
                    }

                    board.GetField(dragonRow, color == Data::PlayerColor::White ? 1 : 7).SetPiece(piece);
                    placed.bishop = true;

                    break;
                case Data::Shogi::Piece::Lance:
                    if (placed.lances >= Data::Shogi::LanceCount) {
                        throw std::runtime_error("Too many lances placed");
                    }
                    board.GetField(kingRow, placed.lances > 0 ? 8 : 0).SetPiece(piece);
                    placed.lances++;
                    break;
                case Data::Shogi::Piece::Knight:
                    if (placed.knights >= Data::Shogi::KnightCount) {
                        throw std::runtime_error("Too many knights placed");
                    }
                    board.GetField(kingRow, placed.knights > 0 ? 7 : 1).SetPiece(piece);
                    placed.knights++;
                    break;
                case Data::Shogi::Piece::SilverGeneral:
                    if (placed.silvers >= Data::Shogi::SilverCount) {
                        throw std::runtime_error("Too many silvers placed");
                    }
                    board.GetField(kingRow, placed.silvers > 0 ? 6 : 2).SetPiece(piece);
                    placed.silvers++;
                    break;
                case Data::Shogi::Piece::GoldGeneral:
                    if (placed.golds >= Data::Shogi::GoldCount) {
                        throw std::runtime_error("Too many golds placed");
                    }
                    board.GetField(kingRow, placed.golds > 0 ? 5 : 3).SetPiece(piece);
                    placed.golds++;
                    break;
                case Data::Shogi::Piece::King:
                    if (placed.king) {
                        throw std::runtime_error("King has already been placed");
                    }
                    board.GetField(kingRow, 4).SetPiece(piece);
                    placed.king = true;

                    break;
                default: throw std::runtime_error("Invalid Shogi piece type in initial placement");
            }
        }
        // NOLINTEND(readability-magic-numbers)
    }

    void Board::PlaceIntrDraughtsPieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color)
    {
        auto rowI = 0ull;
        auto colJ = 0ull;

        if (pieces.size() != board.GetWidth() / 2 * 4) {
            throw std::runtime_error("Invalid number of draughts pieces for initial placement");
        }
        if (board.GetWidth() != Data::IntrDraughts::BoardSize) {
            throw std::runtime_error("Invalid draughts board size");
        }

        rowI = color == Data::PlayerColor::White ? 0 : board.GetWidth() - 1;
        colJ = static_cast<decltype(colJ)>(color == Data::PlayerColor::White);

        for (const auto& piece : pieces) {
            if (std::get<Data::IntrDraughts::Piece>(piece.GetId()) != Data::IntrDraughts::Piece::Man) {
                throw std::runtime_error("Invalid draughts piece type in initial placement");
            }

            if (colJ >= board.GetWidth()) {
                rowI = (color == Data::PlayerColor::White ? rowI + 1 : rowI - 1);
                colJ = static_cast<decltype(colJ)>(0 == (rowI & 1));
            }

            board.GetField(rowI, colJ).SetPiece(piece);
            colJ += 2;
        }
    }

    void Board::PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color)
    {
        if (pieces.empty()) {
            throw std::runtime_error("No pieces provided for placement");
        }
        std::visit(Util::Visit::Overloaded{ [&](Data::Chess::Piece) { PlaceChessPieces(board, pieces, color); },
                                            [&](Data::Shogi::Piece) { PlaceShogiPieces(board, pieces, color); },
                                            [&](Data::IntrDraughts::Piece) { PlaceIntrDraughtsPieces(board, pieces, color); } },
                   pieces.front().GetId());
    }
} // namespace Controller
