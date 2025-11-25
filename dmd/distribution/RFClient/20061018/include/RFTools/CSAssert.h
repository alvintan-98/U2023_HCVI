#ifndef CSAssert_H
#define CSAssert_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2001, Credence Systems Corp.           |
 |  7899 Lexington Drive, Suite 201                      |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

/*=======================================================*
 | Purpose: Assertion management
 |  use assertion to check pre/post conditions in programs
 |  An assertion is used where a condition MUST be true
 |  these are mainly used for testing purposes, and when
 |  _DEBUG is not defined the assertions "go away"
 | There are four versions:
 |   CS_ASSERT: aborts in DEBUG, else disappeasrs
 |   CS_ASSERT_RETURN: aborts in debug, returns a return value otherwise
 |   CS_ASSERT_STATUS: aborts in debug, sets status to ASSERTION_FAILED and returns otherwise
 |   CS_ASSERT_THROW: IN all modes, throws CSStatus
 |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
class CSStatus;

extern void RFTOOLS_LINKSPEC CSAssert(const char* exp, const char* file, int linenum);
extern void RFTOOLS_LINKSPEC CSAssertReturn(const char* exp, const char* file, int linenum);
extern void RFTOOLS_LINKSPEC CSAssertStatus(const char* exp, const char* file, int linenum, CSStatus& status);
extern void RFTOOLS_LINKSPEC CSAssertThrow(const char* exp, const char* file, int linenum);

// debug versions of the macros

#ifdef DEBUG
#define CS_ASSERT(exp) if (!(exp)) CSAssert(#exp, __FILE__, __LINE__)
#define CS_ASSERT_RETURN(exp, retval) if (!(exp)) CSAssert(#exp, __FILE__, __LINE__)
#define CS_ASSERT_STATUS(exp, status) if (!(exp)) CSAssert(#exp, __FILE__, __LINE__)

// non-debug versions of the macros

#else
#define CS_ASSERT(exp)
#define CS_ASSERT_RETURN(exp, retval) if (!(exp)) {CSAssertReturn(#exp, __FILE__, __LINE__);  return retval;}
#define CS_ASSERT_STATUS(exp, status) if (!(exp)) {CSAssertStatus(#exp, __FILE__, __LINE__, status); return;}
#endif

#define CS_ASSERT_THROW(exp) if (!(exp)) CSAssertThrow(#exp, __FILE__, __LINE__)

#endif  // CSAssert_H

