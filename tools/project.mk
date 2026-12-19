# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The project's own targets, which the Makefile includes; the template wrote this file once, and
# `copier update` leaves it alone. A target with a `## ` comment is listed by `make`, and one
# added to PROJECT_CHECKS is part of `make check`:
#
#   PROJECT_CHECKS += sizes
#
#   sizes: ## The README's table of flash and RAM against the build
#   	tools/sizes.sh
#
# A header that names the project's version, in a line `#define <NAME>_VERSION "x.y.z"`, gets the
# version from `make changelog` as well, added to VERSION_HEADERS:
#
#   VERSION_HEADERS += src/Version.h
#
# A file whose pins `make pins` checks, and the workflow Pins moves every week, added to
# PIN_FILES; tools/pins.py says how a pin is marked:
#
#   PIN_FILES += platform/esp32/platformio.ini
