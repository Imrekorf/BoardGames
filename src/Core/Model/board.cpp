/**
 * @file board.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#include "Model/board.hpp"
#include "Model/position.hpp"

namespace Model {

    Board::Board(size_t size)
    {
        _rows.reserve(size);
        for (size_t xPos = 0; xPos < size; ++xPos) {
            std::vector<Field> row;
            row.reserve(size);
            for (size_t yPos = 0; yPos < size; ++yPos) {
                row.emplace_back(Position{ static_cast<Model::Axis>(yPos),
                                           static_cast<Model::Axis>(xPos) }); // Assuming Field has a constructor that takes row and column
            }
            _rows.push_back(row);
        }
    }

    Board::~Board()
    {
        _rows.clear();
        _rows.shrink_to_fit();
    }

    auto Board::GetField(size_t column, size_t row) -> Field& { return _rows.at(row).at(column); }

    auto Board::GetField(Position pos) -> Field& { return GetField(static_cast<size_t>(pos.GetX()), static_cast<size_t>(pos.GetY())); }

    auto Board::ReadField(size_t column, size_t row) const -> const Field& { return _rows.at(row).at(column); }

    auto Board::ReadField(Position pos) const -> const Field& { return ReadField(static_cast<size_t>(pos.GetX()), static_cast<size_t>(pos.GetY())); }

    auto Board::GetWidth() const -> size_t { return _rows.empty() ? 0 : _rows.front().size(); }

    auto Board::GetHeight() const -> size_t { return _rows.size(); }

} // namespace Model
