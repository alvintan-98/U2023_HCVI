
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 1990-2003, Compiler Resources, Inc.
//
//  FILENAME:           yy_iostr.h
//
//  FILE DESCRIPTION:   insert file with C++ i/o macros and prototypes.
//
//  MODIFICATION HISTORY:
//
//  03/24/03	cc	extracted iostream include to yy_iostr.h
//  03/30/90    bz/cc   coding and final review completed.
//
//  --------------------------------------------------------------------------
//
//  "yy_iostr.h" contains the manifest constants and prototypes which should
//  be found in a standard confroming ANSI C++ <iostream> header file, but
//  may be missing if the header files are not standard conforming.
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_iostr_h_
#define yy_iostr_h_ 1

#ifndef yy_ansi_h_
#include "yy_ansi.h"
#endif

#ifdef yy_use_ansicxx_hdrs_
#ifdef yy_no_iostream_hdr_
#include <fstream.h>
#include <iostream.h>
#ifdef yy_short_filenames_
#include <strstrea.h>
#else /* yy_short_filenames_ */
#include <strstream.h>
#endif /* yy_short_filenames_ */
#else
#include <fstream>
#include <iostream>
#ifdef yy_use_sstream_
#include <sstream>
#else /* yy_use_sstream_ */
#include <strstream>
#endif /* yy_use_sstream_ */
using namespace std;
#endif /* yy_no_iostream_hdr_ */
#else
#include <fstream.h>
#include <iostream.h>
#ifdef yy_short_filenames_
#include <strstrea.h>
#else /* yy_short_filenames_ */
#include <strstream.h>
#endif /* yy_short_filenames_ */
#endif /* yy_use_ansicxx_hdrs_ */

#endif /* yy_iostr_h_ */
