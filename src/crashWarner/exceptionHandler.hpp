/*
 * LeakSanitizer - Small library showing information about lost memory.
 *
 * Copyright (C) 2023 - 2026  mhahnFr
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

#ifndef crashWarner_exceptionHandler_hpp
#define crashWarner_exceptionHandler_hpp

#include "../utils/definitions.hpp"

#ifndef LSAN_OS_DEFINED
# error Unknown operating system
#endif

#ifdef LSAN_OS_MACOS
# include <objc/objc.h>
#endif

namespace lsan::crashWarner {
/**
 * @brief Handles the current exception pointer that is available.
 *
 * Terminates the linked application.
 */
[[noreturn]] void exceptionHandler() noexcept;

/**
 * @brief Handles the terminating exception created by @c mh_tryCatch .
 *
 * Terminates the linked application.
 */
[[noreturn]] void mhExceptionHandler() noexcept;

#ifdef LSAN_OS_MACOS
/**
 * @brief Handles the uncaught exception thrown using the Objective-C runtime.
 *
 * Terminates the linked application.
 *
 * @param exception the thrown exception object
 */
[[noreturn]] void objcExceptionHandler(id exception) noexcept;
#endif
}

#endif /* crashWarner_exceptionHandler_hpp */
