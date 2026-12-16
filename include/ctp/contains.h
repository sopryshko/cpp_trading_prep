#pragma once

#include <ranges>

#include "ctp/detail/integer_traits.h"

namespace ctp
{
    template <typename Range, typename Value>
    bool contains(const Range& range, const Value& value)
    {
        using Element = std::ranges::range_value_t<Range>;
        static_assert(!detail::is_mixed_signedness_v<Element, Value>,
                      "contains: cannot mix signed and unsigned integers; "
                      "convert one argument explicitly");

        for (const auto& e : range)
            if (e == value)
                return true;

        return false;
    }
} // namespace ctp
