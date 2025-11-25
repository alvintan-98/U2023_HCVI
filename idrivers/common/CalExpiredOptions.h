#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Declarations for get_option utility.
// This utility is compiled separately from UTLDriverManager.cpp, in order to
// avoid conflicts with legacy Envision header files.

#include <string>

class CalExpiredOptions {
  public:
    static bool getCalExpiredOptions(std::string optionName, std::string & valueStr);
  private:
    CalExpiredOptions();
    ~CalExpiredOptions();

};
