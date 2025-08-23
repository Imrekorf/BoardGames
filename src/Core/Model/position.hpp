/**
 * @file Position.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 * @brief Defines the Position class representing a coordinate on a 2D board.
 */

#pragma once

#include <__bit_reference>
#include <cstddef> // for size_t

namespace Model {

    /**
     * @brief Alias for the axis type used in Position.
     */
    using Axis = long long;

    /**
     * @class Position
     * @brief Represents a position on a 2D board using X and Y coordinates.
     */
    class Position {
    private:
        Axis _x = 0; ///< X coordinate
        Axis _y = 0; ///< Y coordinate

    public:
        /**
         * @brief Constructs a Position with given X and Y values.
         * @param[in] valX The X coordinate.
         * @param[in] valY The Y coordinate.
         */
        Position(Axis valX, Axis valY);
        /**
         * @brief Construct a new Position object
         * @details Default constructor for Position. Sets X and Y coordinates to 0.
         */
        Position() = default;

        /**
         * @brief Gets the X coordinate.
         * @return The X coordinate.
         */
        [[nodiscard]] auto GetX() const -> Axis;

        /**
         * @brief Gets the Y coordinate.
         * @return The Y coordinate.
         */
        [[nodiscard]] auto GetY() const -> Axis;

        /**
         * @brief Sets the X coordinate.
         * @param[in] valX The new X coordinate.
         */
        void SetX(Axis valX);

        /**
         * @brief Sets the Y coordinate.
         * @param[in] valY The new Y coordinate.
         */
        void SetY(Axis valY);

        /**
         * @brief Sets both X and Y coordinates.
         * @param[in] valX The new X coordinate.
         * @param[in] valY The new Y coordinate.
         */
        void Set(Axis valX, Axis valY);

        /**
         * @brief Adds two positions.
         * @param[in] other The other position to add.
         * @return Position The resulting position after addition.
         */
        auto operator+(const Position& other) const -> Position;
        /**
         * @brief Subtracts two positions.
         * @param[in] other The other position to subtract.
         * @return Position The resulting position after subtraction.
         */
        auto operator-(const Position& other) const -> Position;
        /**
         * @brief Compares two positions for equality.
         * @param[in] other The other position to compare.
         * @return true If the positions are equal.
         * @return false If the positions are not equal.
         */
        auto operator==(const Position& other) const -> bool;
        /**
         * @brief Compares two positions for inequality.
         * @param[in] other The other position to compare.
         * @return true If the positions are not equal.
         * @return false If the positions are equal.
         */
        auto operator!=(const Position& other) const -> bool;
        /**
         * @brief Adds two positions.
         * @param[in] other The other position to add.
         * @return Position& The resulting position after addition.
         */
        auto operator+=(const Position& other) -> Position&;
        /**
         * @brief Subtracts two positions.
         * @param[in] other The other position to subtract.
         * @return Position& The resulting position after subtraction.
         */
        auto operator-=(const Position& other) -> Position&;
    };

} // namespace Model
