#pragma once

#include <type_traits>

#include "ctp/detail/integer_traits.h"

namespace ctp
{
    template <typename T, typename U>
    std::common_type_t<T, U> max_of(T a, U b)
    {
        static_assert(!detail::is_mixed_signedness_v<T, U>,
                      "max_of: cannot mix signed and unsigned integers; "
                      "convert one argument explicitly");

        if (a > b)
            return a;

        return b;
    }
} // namespace ctp
