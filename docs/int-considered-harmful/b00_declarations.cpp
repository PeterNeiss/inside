// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The two layers at a glance: quantities whose number is a num. A
// percentage, money in euros and cents, an angle in degrees that converts
// to radians, a sample rate, a distance and a height.

#include <iostream>

#include <q/id/io.hpp>
#include <q/units.hpp>
#include <q/units/io.hpp>
#include <q/units/math.hpp>

using namespace q;

// Units of our own, in q::units, where a type's text reads them: a currency,
// samples per second. The catalogue has the per cent.
namespace q::units
{
  inline constexpr auto euro = base_unit<"EUR", "currency">;
  inline constexpr auto cent = unit<"ct", 0.01_q * euro>;
  inline constexpr auto sps  = unit<"SPS", one / si::second, {.kind = isq::frequency}>;
} // namespace q::units

using pct         = id<"[0..100] [%]">;
using money       = id<"[0..1'000'000] 1/100 [EUR] round_half_away">;
using angle       = id<"[0..359] [deg] wrap">;   // modular
using rad_number  = id<"[0..7] 1/10'000 round_half_away">;
using deg_number  = id<"[0..360] 1/100 round_half_away">;
using sample_rate = id<"[0..192'000] [SPS]">;
using trip        = id<"[0..500] 1/1000 [km]">;
using height      = id<"[0..9000] [m]{height}">;

int main()
{
  // A number goes in with its unit named.
  std::cout << "pct          = " << pct{42, percent} << "\n";
  const money price{19.99, euro};
  std::cout << "money        = " << price << " = " << price.in(cent) << "\n";
  std::cout << "angle        = " << angle{370, si::degree} << "   (370° wraps)\n";
  // Degrees <-> radians is a factor of pi: exact, then rounded once.
  auto rad = value_cast<si::radian, rad_number>(angle{90, si::degree});
  auto deg = value_cast<si::degree, deg_number>(id<"[0..6] [rad]">{1, si::radian});
  std::cout << "90° in rad   = " << rad << "\n";
  std::cout << "1 rad in deg = " << deg << "\n";
  std::cout << "sample_rate  = " << sample_rate{48'000, sps} << "\n";
  const trip t{12.5, si::kilo(si::metre)};
  std::cout << "trip         = " << t << " = " << t.in(si::metre) << "\n";
  std::cout << "height       = " << height{8849, si::metre} << "\n";
  return 0;
}
