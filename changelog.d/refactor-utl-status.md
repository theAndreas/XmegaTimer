minor

XmegaTimer takes its `Status` and `Result` from [Utl](https://github.com/theAndreas/Utl), which a
sketch installs beside it from now on, as AtmegaTimer does (OIL 6). A sketch that looks at what a
call returns has to change.

- **Utl 0.14.1** is a new dependency, as `library.properties` pins it.
- **`utl::Status` and `utl::Result`** in place of `xmega_timer::Status` and `xmega_timer::Result`.
  `IsOk()` stays, and so does `status == xmega_timer::Error::kNotStarted` of a Status. A Result is
  compared through its Status: `result.status() == xmega_timer::Error::kNotBegun`. Its `value()`
  holds only where `IsOk()`; `ValueOr(0)` gives the 0 that a refusal gave before. `error()` is
  gone: compare with the errors, one by one where a `switch` stood.
- **No `Error::kOk` any more**: a call that did what it was asked returns `utl::Status::Ok()`. The
  numbers of the errors move down by one.
- **The texts of the errors on request:** `ErrorText()` is gone. `status.PrintTo(Serial)`, or
  `result.status().PrintTo(Serial)`, prints `xmega_timer: 6`, and
  `xmega_timer: period out of range` once the sketch has called `xmega_timer::UseErrorMessages()`.
  It ends no line: a `Serial.println()` follows where one is wanted. A sketch that does not call
  `UseErrorMessages()` carries no texts.
- **`utl::Discard()`** in place of `xmega_timer::Discard()`, and `UTL_NODISCARD` in place of
  `XMEGATIMER_NODISCARD`, both of `<utl/attributes.h>`. `xmega_timer/Bit.h`, `attributes.h`,
  `Status.h` and `Result.h` are gone; `utl::Bit` of `<utl/bit.h>` is the same class.
