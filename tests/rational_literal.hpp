// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The tests' literal of the library's exact 64-bit fraction: 0.1_r is detail::rational{1, 10}.
// It reads the library's literal grammar (detail::parse_number); detail::rational is no part of the user API,
// so neither is the literal: the tests name it as an oracle and to reach every internal path.
#ifndef LIBQ_TESTS_RATIONAL_LITERAL_HPP
#define LIBQ_TESTS_RATIONAL_LITERAL_HPP

#include <q/id.hpp>

namespace q::test {
template <char... Chars>
consteval detail::rational operator""_r() {
    constexpr char                  src[] = {Chars..., '\0'};
    constexpr detail::parsed_number r{detail::parse_number(src, src + sizeof...(Chars))};
    static_assert(!detail::octal_literal<Chars...>(), "_r: a leading 0 makes an octal literal");
    static_assert(r.Fail == detail::parse_fail::none, "_r: the value is no 64-bit rational");
    return r.Value;
}
} // namespace q::test

namespace q {
using detail::rational;
using test::operator""_r;
} // namespace q

#endif // LIBQ_TESTS_RATIONAL_LITERAL_HPP
