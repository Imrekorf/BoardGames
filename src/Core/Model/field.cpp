/**
 * @file Field.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#include "Model/field.hpp"

namespace Model {

    Field::Field(Position pos) :
        _position(pos),
        _piece(nullptr)
    {
    }

    auto Field::GetPosition() const -> Position { return _position; }

    auto Field::GetPiece() const -> std::optional<Piece> { return nullptr != _piece ? std::make_optional(*_piece) : std::nullopt; }

    auto Field::HasPiece() const -> bool { return nullptr != _piece; }

    void Field::SetPiece(const Piece& piece) { _piece = &piece; }

    void Field::ClearPiece() { _piece = nullptr; }

} // namespace Model
