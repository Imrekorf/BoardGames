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
         * @param[in] row The horizontal position of the field
         * @param[in] column The vertical position of the field
         * @return Field the field
         */
        [[nodiscard]] auto GetField(Axis row, Axis column) -> Field&;

        [[nodiscard]] auto GetWidth() const -> size_t;
    };
} // namespace Model
