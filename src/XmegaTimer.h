// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The header a sketch includes: the timers tcc4 and tcc5, their errors,
 *        and Utl, whose Status and Result their calls return.
 */

#ifndef XMEGATIMER_SRC_XMEGATIMER_H_
#define XMEGATIMER_SRC_XMEGATIMER_H_

#include <Utl.h>             // IWYU pragma: export
#include <utl/attributes.h>  // IWYU pragma: export

#include "xmega_timer/Error.h"  // IWYU pragma: export
#include "xmega_timer/Tcc4.h"   // IWYU pragma: export
#include "xmega_timer/Tcc5.h"   // IWYU pragma: export
#include "xmega_timer/Timer.h"  // IWYU pragma: export

#endif  // XMEGATIMER_SRC_XMEGATIMER_H_
