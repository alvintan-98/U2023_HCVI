/* Copyright (c) 1996-2000  Credence Memory Systems -*- C -*-
 *
 * chook.h -- user include file for C Hooks
 *
 * This file includes all of the required files for writing C code
 * as part of a KTL test program.
 *
 */

#ifndef CHOOK_H
#define CHOOK_H

#ifndef KALOS96
#undef KALOS48
#define KALOS48
static const char k_board_type[]="BOARD_TYPE_K48";
#else
static const char k_board_type[]="BOARD_TYPE_K96";
#endif

#include <ktypes.h>
#include <kspec.h>
#include <kstdlib.h>
#include <KMessageBox.h>
#include <tpe_usr.h>
#include <rt_usr.h>
#include <arraycheck.h>

/* include ANSI C library headers from Cygnus gnu library */
#include <kansi.h>

#endif /* CHOOK_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
