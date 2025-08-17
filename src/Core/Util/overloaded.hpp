/**
 * @file overloaded.hpp
 * @author Imre Korf (imre.korf@qce.nl)
 * @date 2025-08-16
 * @copyright 2025 Imre Korf.
 */

#pragma once

namespace Util::Visit {
    // Helper for std::visit with lambdas
    template<class... Ts> struct Overloaded : Ts... {
        using Ts::operator()...;
    };
    template<class... Ts> Overloaded(Ts...) -> Overloaded<Ts...>;
} // namespace Visit
