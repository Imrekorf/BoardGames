/**
 * @file board.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Model/field.hpp"
#include <vector>

namespace Model {

    /**
     * @class Board
     * @brief Represents the chess board and manages its pieces.
     */
    class Board {
    private:
        std::vector<std::vector<Field>> _rows; ///< Board rows.
    public:
        /**
         * @brief Constructor.
         * @param[in] size The size of the board (e.g., 8 for an 8x8 board).
         */
        Board(size_t size);

        /**
         * @brief Destroy the Board object
         */
        ~Board();

        /**
         * @brief Get the Field
         *
         * @param[in] column The vertical position of the field
         * @param[in] row The horizontal position of the field
         * @return Field& the field
         */
        [[nodiscard]] auto GetField(size_t column, size_t row) -> Field&;

        /**
         * @brief Get the Field
         * @param[in] pos The position of the field
         * @return Field& the field
         */
        [[nodiscard]] auto GetField(Position pos) -> Field&;

        /**
         * @brief Read the Field
         * @param[in] column The vertical position of the field
         * @param[in] row The horizontal position of the field
         * @return const Field& the field
         */
        [[nodiscard]] auto ReadField(size_t column, size_t row) const -> const Field&;

        /**
         * @brief Read the Field
         * @param[in] pos The position of the field
         * @return const Field& the field
         */
        [[nodiscard]] auto ReadField(Position pos) const -> const Field&;

        /**
         * @brief Get the Width of the board
         * @return size_t the number of board columns
         */
        [[nodiscard]] auto GetWidth() const -> size_t;

        /**
         * @brief Get the Height of the board
         * @return size_t the number of board rows
         */
        [[nodiscard]] auto GetHeight() const -> size_t;
    };
} // namespace Model
