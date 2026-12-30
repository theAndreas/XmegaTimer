minor

The errors are AtmegaTimer's, in its order and by its numbers (OIL 6): a sketch that compares with
`kNotStarted`, or keeps an error as a number, has to change.

- **`kNotStarted` is gone**: `Read()` before `Start()` refuses with `Error::kNotRunning`.
- **`kNoCallback` comes before `kDutyOutOfRange`**, as in AtmegaTimer. From `kNotBegun` to
  `kDutyOutOfRange` an error has the number its namesake has there: `kPeriodOutOfRange` prints as
  `xmega_timer: 5`, as AtmegaTimer's as `atmega_timer: 5`.
