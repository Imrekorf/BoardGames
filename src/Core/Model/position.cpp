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

    auto Position::operator+(const Position& other) const -> Position { return { _x + other._x, _y + other._y }; }

    auto Position::operator-(const Position& other) const -> Position { return { _x - other._x, _y - other._y }; }

    auto Position::operator==(const Position& other) const -> bool { return _x == other._x && _y == other._y; }

    auto Position::operator!=(const Position& other) const -> bool { return !(*this == other); }

    auto Position::operator+=(const Position& other) -> Position&
    {
        _x += other._x;
        _y += other._y;
        return *this;
    }

    auto Position::operator-=(const Position& other) -> Position&
    {
        _x -= other._x;
        _y -= other._y;
        return *this;
    }
} // namespace Model
