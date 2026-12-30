# Changes

What changed in each version of XmegaTimer, and what a user of the library has to do to take it.
What the next version brings is in `changelog.d/`, an entry for each change, until its release
gathers them here: `make changelog`, with `VERSION=` for the first one.

## v0.3.0

XmegaTimer takes AtmegaTimer's API where the chips are alike (OIL 6): the `Status` and `Result` of
[Utl](https://github.com/theAndreas/Utl), which a sketch installs beside it from now on, its errors
in its order and by its numbers, and its names. A sketch that looks at what a call returns, drops
what `Stop()` returns, starts a running timer again or names `kPwmDutyMax` has to change; the
README says what still differs between the two libraries.

- **Utl 0.14.1** is a new dependency, as `library.properties` pins it.
- **`utl::Status` and `utl::Result`** in place of `xmega_timer::Status` and `xmega_timer::Result`.
  `IsOk()` stays, and so does `status == xmega_timer::Error::kNotBegun` of a Status. A Result is
  compared through its Status: `result.status() == xmega_timer::Error::kNotBegun`. Its `value()`
  holds only where `IsOk()`; `ValueOr(0)` gives the 0 that a refusal gave before. `error()` is
  gone: compare with the errors, one by one where a `switch` stood.
- **No `Error::kOk` any more**: a call that did what it was asked returns `utl::Status::Ok()`.
- **The texts of the errors on request:** `ErrorText()` is gone. `status.PrintTo(Serial)`, or
  `result.status().PrintTo(Serial)`, prints `xmega_timer: 5`, and
  `xmega_timer: period out of range` once the sketch has called `xmega_timer::UseErrorMessages()`.
  It ends no line: a `Serial.println()` follows where one is wanted. A sketch that does not call
  `UseErrorMessages()` carries no texts.
- **`utl::Discard()`** in place of `xmega_timer::Discard()`, and `UTL_NODISCARD` in place of
  `XMEGATIMER_NODISCARD`, both of `<utl/attributes.h>`. `xmega_timer/Bit.h`, `attributes.h`,
  `Status.h` and `Result.h` are gone; `utl::Bit` of `<utl/bit.h>` is the same class.
- **`Stop()` returns a `utl::Status`**: `Error::kNotRunning` where the timer does not run, as before
  `Start()` or once stopped, and `Error::kNotBegun` before `Begin()`; nothing changes then. The
  compiler warns where a sketch drops it: `utl::Discard(timer.Stop())` where nothing is to be done.
- **`Start()` on a running timer refuses** with `Error::kRunning` and leaves it running, where it
  started it again from 0. `Stop()` and then `Start()` do that now.
- **The errors are AtmegaTimer's**, in its order: `kNotBegun`, `kBegunAlready`, `kRunning`,
  `kNotRunning`, `kNotStopped`, `kPeriodOutOfRange`, `kNoCallback`, `kDutyOutOfRange`. `kRunning`
  and `kNotRunning` are new; `kNotStarted` is gone, and `Read()` before `Start()` refuses with
  `Error::kNotRunning`. Each error has the number its namesake has there: `kPeriodOutOfRange`
  prints as `xmega_timer: 5`, as AtmegaTimer's as `atmega_timer: 5`.
- **`xmega_timer::kDutyMax`** in place of `Timer<Traits>::kPwmDutyMax`, still 1023, the same on
  every timer.
- **`Timer<Traits>::TimeType`**, a `uint32_t`, the type of a period and of what `Read()` gives.
- **`GetState()` and `GetCallback()`**: where the timer is in its life, as `xmega_timer::State`,
  `kNotBegun`, `kIdle`, `kRunning` or `kStopped`, and the function its interrupt calls, or
  `nullptr`.
