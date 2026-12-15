#pragma once

#include <type_traits>

namespace ctp
{
    template <typename T, typename U>
    std::common_type_t<T, U> max_of(T a, U b)
    {
        static_assert(!((std::is_integral_v<T> && std::is_integral_v<U>) &&
                        (std::is_signed_v<T> != std::is_signed_v<U>)),
                      "max_of: cannot mix signed and unsigned integers; "
                      "convert one argument explicitly");

        if (a > b)
            return a;

        return b;
    }
} // namespace ctp
