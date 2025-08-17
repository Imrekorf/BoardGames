/**
 * @file draughts.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/piece.hpp"
#include <array>
#include <string>

namespace Data::IntrDraughts {
    /**
     * @brief Enum for draughts piece types.
     */
    enum class Piece : char {
        Man,  ///< Man
        King, ///< King
    };

    enum Constants : char {
        BoardSize      = 10ul, ///< Size of the board
        PlayerCount    = 2,    ///< Number of players
        /// @brief Number of draughts piece types.
        PieceTypeCount = 2ul,
    };

    /**
     * @brief Lookup table for Draughts piece scores.
     */
    constexpr std::array<std::pair<Piece, PieceScore>, PieceTypeCount> PieceScoreLookup = {
        std::pair{ Piece::Man,  1u },
        std::pair{ Piece::King, 1u }
    };

    /**
     * @brief Lookup table for Draughts piece names.
     */
    constexpr std::array<std::string, PieceTypeCount> PieceNameLookup = { "Man", "King" };

} // namespace Data::IntrDraughts
