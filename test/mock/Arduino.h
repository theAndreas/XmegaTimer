// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The part of the Arduino core that Utl takes, for the tests on the host:
 * __FlashStringHelper, F(), Print and Stream. The host has no separate flash,
 * so a text "in flash" is a text in RAM here. Extend it as the library comes
 * to use more of the core.
 */

#ifndef XMEGATIMER_TEST_MOCK_ARDUINO_H_
#define XMEGATIMER_TEST_MOCK_ARDUINO_H_

#include <stddef.h>
#include <stdint.h>
#include <string.h>  // The core includes it, for memset() and memcpy()

// The core's name, reserved as it is: Utl takes this very type.
class __FlashStringHelper;  // NOLINT(bugprone-reserved-identifier)

// The core's macros, as it defines them.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define PSTR(text) (text)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define F(text) (reinterpret_cast<__FlashStringHelper const*>(PSTR(text)))

// As the core's Print: write() is what a derived class provides, print()
// what Utl calls. Copied and moved as the core's is, by the compiler.
class Print {  // NOLINT(cppcoreguidelines-special-member-functions)
 public:
  virtual ~Print() = default;

  virtual size_t write(uint8_t c) = 0;

  size_t print(__FlashStringHelper const* text);
  size_t print(char const* text);
  size_t print(char c) { return write(static_cast<uint8_t>(c)); }
  size_t print(unsigned int number);
  size_t println();
};

// As the core's Stream, which Utl's reader of commands takes, so that
// <Utl.h> compiles: what a derived class provides.
class Stream : public Print {
 public:
  virtual int available() = 0;
  virtual int read() = 0;
  virtual int peek() = 0;
};

#endif  // XMEGATIMER_TEST_MOCK_ARDUINO_H_
