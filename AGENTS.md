# XmegaTimer: for a coding agent

Periodic interrupt and PWM on the 16-bit timers TC4 and TC5 of the ATxmega E5. An embedded C++ library for targets from an 8-bit microcontroller to the host:
C++11 as the least standard, without the standard library. This project builds and checks it on
the host by GCC and clang, and for each target of `tools/project.sh` through arduino-cli and simavr.

## Before writing code, read

- [docs/coding-style.md](docs/coding-style.md): how the code is written. Every rule has an id;
  name it where you deviate, in the `NOLINT` or in the comment that gives the reason.
- [docs/documentation.md](docs/documentation.md): how a comment and a Doxygen block are written.
  Everything a sketch can use is documented.
- [docs/testing.md](docs/testing.md): which kind of test proves what, and how a test is named
  and written.
- [docs/targets/avr.md](docs/targets/avr.md): what holds on the AVR only, beyond the rules
  that hold for every target.

They hold without exception, but where a note of the project's own, at the end of this file,
names a rule by its id and gives the reason to depart from it. Where they and your habits
differ, they win.

## How to work

**Quality before speed.** A change that is right and small is worth more than one that is
large and quick. Read the code you change and what calls it before you write; check what you
assume, as an API, a signature or a size, instead of guessing; run every check, not the first;
and where a decision is not yours to make, or the rules leave it open, ask rather than pick.

1. **A test first.** Write the test of the behaviour, see it fail, then write the code.
2. **Small steps.** One concern per change; what you find on the way is a note in your answer,
   not a change of its own.
   A commit holds one concern, and its message says what changed and why.
   Neither a commit nor a pull request, a review, an issue or a release names an AI agent as
   author or helper: no co-author trailer, no "Generated with" line, no agent's git identity
   (`no-ai-attribution`, which `grimoire.toml` declares).
   A pull request's description says what changes for a user of the library, why, and how it
   was checked; not the code: no function names, no walk through the files, no snippets. The
   diff shows those.
3. **Only what was asked.** No refactoring, renaming or reformatting of code you were not asked
   to touch.

After every step:

```bash
make lint      # clang-format, cpplint, shellcheck, actionlint, ruff: seconds
make tidy      # clang-tidy, for the host and the board
make unit      # the unit tests on the host, in seconds
make tests     # all tests on the host
```

`make fmt` formats the code, the Doxygen blocks and the capital of each comment in place.

## Never

- **Nothing written anew that exists already**: look in the project first, then the standard
  library where every target has it, then the library like it that the project uses, as the
  ETL or Utl (M-3). Only what none has is written, once and for reuse, in a module folder of its
  own with its test; say in your answer what you wrote and why nothing existing would do.
- **No new dependency without its reason**: every user of the library has to install it too. A
  library is taken only where much of it is used, and the README says why (M-3).
- **No heap, no exceptions, no RTTI**: no `new`, `malloc`, `throw`, `try`, `dynamic_cast`,
  `typeid` (M-1, M-2).
- **No blocking and no `float` without its reason**: no busy wait in the library, no `double`
  at all (H-1, H-7). An interrupt's shared data is read atomically (H-6).
- **No long expressions**: split a computation or a condition into named steps (T-18).
- **No invented API.** A function of the Arduino core or of a library is used only if you have
  seen its declaration; `test/mock/` shows what the tests can call.
- **No code for later**: no unused parameter, function, overload or option "in case", no
  `TODO`, no commented-out code. The public API counts as used where a sketch or another library
  has a use for it, though nothing in this repository calls it: what the rule forbids is what no
  use case asks for, an option, an overload or a parameter added in case.
- **No comment that repeats the code.** A comment says why, documentation.md says how.
- **No test weakened to pass**: a failing test is fixed in the code, unless the test is wrong,
  and then you say why in your answer.
- **No check silenced to pass**: no `NOLINT`, `#pragma` or change of `.clang-tidy`,
  `.clang-format`, `CPPLINT.cfg`, the `Makefile` or the CMake files to make a finding go away.
  Where a finding is wrong, suppress it for the one line, naming the check, the rule of
  coding-style.md and the reason (S-1), and say so in your answer.
- **No change to the template's files** (below) unless asked.

## Done

A change is done when all of these hold, not when it compiles:

- `make check` passes: it is what CI runs, all of it.
- Every line, branch and condition the change adds is reached by a test: `make coverage` fails
  otherwise and lists the lines missed per file.
- What a sketch can use is documented (documentation.md), and `make docs` passes.
- The README's table of flash and RAM, if it has one, is what the build measures: after a change
  that moves them, `make examples` and `make sizes FIX=1`.
- Each rule of `tools/stack.toml`, if there is one, still holds: where `make stack` finds that a
  rule cuts other calls than `tools/stack_cuts.txt` lists, read its reason against the changed
  programs, and only where it holds, `make stack FIX=1`; where it does not, change the rule.
- What a user of the library notices is in an entry of `changelog.d/`: a file of its own, named
  after the branch with `-` for `/`, not a change to `CHANGELOG.md`, which only a release writes
  (`make changelog`). `tools/changelog.py` says how it is written.
- Your answer names every rule you deviated from, and why.

Before a pull request that adds or changes behaviour, and before further commits of new
behaviour to one that is open, the change is reviewed by a reviewer who has not seen how it came
about: the skill `implementation-loop` and its agent `fresh-reviewer`, which `grimoire.toml`
declares and `make setup` installs, in a subagent or a new session. Give it the task, its
acceptance criteria and the base branch, not your reasoning, so that its reading is its own; it
holds the change against this file, "Done" above among it, and the rules in `docs/`.
Fix each real finding before you open the pull request or push the commits; your answer says
what the review found, what you fixed, and what you left, with the reason. A change without new
behaviour, as a refactoring, a formatting or the documentation alone, needs no review; your
answer says that it had none, and why.

## Where things are

| What | Where |
|---|---|
| The library | `src/`, the header a sketch includes is `src/XmegaTimer.h` |
| Tests | `test/unit/`, `test/multi_unit/`, `test/component/`, GoogleTest against a mock of the Arduino core in `test/mock/`; fixtures, shared helpers and fakes in `test/support/` |
| Examples | `examples/`, sketches; `SelfCheck` runs on the board in simavr |
| The project's settings | `tools/project.sh` (targets, variants, hooks), `tools/project.mk` (own targets) |
| The scripts behind `make` | `tools/`; `tools/README.md` says what each is, and when a script is shell or Python |
| A library the project depends on | A git submodule, in `extern/<Name>/`; its headers included as a system's, `SYSTEM` in CMake or `-isystem`, so that the warnings, clang-tidy and cppcheck do not read another's code by this project's rules. A public repository, or one on the same host by a relative URL: CI checks out with its own token, which reads no other private repository. `make setup` checks out one that a clone left empty |

`.clang-tidy`, `.clang-format`, `CPPLINT.cfg`, the `Makefile`, `tools/`, `.github/`,
`grimoire.toml` and `grimoire.lock` come from the template and are updated by `copier update`.
Change them only when asked; a project's own exception goes at the end of a list, with its
reason.

A note below departs from `docs/` only as a `NOLINT` departs from a check (S-1): it names the
rule by its id and says why the project departs from it, as "F-3: the files keep their names,
as a sketch includes them by these". A note that asks for what a rule forbids and names no id
is no exception: the rule holds. Follow the rule, and say in your answer which note goes against
it, so that the note is given its id and reason or is taken out.

## The project's own notes

<!-- What an agent has to know of this project beyond the template: its design, its terms, what
     not to touch. The template wrote this section once; an update keeps what is added here.
     Every session and every review loads this file whole, so it keeps what most tasks need, the
     exceptions to a rule by its id, and a table of which document to read when; a longer note
     lies in a document of its own in docs/. -->

XmegaTimer drives the 16-bit Timer/Counters TC4 and TC5 of the ATxmega E5, dual-slope with the
overflow at BOTTOM: the period sets PER and the prescaler, the overflow calls the sketch's
callback, and each compare channel gives a phase-correct PWM. `docs/oil.md` is the open issue list:
what is planned, in which order, and why. A pull request that works on an item sets its status and
links itself in the same PR.

- **The board is a third party's**: XMegaForArduino's ATxmega32E5 at 32 MHz, whose platform takes
  avr-gcc from `arduino:avr`; `make setup` installs both. No simavr: it does not know the chip, so
  there is no SelfCheck, and nothing has run on the chip yet (OIL 5).
- **One class template, two global objects**: `Timer<Traits>` in `src/xmega_timer/Timer.h`, and
  `tcc4` and `tcc5`, each with its traits in `Tcc4.h` and `Tcc5.h`. A compare channel is a
  specialization of the traits that names its pin and registers, so that a channel a timer lacks
  fails to compile; a call that can refuse returns a `utl::Status` or a `utl::Result` with an
  `Error`, the codes of the library's group of Utl's errors in `Error.h`, with their texts in
  `Error.cpp`.
- **Utl is the library it depends on**, in `extern/Utl` at the tag of the version
  `library.properties` pins, which CMake checks; `prepare()` in `tools/project.sh` installs the
  same version for the board. The bit class (coding-style.md H-9), the mark of a result that must
  not be ignored and `Discard()` (FN-10) are Utl's, `utl::Bit`, `UTL_NODISCARD` and
  `utl::Discard()`, by M-3; so is `utl::array`.
- **TCC4 is off by default**, as the core's `tone()` and `analogWrite()` use it; the variant
  `tcc4` switches it on, in the tests and for the board. TCD5 is the core's `millis()` and is
  never offered.
- **The tests need a process each**: `Begin()` takes a global timer once, and no test can begin
  from a new one. ctest runs each test on its own, as `gtest_discover_tests()` adds them; the
  fixture fails in `SetUp()` otherwise.
- **The mock of the registers**, `test/mock/avr/io.h`, has them in the order of avr-libc's
  `iox32e5.h`, and the masks by its names; it grows by what the library uses. CTRLGSET records
  the commands and holds the direction. Nothing counts: a test sets CNT. `test/mock/Arduino.h`
  holds the part of the core Utl takes, `Print` and `F()`.
