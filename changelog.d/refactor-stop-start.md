minor

`Start()` and `Stop()` refuse as AtmegaTimer's do (OIL 6): a sketch that drops what `Stop()`
returns, or that starts a running timer again, has to change.

- **`Stop()` returns a `utl::Status`**: `Error::kNotRunning` where the timer does not run, as before
  `Start()` or once stopped, and `Error::kNotBegun` before `Begin()`; nothing changes then. The
  compiler warns where a sketch drops it: `utl::Discard(timer.Stop())` where nothing is to be done.
- **`Start()` on a running timer refuses** with `Error::kRunning` and leaves it running, where it
  started it again from 0. `Stop()` and then `Start()` do that now.
- **Two new errors**, `kRunning` and `kNotRunning`, after `kBegunAlready`: the errors after them
  move up by two, `kPeriodOutOfRange` prints as `xmega_timer: 6`.
