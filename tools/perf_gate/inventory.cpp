// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The public run-time surface, by reflection: every function or function
// template (and operator) of the public namespaces, and every public member
// function of the public class templates, one line per scope and name. Namespace q
// holds the number's functions and the units'; "units" lists those declared in the
// units headers (include/q/units/), "num" the others.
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
#include <string_view>

namespace q::units // a text reads its units in q::units
{
  inline constexpr auto e1 = basis_vector<"e1", geometric<+1>>;
  inline constexpr auto e2 = basis_vector<"e2", geometric<+1>>;
}

namespace {
using num = q::id<q::key{q::grid{{0, 100}, q::per<16>}}>;
using qty = q::id<"[0..100] [m]">;
using pt  = q::id<"[0..400] [K] @absolute_zero">;
using cur = q::cursor<q::id<"[0..10]">>;
using rng = q::num_range<q::id<"[0..10]">>;
using mv  = q::multivector<q::id<"[0..10]">, q::id<"[0..10] [e1*e2]">>;

enum class part { all, number, units };

// Whether m is declared in a units header.
consteval bool in_units(std::meta::info m) {
    return std::string_view{std::meta::source_location_of(m).file_name()}.contains("/units/");
}

template <std::meta::info Scope, bool Members, part Part = part::all>
void print(const char* scope) {
    std::vector<std::string> names;
    template for (constexpr auto m :
                  std::define_static_array(std::meta::members_of(Scope, std::meta::access_context::current()))) {
        if constexpr ((std::meta::is_function_template(m) || std::meta::is_function(m)) &&
                      (Part == part::all || in_units(m) == (Part == part::units)))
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
    print<^^q, false, part::number>("num");
    print<^^q::math, false>("math");
    print<^^q, false, part::units>("units");
    print<^^q::formats, false>("formats");
    print<^^num, true>("num::member");
    print<^^qty, true>("quantity::member");
    print<^^pt, true>("point::member");
    print<^^cur, true>("cursor::member");
    print<^^rng, true>("range::member");
    print<^^mv, true>("multivector::member");
}
