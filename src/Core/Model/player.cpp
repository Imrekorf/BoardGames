/**
 * @file player.cpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-14
 * @copyright 2025 Imre Korf.
 */

#include "Model/player.hpp"
#include <vector>

namespace Model {
    Player::Player(Data::PlayerColor color, std::vector<Piece> pieces) :
        _color(color),
        _pieces(std::move(pieces))
    {
    }

    auto Player::GetColor() const -> Data::PlayerColor { return _color; }

    auto Player::GetPieces() const -> const std::vector<Piece>& { return _pieces; }
} // namespace Model
