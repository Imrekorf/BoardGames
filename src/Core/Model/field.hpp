/**
 * @file Field.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#include "Model/piece.hpp"
#include "Model/position.hpp"
#include <optional>

namespace Model {
    /**
     * @class Field
     * @brief Represents a field (square) on the chess board.
     */
    class Field {
        Position     _position; ///< The position of the field on the board.
        const Piece* _piece;    ///< The piece occupying the field, if any.

    public:
        /**
         * @brief Constructs a new Field object
         * @param[in] pos The position of the field.
         */
        Field(Position pos = {});

        /**
         * @brief Gets the position of the field.
         * @return The position of the field.
         */
        [[nodiscard]] auto GetPosition() const -> Position;

        /**
         * @brief Gets the piece occupying the field (if any).
         * @return The optional piece.
         */
        [[nodiscard]] auto GetPiece() const -> std::optional<Piece>;

        /**
         * @brief Checks if the field is occupied by a piece.
         * @return true if the field has a piece, false otherwise.
         */
        [[nodiscard]] auto HasPiece() const -> bool;

        /**
         * @brief Sets the piece occupying the field.
         * @param[in] piece The piece to place on the field.
         */
        void SetPiece(const Piece& piece);

        /**
         * @brief Clears the piece occupying the field, if any.
         */
        void ClearPiece();
    };
} // namespace Model
