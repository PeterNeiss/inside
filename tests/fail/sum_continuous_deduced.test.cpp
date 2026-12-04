// EXPECT: a continuous element has no deduced total type
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The deduced sum of a static mdspan needs a notched element.
#include <q/id.hpp>
#include <q/id/mdspan.hpp>

#include <array>

int main() {
    using namespace q;
    using ratio = id<"[0..1] <100>">;
    std::array<ratio, 2> r{};
    (void)sum(std::mdspan{r.data(), std::extents<std::size_t, 2>{}});
}
