/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1988.  all rights reserved.
   Filename : tr_error_handler_c.h
              Please see tr_err_msg.h for details.
              Ivy Chow  9/29/89
   History : Modified to run TPA_FORCE under C++ -Neela 09/16/93

 ****************************************************************************/
#if !defined(TR_ERROR_HANDLER_C_H)
#define TR_ERROR_HANDLER_C_H
#if !defined(DEFAULT_ARGS)
#if defined(__STDC__)
#define DEFAULT_ARGS( val )
#else
#define DEFAULT_ARGS( val ) = val
#endif
#endif /* DEFAULT_ARGS */

#include "statement_id.h"

#define NO_LOG   1
#define ADVISORY 2 
#define EVERROR  3
#define CONTINUE 4
#define YES_NO   5
#define SEVERE   6
#define XSEVERE  7
#define FATAL    8
#define UNIX     1
#define RPC      2
#define TR       3
#endif

