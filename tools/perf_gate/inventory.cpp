// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The public run-time surface, by reflection: every function or function
// template (and operator) of the public namespaces, and every public member
// function of the public class templates, one line per scope and name.
// perfmap.py checks that each line maps to a family it generates kernels for.
//
// Build: g++-16 -std=c++26 -freflection -I include inventory.cpp
#include <q/id.hpp>
#include <q/id/formats.hpp>
#include <q/id/io.hpp>
#include <q/id/mdspan.hpp>
#include <q/id/random.hpp>
#include <q/math.hpp>
#include <q/math/integer.hpp>
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/io.hpp>
#include <q/units/math.hpp>
#include <q/units/mdspan.hpp>
#include <q/units/random.hpp>

#include <algorithm>
#include <cstdio>
#include <meta>
#include <string>
#include <vector>

namespace {
namespace bi             = q;
namespace units          = q;
using num                = q::id<q::key{q::grid{{0, 100}, bi::per<16>}}>;
using qty                = q::id<"[0..100] [m]">;
using pt                 = q::id<"[0..400] [K] @absolute_zero">;
using cur                = bi::cursor<q::id<"[0..10]">>;
using rng                = bi::inside_range<q::id<"[0..10]">>;
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<+1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<+1>>;
using mv                 = q::multivector<q::id<"[0..10]">, q::id<"[0..10] [e1*e2]">>;

template <std::meta::info Scope, bool Members>
void print(const char* scope) {
    std::vector<std::string> names;
    template for (constexpr auto m :
                  std::define_static_array(std::meta::members_of(Scope, std::meta::access_context::current()))) {
        if constexpr ((std::meta::is_function_template(m) || std::meta::is_function(m)))
            if constexpr (!Members || std::meta::is_public(m)) {
                if constexpr (std::meta::has_identifier(m)) {
                    if (!std::meta::identifier_of(m).starts_with("__"))
                        names.emplace_back(std::meta::identifier_of(m));
                } else if constexpr (std::meta::is_operator_function(m) || std::meta::is_operator_function_template(m))
                    names.emplace_back(std::string{"operator"} +
                                       std::string{std::meta::symbol_of(std::meta::operator_of(m))});
                else if constexpr (std::meta::is_constructor(m) || std::meta::is_constructor_template(m))
                    names.emplace_back("(constructor)");
                else if constexpr (std::meta::is_conversion_function(m) ||
                                   std::meta::is_conversion_function_template(m))
                    names.emplace_back("(conversion)");
            }
    }
    std::ranges::sort(names);
    names.erase(std::ranges::unique(names).begin(), names.end());
    for (const auto& n : names)
        std::printf("%s %s\n", scope, n.c_str());
}
} // namespace

int main() {
    print<^^q, false>("inside");
    print<^^q::math, false>("math");
    print<^^q, false>("units");
    print<^^q::formats, false>("formats");
    print<^^num, true>("inside::member");
    print<^^qty, true>("quantity::member");
    print<^^pt, true>("point::member");
    print<^^cur, true>("cursor::member");
    print<^^rng, true>("range::member");
    print<^^mv, true>("multivector::member");
}
