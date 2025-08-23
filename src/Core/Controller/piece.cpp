/**
 * @file piece.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#include "Controller/piece.hpp"
#include "Controller/board.hpp"
#include <optional>
#include <vector>

namespace Controller {
    auto Piece::GetValidMoves(const Model::Board& board, const Model::Field& field) -> std::vector<Model::Position>
    {
        std::vector<Model::Position> validMoves{};

        auto piece = field.GetPiece();
        if (piece == std::nullopt) {
            return validMoves; // No piece on the field, no valid moves
        }

        auto allMoves = piece->GetMoves();
        for (const auto& move : allMoves) {
            if (Controller::Board::MoveIsValid(board, *piece, field.GetPosition(), field.GetPosition() + move)) {
                validMoves.push_back(move);
            }
        }
        return validMoves;
    }
} // namespace Controller
