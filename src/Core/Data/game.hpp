/**
 * @file game.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/chess.hpp"
#include "Data/intrDraughts.hpp"
#include "Data/shogi.hpp"
#include <variant>

namespace Data {
    /**
     * @brief Enumeration of game IDs.
     */
    enum class GameId : char {
        Chess,
        Shogi,
        IntrDraughts,
    };
    static constexpr auto GameCount = 3ul;

    /**
     * @brief Variant type for any supported piece type.
     */
    using PieceId = std::variant<Chess::Piece, Shogi::Piece, IntrDraughts::Piece>;
} // namespace Data
