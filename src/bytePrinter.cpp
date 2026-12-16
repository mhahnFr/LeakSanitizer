/*
 * LeakSanitizer - Small library showing information about lost memory.
 *
 * Copyright (C) 2022 - 2026  mhahnFr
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

#include "bytePrinter.hpp"

#include <iomanip>
#include <sstream>

#include "lsanMisc.hpp"
#include "behaviour/getBehaviour.hpp"

namespace lsan {
/** Represents exactly 1 EiB. Needed for the calculations as starting point. */
static constexpr inline unsigned long long exabyte = 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL;
/** An array of the byte entities, going from EiB to single bytes.           */
static constexpr inline const char* sizes[] { "EiB", "PiB", "TiB", "GiB", "MiB", "KiB", "B" };

auto bytesToString(const unsigned long long amount) -> std::string {
    if (!behaviour::getBehaviour().humanPrint() || amount == 0) [[unlikely]] {
        return std::format("{} B", amount);
    }
    auto multiplier = exabyte;
    for (auto i = 0ZU; i < std::size(sizes); ++i, multiplier /= 1024) {
        if (multiplier <= amount) {
            return getTracker().withIgnorationResult(false, [&] {
                return std::format("{:.{}f} {}", double(amount) / double(multiplier), multiplier == 1 ? 0 : 2, sizes[i]);
            });
        }
    }
    return std::format("{} B", amount);
}
}
