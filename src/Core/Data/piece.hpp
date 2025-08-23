/**
 * @file pieces.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

namespace Data {
    /**
     * @brief Represents the color of a piece.
     */
    enum class PieceColor : char {
        White = 0, ///< White piece
        Black = 1, ///< Black piece
    };
    /// @brief Number of piece colors.
    static constexpr auto PieceColorCount = 2ul;
    /**
     * @brief Type for piece score values.
     */
    using PieceScore                      = unsigned int;
} // namespace Data
