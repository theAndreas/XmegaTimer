# Open Issue List

What is planned for XmegaTimer, in the order it can be done. A pull request that works on an item
sets its status and links itself in the same PR; an item is `done` once that PR is merged. New
items go at the end with the next free number, so a number never changes meaning.

Status: `open`, `in progress`, `done`, `dropped` (with the reason in the item).

## Items

| # | Item | Depends on | Status | PR |
|---|------|------------|--------|----|
| 1 | On the template embedded-cpp-template | – | done | [#2](https://github.com/theAndreas/XmegaTimer/pull/2) |
| 2 | What the template is to take over from 1 | 1 | done | [#6](https://github.com/theAndreas/XmegaTimer/pull/6), [#8](https://github.com/theAndreas/XmegaTimer/pull/8) |
| 3 | A new prescaler waits for BOTTOM as the period does | 1 | done | [#3](https://github.com/theAndreas/XmegaTimer/pull/3) |
| 4 | Version 0.2.0: a namespace, constants for macros, the template's checks | 3 | done | [#7](https://github.com/theAndreas/XmegaTimer/pull/7) |
| 5 | Run on an ATxmega32E5 | 1 | open | |
| 6 | The API of AtmegaTimer where the timers are alike | 4 | done | [#15](https://github.com/theAndreas/XmegaTimer/pull/15), [#16](https://github.com/theAndreas/XmegaTimer/pull/16), [#17](https://github.com/theAndreas/XmegaTimer/pull/17), [#18](https://github.com/theAndreas/XmegaTimer/pull/18), [#19](https://github.com/theAndreas/XmegaTimer/pull/19), [#20](https://github.com/theAndreas/XmegaTimer/pull/20), [AtmegaTimer#36](https://github.com/theAndreas/AtmegaTimer/pull/36) |

### 1 On the template embedded-cpp-template

The checks, CI and the dev container from the copier template
[embedded-cpp-template](https://github.com/theAndreas/embedded-cpp-template), which the other
libraries share, so that a change to one reaches the others with `copier update`; the template's
roadmap names it R-2. The library layout 1.5, `src/` and `examples/`; GPL-3.0-or-later as the
licence, which XmegaTimer had none of; the default branch `main`.

The board is the ATxmega32E5 of XMegaForArduino 0.9.2, `XMegaForArduino:avr:xmega32e5`, from
its index on GitHub. Its platform brings no compiler: `prepare()` in `tools/project.sh`
installs `arduino:avr@1.8.8` beside it for its avr-gcc 7.3. simavr does not know the ATxmega E5,
so there is no SelfCheck.

The code keeps its API and its behaviour: clang-format once, the documentation of the API, and
what cpplint finds; `toPrescalerShift()` as one expression, as avr-gcc builds gnu++11. The groups
of clang-tidy that the code fails wait for 4, in `src/.clang-tidy` and `examples/.clang-tidy`.
Tests on the host against a mock of the registers of TC4 and TC5 hold what works today.

*Done when* `make check` passes, and flash and RAM of Basics on the ATxmega32E5 are those of
before, or differ by what a commit names.

### 2 What the template is to take over from 1

What bringing in XmegaTimer found in the template, for embedded-cpp-template:

- `tools/compile_examples.sh` let only the warnings of `cores/arduino/` pass; XMegaForArduino's
  core warns in `cores/xmega/`. XmegaTimer's copy lets any core's pass, `/cores/[^/]+/`. Since
  v0.8.0 the template checks the warnings in `tools/lib/arduino_cli.sh`, still against
  `cores/arduino/` alone, and XmegaTimer's filter is there. *Taken over* in v0.9.0
  ([embedded-cpp-template#74](https://github.com/theAndreas/embedded-cpp-template/pull/74)).
- The presets `sanitize` and `coverage` have no `ci-` twin, so a warning there does not fail
  `make check`: `-Wconversion` reported `toMicroseconds()` under the sanitizers only, and the
  check passed. *Taken over* in v0.9.0, with `ci-fuzz` as well ([embedded-cpp-template#75](https://github.com/theAndreas/embedded-cpp-template/pull/75)).
- A third-party core whose platform takes its compiler from another core's tools needs both;
  `prepare()` installs the second. `ARDUINO_CORE` could take a list instead. *Taken over* in
  v0.9.0 as an array ([embedded-cpp-template#76](https://github.com/theAndreas/embedded-cpp-template/pull/76)); `prepare()` is gone.
- `misc-include-cleaner.IgnoreHeaders` in `.clang-tidy` names the core's headers by
  `cores/arduino/` alone, as the warnings filter did; XMegaForArduino's lie in `cores/xmega/`.
  Whether that matters is open: XmegaTimer does not notice, as `examples/.clang-tidy` turns
  `misc-*` off until 0.2.0 (OIL 4), and on `Basics` the check reports the same, one `uint32_t` not
  included directly, whether any core is ignored or only `cores/arduino/`. *Reopened*: it does
  make one. With every check on for the examples (OIL 4), a sketch that uses `Serial` is told that
  no header provides it, as `Serial` comes from `cores/xmega/HardwareSerial.h`; the measurement on
  `Basics` was too narrow, as it used nothing of the core then. The template is to name any core's
  headers, `.*/cores/[^/]+/.*`, as it does for the warnings. *Taken over* in v0.10.0
  ([embedded-cpp-template#81](https://github.com/theAndreas/embedded-cpp-template/pull/81)).

### 3 A new prescaler waits for BOTTOM as the period does

`setPeriod()` on a running timer writes the period and the compare values to their buffers,
which the timer takes over at the next BOTTOM, but the new prescaler to CTRLA at once. Where the
prescaler changes, the rest of the current period counts at the new rate to the old TOP, so it
lasts up to 1024 times as long, or as short, as it would have, and the PWM with it. The README says that the
new period and its PWM start at the same BOTTOM, which holds only while the prescaler stays.

Shown by a test first, then the prescaler set from the overflow interrupt at that BOTTOM, or the
timer restarted where the prescaler changes; which, to decide with the fix.

*Decided:* the restart. It needs no interrupt, which a timer without a callback has off, no
second prescaler for `read()` until BOTTOM, and has no race with a BOTTOM in the middle of
`setPeriod()`; the interval of the change lasts what was counted of it plus the new period. A
stopped timer had the same fault through `resume()`: it is set back to 0 and stays stopped.

### 4 Version 0.2.0: a namespace, constants for macros, the template's checks

As AtmegaTimer and TimerTwo 2.0.0 did: the namespace `xmega_timer` in `src/xmega_timer/`, Google's
names, constants and `enum class` in place of `#define` and C enums, a `Status` of its own in
place of `StdReturnType` from `StandardTypes.h`, and the template's checks in full, so that
`src/.clang-tidy` and the exceptions of `examples/.clang-tidy` go. The behaviour stays; only the
API changes.

*Decided:*

- 0.2.0, not 2.0.0: 0.1.0 was never released, and before 1.0 a minor version may break the API.
  AtmegaTimer and TimerTwo took 2.0.0 as their code before had been a version 1 without a number.
- A timer is a global object, `xmega_timer::tcc4` and `xmega_timer::tcc5`, as
  `timer_two::timer2`; no `getInstance()`.
- `Error`, `Status` and `Result` of the library's own, as TimerTwo's and AtmegaTimer's, with the
  errors of this timer; no dependency on Utl.
- A clean break: no aliases of the old names. A sketch of 0.1.0 does not compile until it is
  changed, rather than behaving otherwise; the README has a table of the old and the new names.
- The switches stay macros, `XMEGATIMER_USE_TCC4` and `XMEGATIMER_USE_TCC5` as 0 or 1: they decide
  whether the library defines a timer's interrupt vector, which the core's `tone()` defines as
  well.

The code from before the template went with it: `src/` holds only `XmegaTimer.h`, and the
library lies in `src/xmega_timer/`, where the timer reads and writes every bit through `Bit`
(coding-style.md H-9) and `StandardTypes.h` with its `readBitGroup()` and `writeBitGroup()` is gone.
Before `Begin()` a call refuses with `Error::kNotBegun` or does nothing, as the timer may still be
the core's; in 0.1.0 most of them wrote into it.

### 5 Run on an ATxmega32E5

XmegaTimer was never run on the chip. An example that checks itself on the board, the periods,
the PWM on PC4 and PC5 and `Read()`, and its output in the README; with TCC4 as well, in a sketch
without `tone()`.

### 6 The API of AtmegaTimer where the timers are alike

XmegaTimer 0.2.0 and AtmegaTimer 0.4.0 (its `PhaseCorrectPwm`) share their form: a class template
over traits, global timers, `Begin()`, `SetPeriod()`, `Start()`, `Resume()`, `AttachInterrupt()`,
`DetachInterrupt()`, `Read()`, the PWM by a channel as template argument, a duty of 0 to 1023,
`Status`, `Result` and `Error`. A sketch that only asks `IsOk()` moves from one to the other by
its namespace and its timer. One that asks for an error, or keeps one as a number, does not:

- `Status`, `Result` and `Discard()` are the library's own here and Utl's there, with
  `utl::Status::Ok()` in place of `Error::kOk` and the texts of the errors by
  `UseErrorMessages()`.
- `Stop()` returns nothing here, a `Status` there, `Error::kNotRunning` when the timer does not
  run; `Discard(timer.Stop())` does not compile here.
- `Start()` on a running timer starts it again from 0 here, and refuses with `Error::kRunning`
  there.
- The errors differ: `kOk` and `kNotStarted` here, `kRunning` and `kNotRunning` there; and
  `kDutyOutOfRange` and `kNoCallback` stand in the opposite order, so that the same error has
  another number.
- The largest duty is `Timer<Traits>::kPwmDutyMax` here and `atmega_timer::kDutyMax` there, the
  same on every timer.
- AtmegaTimer has `GetState()` and `GetCallback()`; XmegaTimer has neither.
- The period is a `uint32_t` here, and the timer's `TimeType` there, which is narrower on Timer2.

*Decided* (2026-12-30): XmegaTimer takes AtmegaTimer's API, in 0.3.0, as it is below 1.0 and may
break its API in a minor version; AtmegaTimer stays as it is. Item by item:

- `Status`, `Result`, `Discard()` and the texts of the errors from Utl 0.14.1, which a sketch
  installs beside XmegaTimer from then on; its own `Status.h`, `Result.h`, `Bit.h` and
  `attributes.h` go. This reverses the decision of 4, no dependency on Utl: libraries on Utl give a
  sketch one kind of `Status`, the reason AtmegaTimer's roadmap gives. Utl builds and links for
  the ATxmega32E5; done in [#16](https://github.com/theAndreas/XmegaTimer/pull/16).
- `Stop()` returns a `Status`, `Error::kNotRunning` on a timer that does not run, as every other
  call that changes the state says what it refused.
- `Start()` on a running timer refuses with `Error::kRunning`: a second `Start()` by mistake would
  cut a period short without a word. A sketch that starts again writes `Stop()` and `Start()`.
  TimerOne's `start()` starts again, which XmegaTimer then differs from. Both done in
  [#17](https://github.com/theAndreas/XmegaTimer/pull/17).
- The errors of AtmegaTimer, in its order: `kNotStarted` becomes `kNotRunning`, `kRunning` is new,
  `kNoCallback` comes before `kDutyOutOfRange`. They are then the first eight of AtmegaTimer's,
  with their numbers; its `kPointOutOfRange` and `kChannelTaken` are of its CTC, which XmegaTimer
  has not. Done in [#18](https://github.com/theAndreas/XmegaTimer/pull/18).
- `xmega_timer::kDutyMax` in place of `Timer<Traits>::kPwmDutyMax`, as the duty is the same on
  every timer.
- `GetState()` and `GetCallback()`, so that a sketch that asks them moves as well; `State` in the
  namespace, as AtmegaTimer's, with `kIdle` for begun and not started.
- `Timer<Traits>::TimeType`, a `uint32_t` on both timers, which `Begin()` and `SetPeriod()` take,
  and `Read()` gives. These three done in [#19](https://github.com/theAndreas/XmegaTimer/pull/19).

What stays apart, as the chips differ, and is named in both READMEs as what a sketch changes when
it moves:

- Before `Begin()` every call here refuses with `Error::kNotBegun` or does nothing, as TCC4 may
  still be the core's `tone()` and `analogWrite()`; there, `Resume()` refuses with `kNotStopped`,
  `Read()` with `kNotRunning`, and `AttachInterrupt()` takes the callback.
- `Read()` gives the time of a stopped timer here, from the direction the counter keeps; there it
  refuses with `kNotRunning`, as it waits for a step of the counter to see its direction.
- The channels C and D of TC4, the mode `Ctc` of AtmegaTimer, and the name of the routine the
  interrupt calls.

A library of its own for the part the two share, or the template, is not part of 6: Utl carries
the types they share, and the timers differ in every register.

*Done when* XmegaTimer 0.3.0 has the API above, `make check` passes, and both READMEs name what
stays apart.

Both READMEs name it in [#20](https://github.com/theAndreas/XmegaTimer/pull/20) and
[AtmegaTimer#36](https://github.com/theAndreas/AtmegaTimer/pull/36).
