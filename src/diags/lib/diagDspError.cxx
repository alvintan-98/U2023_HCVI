// Display error in a dialog box
// rrvt 1/24/02
//Copyright (c) 1989-2002 LTX Corporation
//           ALL RIGHTS RESERVED



#include <tr_error_handler.h>
#include <stdio.h>



// Display error
//  severity - several choices defined for Severity in tr_err_msg.h
//  file     - use __FILE__
//  line     - use __LINE__
//  s        - format string as in printf(s, ...)
//  ...      - any entity that may appear in a printf statement.


void dspError(Severity severity, const char* file, int line, const char* s, ...) {
va_list ap;
char    buf[1024];

  va_start(ap, s); vsprintf(buf, s, ap); va_end(ap);
    
  tr_error_handler(severity, LOAD_PATTERN, ERR_TR, "!ERROR_1_STR", 0, file, line, buf);
  }

