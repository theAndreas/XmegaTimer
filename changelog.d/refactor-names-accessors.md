minor

The largest duty, the type of a time, the state and the callback by AtmegaTimer's names (OIL 6): a
sketch that names `kPwmDutyMax` has to change.

- **`xmega_timer::kDutyMax`** in place of `Timer<Traits>::kPwmDutyMax`, still 1023, the same on
  every timer.
- **`Timer<Traits>::TimeType`**, a `uint32_t`, the type of a period and of what `Read()` gives.
