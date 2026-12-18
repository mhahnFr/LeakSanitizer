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

#ifndef suppression_FunctionNotFoundException_hpp
#define suppression_FunctionNotFoundException_hpp

#include <stdexcept>
#include <string>

namespace lsan::suppression {
/**
 * Represents an exception including information about the function that was
 * not found.
 */
class FunctionNotFoundException final: public std::runtime_error {
    /** The function name.    */
    const std::string functionName;
    /** The suppression name. */
    const std::string suppressionName;

public:
    /**
     * Constructs the exception using the given information.
     *
     * @param function the name of the function
     * @param suppressionName the name of the suppression
     */
    constexpr inline FunctionNotFoundException(const std::string_view function, const std::string_view suppressionName):
        std::runtime_error(std::format("Function '{}' not found for suppression '{}'", function, suppressionName)),
        functionName(function),
        suppressionName(suppressionName)
    {}

    /**
     * Returns the name of the function that was not found.
     *
     * @return the name of the function
     */
    [[nodiscard]] constexpr inline auto getFunctionName() const -> const std::string& {
        return functionName;
    }

    /**
     * Returns the name of the suppression which caused this exception.
     *
     * @return the name of the suppression
     */
    [[nodiscard]] constexpr inline auto getSuppressionName() const -> const std::string& {
        return suppressionName;
    }
};
}

#endif /* suppression_FunctionNotFoundException_hpp */
