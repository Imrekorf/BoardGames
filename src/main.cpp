#include "Controller/board.hpp"
#include "Data/game.hpp"
#include "Data/player.hpp"
#include "Model/game.hpp"
#include <iostream>

/**
 * @brief Main entry point for the application.
 * @return int Returns 0 on success.
 */
auto main() -> int
{
    Model::Game game(Data::GameId::IntrDraughts);
    auto*       pPlayerWhite = game.GetPlayer(Data::PlayerColor::White);
    auto*       pPlayerBlack = game.GetPlayer(Data::PlayerColor::Black);
    Controller::Board::PlacePieces(game.GetBoard(), pPlayerWhite->GetPieces(), pPlayerWhite->GetColor());
    Controller::Board::PlacePieces(game.GetBoard(), pPlayerBlack->GetPieces(), pPlayerBlack->GetColor());

    for (auto i = 0ul; i < game.GetBoard().GetWidth(); ++i) {
        std::cout << " " << (char)('A' + game.GetBoard().GetWidth() - 1 - i) << " |";
        for (auto j = 0ul; j < game.GetBoard().GetWidth(); ++j) {
            auto field = game.GetBoard().GetField(i, j);
            auto piece = field.GetPiece();
            if (piece.has_value()) {
                std::cout << " " << piece->GetName()[0] << " |";
            } else {
                std::cout << "   |";
            }
        }
        std::cout << "\n";
        for (auto k = 0ul; k < game.GetBoard().GetWidth() + 1; ++k) {
            std::cout << "----";
        }
        std::cout << "\n";
    }

    std::cout << "   |";
    for (auto i = 0ul; i < game.GetBoard().GetWidth(); ++i) {
        std::cout << " " << (char)('1' + i) << " |";
    }

    return 0;
}
