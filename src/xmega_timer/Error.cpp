// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "xmega_timer/Error.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <utl/array.h>
#include <utl/error_group.h>
#include <utl/messages.h>
#include <utl/utility.h>

namespace xmega_timer {

// NOLINTNEXTLINE(modernize-avoid-c-arrays): a text, coding-style.md T-20
constexpr char kErrorGroup[] PROGMEM = "xmega_timer";

constexpr utl::ErrorTable<Error> kErrors PROGMEM{kErrorGroup};

namespace {

constexpr char kTextNotBegun[] PROGMEM = "not begun";
constexpr char kTextBegunAlready[] PROGMEM = "begun already";
constexpr char kTextRunning[] PROGMEM = "running";
constexpr char kTextNotRunning[] PROGMEM = "not running";
constexpr char kTextNotStarted[] PROGMEM = "not started";
constexpr char kTextNotStopped[] PROGMEM = "not stopped";
constexpr char kTextPeriodOutOfRange[] PROGMEM = "period out of range";
constexpr char kTextDutyOutOfRange[] PROGMEM = "duty out of range";
constexpr char kTextNoCallback[] PROGMEM = "no callback";

// In the order of Error.
constexpr auto kMessages PROGMEM{utl::make_array(
    kTextNotBegun, kTextBegunAlready, kTextRunning, kTextNotRunning,
    kTextNotStarted, kTextNotStopped, kTextPeriodOutOfRange,
    kTextDutyOutOfRange, kTextNoCallback)};
static_assert(kMessages.size() == utl::to_underlying(Error::kCount),
              "Error.cpp: a text for each code of Error");

}  // namespace

void UseErrorMessages() {
  // The group by its name, a constant: a static whose initializer calls a
  // function would be initialized at run time, with a guard.
  static utl::Messages messages{utl::ErrorGroup{kErrorGroup}, kMessages};
  utl::UseMessages(messages);
}

}  // namespace xmega_timer
