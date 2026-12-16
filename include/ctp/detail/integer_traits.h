#pragma once

#include <type_traits>

namespace ctp::detail
{
    template <typename T, typename U>
    inline constexpr bool is_mixed_signedness_v =
        (std::is_integral_v<T> && std::is_integral_v<U>) &&
        (std::is_signed_v<T> != std::is_signed_v<U>);
} // namespace ctp::detail
