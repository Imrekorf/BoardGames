/**
 * @file player.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

namespace Data {

    /**
     * @brief Represents the color of a player.
     */
    enum class PlayerColor : char {
        White = 0, ///< White player
        Black = 1, ///< Black player
    };
    /// @brief Number of player colors.
    static constexpr auto PlayerColorCount = 2ul;

} // namespace Data
