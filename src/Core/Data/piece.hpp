/**
 * @file pieces.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#include <array>
#include <variant>

#pragma once

namespace Data {
    /**
     * @brief Enum for chess piece types.
     */
    enum class ChessPiece : char {
        Pawn,   ///< Pawn
        Knight, ///< Knight
        Bishop, ///< Bishop
        Rook,   ///< Rook
        Queen,  ///< Queen
        King,   ///< King
    };
    /// @brief Number of chess piece types.
    static constexpr auto ChessPieceTypeCount = 6ul;

    /**
     * @brief Enum for shogi piece types.
     */
    enum class ShogiPiece : char {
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
        PromotedSilver, ///< Promoted Silver
        DragonHorse,    ///< Promoted Bishop (Dragon Horse)
        Dragon          ///< Promoted Rook (Dragon)
    };
    /// @brief Number of shogi piece types.
    static constexpr auto ShogiPieceTypeCount = 13ul;

    /**
     * @brief Enum for checkers piece types.
     */
    enum class CheckersPiece : char {
        Man,  ///< Man
        King, ///< King
    };

    /// @brief Number of checkers piece types.
    static constexpr auto CheckersPieceTypeCount = 2ul;

    /**
     * @brief Variant type for any supported piece type.
     */
    using PieceId = std::variant<ChessPiece, ShogiPiece, CheckersPiece>;

    /**
     * @brief Type for piece score values.
     */
    using PieceScore = unsigned int;

    /**
     * @brief Lookup table for chess piece scores.
     */
    static constexpr std::array<std::pair<ChessPiece, PieceScore>, ChessPieceTypeCount> ChessPieceScoreLookup = {
        std::pair{ ChessPiece::Pawn,   1u },
        std::pair{ ChessPiece::Knight, 3u },
        std::pair{ ChessPiece::Bishop, 3u },
        std::pair{ ChessPiece::Rook,   5u },
        std::pair{ ChessPiece::Queen,  9u },
        std::pair{ ChessPiece::King,   0u }
    };

    /**
     * @brief Lookup table for shogi piece scores.
     * @details Source: https://shogishack.net/pages/assess-the-situation/valie-of-pieces.html
     */
    static constexpr std::array<std::pair<ShogiPiece, PieceScore>, ShogiPieceTypeCount> ShogiPieceScoreLookup = {
        std::pair{ ShogiPiece::Pawn,           1u  },
        std::pair{ ShogiPiece::Lance,          3u  },
        std::pair{ ShogiPiece::Knight,         4u  },
        std::pair{ ShogiPiece::SilverGeneral,  5u  },
        std::pair{ ShogiPiece::GoldGeneral,    6u  },
        std::pair{ ShogiPiece::Bishop,         8u  },
        std::pair{ ShogiPiece::Rook,           9u  },
        std::pair{ ShogiPiece::King,           0u  },
        std::pair{ ShogiPiece::PromotedPawn,   7u  },
        std::pair{ ShogiPiece::PromotedLance,  6u  },
        std::pair{ ShogiPiece::PromotedSilver, 6u  },
        std::pair{ ShogiPiece::DragonHorse,    10u },
        std::pair{ ShogiPiece::Dragon,         11u }
    };

    /**
     * @brief Lookup table for checkers piece scores.
     */
    static constexpr std::array<std::pair<CheckersPiece, PieceScore>, CheckersPieceTypeCount> CheckersPieceScoreLookup = {
        std::pair{ CheckersPiece::Man,  1u },
        std::pair{ CheckersPiece::King, 1u }
    };
} // namespace Data
