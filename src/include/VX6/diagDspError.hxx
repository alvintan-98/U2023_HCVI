// Display error in a dialog box
// rrvt 1/24/02
//Copyright (c) 1989-2002 LTX Corporation
//           ALL RIGHTS RESERVED



#ifndef diagDspError_hxx
#define diagDspError_hxx


#include <tr_err_msg.h>


// Display error
//  severity - several choices defined for Severity in tr_err_msg.h
//  file     - use __FILE__
//  line     - use __LINE__
//  s        - format string as in printf(s, ...)
//  ...      - any entity that may appear in a printf statement.

void dspError(Severity severity, const char* file, int line, const char* s, ...);



#endif
