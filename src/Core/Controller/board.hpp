/**
 * @file board.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include "Data/player.hpp"
#include "Model/board.hpp"
#include "Model/piece.hpp"
#include <vector>

namespace Controller {

    class Board {
        static void PlaceChessPieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color);
        static void PlaceShogiPieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color);
        static void PlaceIntrDraughtsPieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color);

    public:
        /**
         * @brief Place pieces on the board.
         *
         * @param[in, out] board The board to place pieces on.
         * @param[in] pieces The pieces to place on the board.
         * @param[in] color The color of the player
         */
        static void PlacePieces(Model::Board& board, const std::vector<Model::Piece>& pieces, Data::PlayerColor color);
    };
} // namespace Controller
