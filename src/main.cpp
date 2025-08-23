#include "Controller/board.hpp"
#include "Core/Controller/piece.hpp"
#include "Data/game.hpp"
#include "Model/game.hpp"
#include <iostream>

/**
 * @brief Main entry point for the application.
 * @return int Returns 0 on success.
 */
auto main() -> int
{
    Model::Game game(Data::GameId::Chess);
    auto*       pPlayerWhite = game.GetPlayer(Data::PieceColor::White);
    auto*       pPlayerBlack = game.GetPlayer(Data::PieceColor::Black);
    Controller::Board::PlacePieces(game.GetBoard(), pPlayerWhite->GetPieces(), pPlayerWhite->GetColor());
    Controller::Board::PlacePieces(game.GetBoard(), pPlayerBlack->GetPieces(), pPlayerBlack->GetColor());
    auto validMoves = Controller::Piece::GetValidMoves(game.GetBoard(), game.GetBoard().ReadField(0, 1));
    std::cout << "Valid moves for piece at (0, 1):\n";
    for (auto& move : validMoves) {
        std::cout << " - " << move.GetX() << ", " << move.GetY() << "\n";
    }

    for (auto i = 0ul; i < game.GetBoard().GetWidth(); ++i) {
        std::cout << " " << (char)('A' + game.GetBoard().GetWidth() - 1 - i) << " |";
        for (auto j = 0ul; j < game.GetBoard().GetWidth(); ++j) {
            auto field = game.GetBoard().GetField(j, i);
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
