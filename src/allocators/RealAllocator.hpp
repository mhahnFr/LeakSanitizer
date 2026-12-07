/*
 * LeakSanitizer - Small library showing information about lost memory.
 *
 * Copyright (C) 2024 - 2026  mhahnFr
 *
 * This file is part of the LeakSanitizer.
 *
 * The LeakSanitizer is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * The LeakSanitizer is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with the
 * LeakSanitizer, see the file LICENSE.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef allocators_RealAllocator_hpp
#define allocators_RealAllocator_hpp

#include <limits>

#include "../wrappers/realAlloc.hpp"

namespace lsan {
/**
 * This allocator uses the allocation functions of the namespace @c real .
 *
 * @tparam T the type to be allocated by this allocator
 */
template<typename T>
struct RealAllocator {
    /** The value type of this allocator.                   */
    using value_type = T;
    /** Indicates allocators of this type are always equal. */
    using is_always_equal = std::true_type;

    constexpr inline RealAllocator() = default;

    template<typename U>
    explicit constexpr inline RealAllocator(const RealAllocator<U>& /*unused*/) noexcept {}

    /**
     * Allocates and returns a block of memory fitting for the given amount of objects.
     *
     * @param n the amount of objects to be allocated
     * @return the allocated block
     * @throws std::bad_alloc if too many objects are requested or when the allocator failed to allocate
     */
    [[nodiscard]] static constexpr inline auto allocate(const std::size_t n) -> T* {
        if (n > std::numeric_limits<std::size_t>::max() / sizeof(T)) [[unlikely]] {
            throw std::bad_array_new_length();
        }

        auto* toReturn = real::malloc(n * sizeof(T));
        if (toReturn == nullptr) [[unlikely]] {
            throw std::bad_alloc();
        }
        return static_cast<T*>(toReturn);
    }

    /**
     * @brief Deallocates the given pointer.
     *
     * The given object amount is ignored.
     *
     * @param p the pointer to be deallocated
     */
    static constexpr inline void deallocate(T* p, std::size_t /*unused*/) noexcept {
        real::free(p);
    }

    template<typename U>
    constexpr inline auto operator==(const RealAllocator<U>& /*unused*/) const noexcept -> bool {
        return true;
    }

    template<typename U>
    constexpr inline auto operator!=(const RealAllocator<U>& /*unused*/) const noexcept -> bool {
        return false;
    }
};
}

#endif /* allocators_RealAllocator_hpp */
