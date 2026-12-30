// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Error, why a call of a timer was refused: the codes of the library's
 *        group of Utl's errors.
 */

#ifndef XMEGATIMER_SRC_XMEGA_TIMER_ERROR_H_
#define XMEGATIMER_SRC_XMEGA_TIMER_ERROR_H_

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/error_group.h>

namespace xmega_timer {

/*!
 * \brief Why a call of a timer did not do what it was asked: the codes of the
 *        library's group, `xmega_timer`.
 *
 * A call that can refuse returns a `utl::Status`, or a `utl::Result` where it
 * has a value to give, which holds one of these when it refuses. A code
 * converts to each of them by itself, so a sketch compares with it as it is:
 *
 * \code{.cpp}
 * if (xmega_timer::tcc5.SetPeriod(5000000u) ==
 *     xmega_timer::Error::kPeriodOutOfRange) {
 *   ...
 * }
 * \endcode
 *
 * An error prints as its code, `xmega_timer: 6`, and in words once the sketch
 * has called UseErrorMessages(). A call that refuses leaves the timer as it
 * was, unless its block says otherwise.
 */
enum class Error : uint8_t {
  kNotBegun,         /*!< Begin() has not been called. */
  kBegunAlready,     /*!< Begin() has been called already. */
  kRunning,          /*!< The timer runs already. */
  kNotRunning,       /*!< The timer does not run. */
  kNotStarted,       /*!< Begun, but not started by Start(). */
  kNotStopped,       /*!< The timer was not stopped by Stop(). */
  kPeriodOutOfRange, /*!< The period is not in range, see SetPeriod(). */
  kDutyOutOfRange,   /*!< The duty is above the largest, see EnablePwm(). */
  kNoCallback,       /*!< The callback is nullptr. */
  kCount             /*!< No code: the number of codes, for utl::ErrorTable. */
};

/*!
 * \brief The name of the group, `"xmega_timer"`, in flash; its address is the
 *        group.
 */
/*
 * A declaration of a text in a C array, as coding-style.md T-20 keeps one,
 * defined once in Error.cpp, as utl::ErrorGroup asks; there it is constexpr,
 * so it is initialized at compile time (M-4).
 */
// NOLINTNEXTLINE(modernize-avoid-c-arrays,bugprone-dynamic-static-initializers)
extern char const kErrorGroup[] PROGMEM;

/*!
 * \brief The entries of the codes, in flash: 3 bytes each, and one for kCount.
 */
// Initialized at compile time, as kErrorGroup is (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern utl::ErrorTable<Error> const kErrors PROGMEM;

/*!
 * \brief Returns the table of the codes, for the argument-dependent lookup by
 *        which a code converts to a `utl::Error`.
 */
constexpr utl::ErrorTable<Error> const& GetErrorTable(Error /*code*/) {
  return kErrors;
}

/*!
 * \brief Turns on the texts of the errors: from then on an error prints as
 *        `xmega_timer: period out of range`, not as `xmega_timer: 6`.
 *
 * \code{.cpp}
 * void setup() {
 *   Serial.begin(115200);
 *   xmega_timer::UseErrorMessages();
 *   utl::Status const status{xmega_timer::tcc5.Begin(5000000u)};
 *   status.PrintTo(Serial);  // xmega_timer: period out of range
 * }
 * \endcode
 *
 * Once is enough. A sketch that never calls it pays nothing for the texts.
 */
void UseErrorMessages();

}  // namespace xmega_timer

#endif  // XMEGATIMER_SRC_XMEGA_TIMER_ERROR_H_
