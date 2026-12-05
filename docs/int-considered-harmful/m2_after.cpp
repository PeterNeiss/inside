// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Worked migration, part 2, after: counts are a dimension of their own.
// (raw - offset) / gain is an exact voltage, rounded once onto millivolts,
// and comparing a reading with a voltage does not compile.

#include <iostream>

#include <q/id/io.hpp>
#include <q/units.hpp>
#include <q/units/io.hpp>

using namespace q;

// ADC counts: a base dimension, its quantity and its unit (in q::units, where a type's text reads it).
namespace q::units
{
  inline constexpr auto cts = base_unit<"cts", "count">;
}

using reading    = id<"[0..4095] [cts]">;   // 12-bit ADC
using gain_t     = id<"[1000..1500] 1/1000 [cts/V]">;
using millivolts = id<"[-5000..5000] [mV] round_half_away">;

template <class A, class B>
concept comparable = requires(A a, B b) { a < b; };

int main()
{
  const reading                raw{2048, cts};
  const id<"[-64..64] [cts]">  offset{12, cts};
  const gain_t                 gain{1240.909_q, cts / si::volt};
  const millivolts             limit{2000, si::milli(si::volt)};

  // The gain excludes 0, so the quotient is a plain, exact voltage.
  auto       volts = (raw - offset) / gain;
  millivolts mv    = value_cast<millivolts>(volts);   // one rounding

  std::cout << "reading            = " << mv << "\n";
  std::cout << "over-voltage?      = " << (mv > limit ? "yes" : "no") << "\n";

  // `raw > limit` does not compile: counts are not volts.
  static_assert(!comparable<reading, millivolts>);
  return 0;
}
