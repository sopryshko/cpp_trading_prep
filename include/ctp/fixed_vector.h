#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <memory>
#include <new>

namespace ctp
{
    template <typename T, std::size_t N>
    class FixedVector
    {
      public:
        FixedVector() : size_(0) {}

        // Deleted until a proper element-by-element copy is written:
        // a byte copy would destroy elements twice
        // Copy constructor
        FixedVector(const FixedVector&) = delete;
        // Copy assignment operator
        FixedVector& operator=(const FixedVector&) = delete;

        ~FixedVector()
        {
            // Destroy in reverse order of construction (last element first),
            // matching how C++ destroys array elements
            for (std::size_t remaining = size_; remaining > 0; --remaining)
                std::destroy_at(element(remaining - 1));
        }

        std::size_t size() const
        {
            return size_;
        }

        static constexpr std::size_t capacity()
        {
            return N;
        }

        void push_back(const T& value)
        {
            assert((size_ < N) && "push_back: vector is full");
            std::construct_at(slot(size_), value);
            ++size_;
        }

        void pop_back()
        {
            assert((size_ > 0) && "pop_back: vector is empty");
            std::destroy_at(element(size_ - 1));
            --size_;
        }

        // Read-write access for non-const objects
        T& operator[](std::size_t index)
        {
            assert((index < size_) && "operator[]: index is out of range");
            return *element(index);
        }

        // Read-only access for const objects
        const T& operator[](std::size_t index) const
        {
            assert((index < size_) && "operator[]: index is out of range");
            return *element(index);
        }

      private:
        alignas(T) std::array<std::byte, sizeof(T) * N> storage_;
        std::size_t size_;

        T* element(std::size_t index)
        {
            return std::launder(slot(index));
        }

        const T* element(std::size_t index) const
        {
            return std::launder(slot(index));
        }

        T* slot(std::size_t index)
        {
            std::byte* byte_slot = storage_.data() + index * sizeof(T);
            return reinterpret_cast<T*>(byte_slot);
        }

        const T* slot(std::size_t index) const
        {
            const std::byte* byte_slot = storage_.data() + index * sizeof(T);
            return reinterpret_cast<const T*>(byte_slot);
        }
    };
} // namespace ctp
