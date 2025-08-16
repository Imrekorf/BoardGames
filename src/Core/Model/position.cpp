#include "Model/position.hpp"

namespace Model {

    Position::Position(Axis valX, Axis valY)
    {
        SetX(valX);
        SetY(valY);
    }

    auto Position::GetX() const -> Axis { return _x; }

    auto Position::GetY() const -> Axis { return _y; }

    void Position::SetX(Axis valX) { _x = valX; }

    void Position::SetY(Axis valY) { _y = valY; }

    void Position::Set(Axis valX, Axis valY) { *this = Position(valX, valY); }

} // namespace Model
