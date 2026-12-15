#pragma once

#include <cassert>

namespace ctp
{
    /// Returns `v` limited to the range [lo, hi].
    ///
    /// Returns `lo` if `v < lo`, `hi` if `hi < v`, otherwise `v`.
    /// Returns by value, so the result never refers to an argument
    /// (unlike std::clamp, which returns a reference).
    ///
    /// Precondition: !(hi < lo). Violating it is a programming error:
    /// checked by assert in debug builds; in release builds the
    /// result is unspecified.
    ///
    /// Requires: T is copyable and supports operator<.
    template <typename T>
    T clamp(const T& v, const T& lo, const T& hi)
    {
        assert(!(hi < lo) && "'lo' value is greater than 'hi' value");

        if (v < lo)
            return lo;
        if (hi < v)
            return hi;

        return v;
    }
} // namespace ctp
