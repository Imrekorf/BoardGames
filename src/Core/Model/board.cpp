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
        for (Axis i = 0; i < size; ++i) {
            std::vector<Field> row;
            row.reserve(size);
            for (Axis j = 0; j < size; ++j) {
                row.emplace_back(Position{ i, j }); // Assuming Field has a constructor that takes row and column
            }
            _rows.push_back(row);
        }
    }

    Board::~Board()
    {
        _rows.clear();
        _rows.shrink_to_fit();
    }

    auto Board::GetField(Axis row, Axis column) -> Field& { return _rows.at(row).at(column); }

    auto Board::GetWidth() const -> size_t { return _rows.size(); }

} // namespace Model
