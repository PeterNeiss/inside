// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "units_text_other.hpp"

#include <q/units/io.hpp>

namespace q::units::units_text_other {
std::expected<dollars, q::error> parse_dollars(std::string_view text) { return q::parse<dollars>(text); }
} // namespace q::units::units_text_other
