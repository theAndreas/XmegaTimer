// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "xmega_timer/Error.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/error.h>
#include <utl/error_group.h>
#include <utl/result.h>
#include <utl/status.h>

#include <array>
#include <string>

#include "test/printers.h"

namespace xmega_timer {
namespace {

TEST(ErrorTest, NamesItsGroupXmegaTimer) {
  EXPECT_STREQ(kErrorGroup, "xmega_timer");
}

TEST(ErrorTest, PutsACodeIntoItsGroup) {
  utl::Error const error{Error::kPeriodOutOfRange};

  EXPECT_EQ(error.group(), utl::ErrorGroup{kErrorGroup});
  EXPECT_EQ(error.code(), 5u);
}

TEST(ErrorTest, MakesAStatusThatIsNotOk) {
  utl::Status const status{Error::kNotRunning};

  EXPECT_FALSE(status.IsOk());
  EXPECT_EQ(status, Error::kNotRunning);
  EXPECT_NE(status, Error::kNotStopped);
}

TEST(ErrorTest, MakesAResultWithoutAValue) {
  utl::Result<uint32_t> const result{Error::kNotBegun};

  EXPECT_FALSE(result.IsOk());
  EXPECT_EQ(result.status(), Error::kNotBegun);
}

TEST(ErrorTest, PrintsTheGroupAndTheNumberWhileTheTextsAreOff) {
  EXPECT_EQ(TextOf(Error::kPeriodOutOfRange), "xmega_timer: 5");
}

TEST(ErrorTest, HasATextForEachCodeOnceTheTextsAreOn) {
  // In the order of the codes.
  std::array<std::string, 8> const texts{
      "not begun",   "begun already",       "running",     "not running",
      "not stopped", "period out of range", "no callback", "duty out of range"};
  ASSERT_EQ(texts.size(), static_cast<size_t>(Error::kCount));

  UseErrorMessages();

  for (size_t code{0u}; code < texts.size(); code++) {
    EXPECT_EQ(TextOf(static_cast<Error>(code)), "xmega_timer: " + texts[code]);
  }
}

}  // namespace
}  // namespace xmega_timer
