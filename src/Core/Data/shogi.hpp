/**
 * @file shogi.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

#include "Data/piece.hpp"
#include <array>
#include <string>

namespace Data::Shogi {

    /**
     * @brief Enum for shogi piece types.
     */
    enum class Piece : char {
        Pawn,           ///< Pawn
        Lance,          ///< Lance
        Knight,         ///< Knight
        SilverGeneral,  ///< Silver General
        GoldGeneral,    ///< Gold General
        Bishop,         ///< Bishop
        Rook,           ///< Rook
        King,           ///< King
        PromotedPawn,   ///< Promoted Pawn
        PromotedLance,  ///< Promoted Lance
        PromotedKnight, ///< Promoted Knight
        PromotedSilver, ///< Promoted Silver
        DragonHorse,    ///< Promoted Bishop (Dragon Horse)
        Dragon          ///< Promoted Rook (Dragon)
    };

    enum Constants : char {
        BoardSize      = 9,  ///< Size of the board
        PlayerCount    = 2,  ///< Number of players
        PawnCount      = 9,  ///< Number of pawns.
        LanceCount     = 2,  ///< Number of lances.
        KnightCount    = 2,  ///< Number of knights.
        SilverCount    = 2,  ///< Number of silver generals.
        GoldCount      = 2,  ///< Number of gold generals.
        BishopCount    = 1,  ///< Number of bishops.
        RookCount      = 1,  ///< Number of rooks.
        KingCount      = 1,  ///< Number of kings.
        PieceTypeCount = 14, ///< Number of shogi piece types.
        /// @brief Total number of shogi pieces.
        PieceCount     = PawnCount + LanceCount + KnightCount + SilverCount + GoldCount + BishopCount + RookCount + KingCount,
    };

    /**
     * @brief List containing all pieces for a shogi game
     */
    constexpr auto GamePieceList = std::array<Piece, PieceCount>{
        Piece::Pawn,        Piece::Pawn, Piece::Pawn,        Piece::Pawn,          Piece::Pawn,   Piece::Pawn,   Piece::Pawn,
        Piece::Pawn,        Piece::Pawn, Piece::Bishop,      Piece::Rook,          Piece::Lance,  Piece::Knight, Piece::SilverGeneral,
        Piece::GoldGeneral, Piece::King, Piece::GoldGeneral, Piece::SilverGeneral, Piece::Knight, Piece::Lance,
    };

    /**
     * @brief Lookup table for shogi piece scores.
     * @details Source: https://shogishack.net/pages/assess-the-situation/valie-of-pieces.html
     */
    constexpr std::array<std::pair<Piece, PieceScore>, PieceTypeCount> PieceScoreLookup = {
        std::pair{ Piece::Pawn,           1u  },
        std::pair{ Piece::Lance,          3u  },
        std::pair{ Piece::Knight,         4u  },
        std::pair{ Piece::SilverGeneral,  5u  },
        std::pair{ Piece::GoldGeneral,    6u  },
        std::pair{ Piece::Bishop,         8u  },
        std::pair{ Piece::Rook,           9u  },
        std::pair{ Piece::King,           0u  },
        std::pair{ Piece::PromotedPawn,   7u  },
        std::pair{ Piece::PromotedLance,  6u  },
        std::pair{ Piece::PromotedKnight, 6u  },
        std::pair{ Piece::PromotedSilver, 6u  },
        std::pair{ Piece::DragonHorse,    10u },
        std::pair{ Piece::Dragon,         11u }
    };

    /**
     * @brief Lookup table for shogi piece names.
     */
    constexpr std::array<std::string, PieceTypeCount> PieceNameLookup = {
        "Pawn", "Lance",         "Knight",         "Silver General",  "Gold General", "Bishop", "Rook",
        "King", "Promoted Pawn", "Promoted Lance", "Promoted Silver", "Dragon Horse", "Dragon",
    };
} // namespace Data::Shogi
