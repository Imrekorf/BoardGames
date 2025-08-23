/**
 * @file chess.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#include "Controller/Game/chess.hpp"
#include "Controller/board.hpp"
#include <vector>

namespace Controller::Game {
    void Chess::PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PieceColor color)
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
        unsigned int kingRow = color == Data::PieceColor::White ? 0 : 7;
        unsigned int pawnRow = color == Data::PieceColor::White ? 1 : 6;

        for (const auto& piece : pieces) {
            switch (std::get<Data::Chess::Piece>(piece.GetId())) {
                case Data::Chess::Piece::Pawn:
                    if (placed.pawns >= Data::Chess::PawnCount) {
                        throw std::runtime_error("Too many pawns placed");
                    }
                    board.GetField(placed.pawns, pawnRow).SetPiece(piece);
                    placed.pawns++;

                    break;
                case Data::Chess::Piece::Rook:
                    if (placed.rooks >= Data::Chess::RookCount) {
                        throw std::runtime_error("Too many rooks placed");
                    }
                    board.GetField(placed.rooks > 0 ? 7 : 0, kingRow).SetPiece(piece);
                    placed.rooks++;

                    break;
                case Data::Chess::Piece::Knight:
                    if (placed.knights >= Data::Chess::KnightCount) {
                        throw std::runtime_error("Too many knights placed");
                    }
                    board.GetField(placed.knights > 0 ? 6 : 1, kingRow).SetPiece(piece);
                    placed.knights++;
                    break;
                case Data::Chess::Piece::Bishop:
                    if (placed.bishops >= Data::Chess::BishopCount) {
                        throw std::runtime_error("Too many bishops placed");
                    }
                    board.GetField(placed.bishops > 0 ? 5 : 2, kingRow).SetPiece(piece);
                    placed.bishops++;
                    break;
                case Data::Chess::Piece::Queen:
                    if (placed.queen) {
                        throw std::runtime_error("Queen has already been placed");
                    }
                    board.GetField(3, kingRow).SetPiece(piece);
                    placed.queen = true;

                    break;
                case Data::Chess::Piece::King:
                    if (placed.king) {
                        throw std::runtime_error("King has already been placed");
                    }
                    board.GetField(4, kingRow).SetPiece(piece);
                    placed.king = true;

                    break;
            }
        }

        // NOLINTEND(readability-magic-numbers)
    }

    auto Chess::IsDiagonalMovement(const Model::Position& oldPos, const Model::Position& newPos) -> bool
    {
        return std::abs(oldPos.GetX() - newPos.GetX()) == std::abs(oldPos.GetY() - newPos.GetY());
    }

    auto Chess::IsStraightMovement(const Model::Position& oldPos, const Model::Position& newPos) -> bool
    {
        return oldPos.GetX() == newPos.GetX() || oldPos.GetY() == newPos.GetY();
    }

    auto Chess::HasPieceInBetween(const Model::Board& board, const Model::Position& oldPos, const Model::Position& newPos) -> bool
    {
        auto deltaX = std::abs(oldPos.GetX() - newPos.GetX());
        auto deltaY = std::abs(oldPos.GetY() - newPos.GetY());
        for (auto i = 1; i < deltaX || i < deltaY; ++i) {
            auto tempX = static_cast<size_t>(oldPos.GetX());
            auto tempY = static_cast<size_t>(oldPos.GetY());
            if (deltaX > 0) {
                tempX = static_cast<size_t>(oldPos.GetX() + (i * (newPos.GetX() > oldPos.GetX() ? 1 : -1)));
            }
            if (deltaY > 0) {
                tempY = static_cast<size_t>(oldPos.GetY() + (i * (newPos.GetY() > oldPos.GetY() ? 1 : -1)));
            }
            if (board.ReadField(tempX, tempY).HasPiece()) {
                return true; // Piece found
            }
        }
        return false; // No piece found
    }

    auto Chess::IsCheck(const Model::Board& board, const Model::Position& kingPosition, Data::PieceColor kingColor) -> bool
    {
        if (!board.ReadField(kingPosition).HasPiece() || board.ReadField(kingPosition).GetPiece()->GetColor() != kingColor ||
            std::get<Data::Chess::Piece>(board.ReadField(kingPosition).GetPiece()->GetId()) != Data::Chess::Piece::King)
        {
            throw std::runtime_error("Invalid king position for mate check");
        }

        // check surrounding fields for pieces of opposite color
        for (Model::Axis dx = -1; dx <= 1; ++dx) {
            for (Model::Axis dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) {
                    continue; // skip the king's own position
                }
                auto checkPos = kingPosition + Model::Position(dx, dy);
                if (Controller::Board::IsValidPosition(board, checkPos)) {
                    const auto& checkField = board.ReadField(checkPos);
                    if (checkField.HasPiece() && checkField.GetPiece()->GetColor() != kingColor) {
                        // check if piece can move to king's position
                        if (MoveIsValid(board, *checkField.GetPiece(), checkPos, kingPosition)) {
                            return true; // Found a piece that can attack the king
                        }
                    }
                }
            }
        }

        // check for Knight movements
        for (Model::Axis dx = -2; dx <= 2; ++dx) {
            for (Model::Axis dy = -2; dy <= 2; ++dy) {
                if ((std::abs(dx) == 2 && std::abs(dy) == 1) || (std::abs(dx) == 1 && std::abs(dy) == 2)) {
                    auto checkPos = kingPosition + Model::Position(dx, dy);
                    if (Controller::Board::IsValidPosition(board, checkPos)) {
                        const auto& checkField = board.ReadField(checkPos);
                        if (checkField.HasPiece() && checkField.GetPiece()->GetColor() != kingColor &&
                            std::get<Data::Chess::Piece>(checkField.GetPiece()->GetId()) == Data::Chess::Piece::Knight)
                        {
                            return true; // Found a knight that can attack the king
                        }
                    }
                }
            }
        }

        // check for bishops, rooks and queens
        for (Model::Axis dx = -static_cast<Model::Axis>(board.GetWidth()) + 1; dx < static_cast<Model::Axis>(board.GetWidth()); ++dx) {
            for (Model::Axis dy = -static_cast<Model::Axis>(board.GetHeight()) + 1; dy < static_cast<Model::Axis>(board.GetHeight()); ++dy) {
                if ((dx == 0 && dy == 0) || (dx != dy && dx != 0 && dy != 0)) {
                    continue; // skip the king's own position
                }
                auto checkPos = kingPosition + Model::Position(dx, dy);
                if (Controller::Board::IsValidPosition(board, checkPos)) {
                    const auto& checkField = board.ReadField(checkPos);
                    if (checkField.HasPiece() && checkField.GetPiece()->GetColor() != kingColor) {
                        // check if piece can move to king's position
                        if (MoveIsValid(board, *checkField.GetPiece(), checkPos, kingPosition)) {
                            return true; // Found a piece that can attack the king
                        }
                    }
                }
            }
        }

        return false;
    }

    auto Chess::IsMate(const Model::Board& board, const Model::Position& kingPosition, Data::PieceColor kingColor) -> bool
    {
        if (!board.ReadField(kingPosition).HasPiece() || board.ReadField(kingPosition).GetPiece()->GetColor() != kingColor ||
            std::get<Data::Chess::Piece>(board.ReadField(kingPosition).GetPiece()->GetId()) != Data::Chess::Piece::King)
        {
            throw std::runtime_error("Invalid king position for mate check");
        }

        // check if surrounding fields result in mate
        for (Model::Axis dx = -1; dx <= 1; ++dx) {
            for (Model::Axis dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) {
                    continue; // skip the king's own position
                }
                auto newPos = kingPosition + Model::Position(dx, dy);
                if (Controller::Board::IsValidPosition(board, newPos)) {
                    if (MoveIsValid(board, Model::Piece(Data::Chess::Piece::King, kingColor), kingPosition, newPos)) {
                        // Check if the king can move to the new position without being in check
                        if (!IsCheck(board, newPos, kingColor)) {
                            return false; // Found a valid move, not in mate
                        }
                    }
                }
            }
        }

        return true;
    }

    auto Chess::MoveIsValid(const Model::Board& board, const Model::Piece& piece, const Model::Position& oldPos, const Model::Position& newPos)
        -> bool
    {
        if (newPos.GetX() < 0 || newPos.GetX() >= static_cast<Model::Axis>(board.GetWidth()) || newPos.GetY() < 0 ||
            newPos.GetY() >= static_cast<Model::Axis>(board.GetHeight()))
        {
            return false; // Move is out of bounds
        }

        if (oldPos == newPos) {
            return false; // No movement
        }

        const auto& targetField = board.ReadField(newPos);

        if (targetField.HasPiece() && targetField.GetPiece()->GetColor() == piece.GetColor()) {
            return false; // Can't capture own piece
        }

        switch (std::get<Data::Chess::Piece>(piece.GetId())) {
            case Data::Chess::Piece::Pawn:
                if (oldPos.GetX() != newPos.GetX()) {
                    // check if newPos has a piece of opposite color to capture
                    return targetField.HasPiece() && targetField.GetPiece()->GetColor() != piece.GetColor();
                } else {
                    auto deltaY = std::abs(oldPos.GetY() - newPos.GetY());

                    // NOLINTNEXTLINE(readability-magic-numbers)
                    if (deltaY == 2 && oldPos.GetY() == (piece.GetColor() == Data::PieceColor::White ? 1 : 6)) {
                        // Pawn can move two squares forward from its starting position, only if there is no piece in front of it
                        return !targetField.HasPiece() &&
                               !board
                                    .ReadField(static_cast<size_t>(oldPos.GetX()),
                                               static_cast<size_t>(oldPos.GetY() + (piece.GetColor() == Data::PieceColor::White ? 1 : -1)))
                                    .HasPiece();
                    }

                    if (deltaY == 1) {
                        return !targetField.HasPiece();
                    }

                    return false;
                }
                break;
            case Data::Chess::Piece::Rook:
                // Check straight movement and no pieces in between
                return IsStraightMovement(oldPos, newPos) && !HasPieceInBetween(board, oldPos, newPos);
            case Data::Chess::Piece::Knight: {
                // Check that knight moves in an L shape and doesn't hit one of it's own
                auto deltaX = std::abs(oldPos.GetX() - newPos.GetX());
                auto deltaY = std::abs(oldPos.GetY() - newPos.GetY());
                return ((deltaX == 2 && deltaY == 1) || (deltaX == 1 && deltaY == 2)) &&
                       static_cast<bool>(targetField.HasPiece() ^ (targetField.GetPiece()->GetColor() == piece.GetColor()));
            }
            case Data::Chess::Piece::Bishop:
                // Check diagonal movement and no pieces in between
                return IsDiagonalMovement(oldPos, newPos) && !HasPieceInBetween(board, oldPos, newPos);
            case Data::Chess::Piece::Queen:
                // check if there is no piece in between
                return (IsStraightMovement(oldPos, newPos) || IsDiagonalMovement(oldPos, newPos)) && !HasPieceInBetween(board, oldPos, newPos);
            case Data::Chess::Piece::King:
                // King can move one square in any direction
                // TODO: check that the move does not cause a check. (possibly do this in an another function for highlighting)
                return (std::abs(oldPos.GetX() - newPos.GetX()) <= 1 && std::abs(oldPos.GetY() - newPos.GetY()) <= 1);
            default: return false;
        }
    }

} // namespace Controller::Game
