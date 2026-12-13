#pragma once

namespace ctp
{
    template <typename T>
    T max_of(T a, T b)
    {
        if (a > b)
            return a;

        return b;
    }
} // namespace ctp
