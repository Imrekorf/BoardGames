/**
 * @file piece.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-17
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Model/piece.hpp"
#include "Model/board.hpp"

namespace Controller {
    class Piece {
    public:
        static auto GetValidMoves(const Model::Board& board, const Model::Field& field) -> std::vector<Model::Position>;
    };
} // namespace Controller
