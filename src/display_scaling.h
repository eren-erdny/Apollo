#pragma once

#include <cstdint>
#include <limits>

namespace proc {
  // Keep the requested mode if either scaled dimension cannot fit the session.
  // Floating-point percentages can lose two pixels after even alignment
  // (800 * 1.05f can truncate to 839, then align to 838).
  inline bool scale_display(int &width, int &height, int percent) {
    if (percent == 100) {
      return true;
    }

    if (percent <= 0 || width <= 0 || height <= 0) {
      return false;
    }

    const auto scaled_width = static_cast<std::int64_t>(width) * percent / 100;
    const auto scaled_height = static_cast<std::int64_t>(height) * percent / 100;
    constexpr auto max_dimension = (std::numeric_limits<int>::max)();
    if (scaled_width < 2 || scaled_height < 2 ||
        scaled_width > max_dimension || scaled_height > max_dimension) {
      return false;
    }

    width = static_cast<int>(scaled_width) & ~1;
    height = static_cast<int>(scaled_height) & ~1;
    return true;
  }
}  // namespace proc
