/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Implementation for the getCalExpiredOptions utility.
// This utility is compiled separately from UTLDriverManager.cpp, in order to
// avoid conflicts with legacy Envision header files.

#include <unistd.h>
#include <stdlib.h>

// These symbols are needed to make legacy Envision headers compile cleanly.
#define LINUX_TARGET
#define LINUX

#include "cfg_profile.hxx"
#include "Source_Selection.hxx"
#include "CalExpiredOptions.h"

using namespace std;

// Get the setting for the named option from the per-site options.cfg file.
// Supported options here are:
//   enable_cal_expired_check 
//   treat_cal_expired_warnings_as_errors 
bool CalExpiredOptions::getCalExpiredOptions(std::string optionName, std::string & valueStr)
{
  bool optionValue=false;
  string FILE( "/options.cfg" );
  static const char* PATH[] = { "$HOME/.ltx",
            "/opt/ltx/site",
            NULL };
  static const char* SESSION = "production_controls";
  for( int ii = 0; PATH[ii]; ++ii ) {
    std::string full_file = expanding_path( PATH[ii] ) + FILE ;
    if( !full_file.empty() && access( full_file.c_str(), R_OK ) == 0 ) {
      CfgProfile cfg( full_file.c_str() );
      if (cfg.SetSection( SESSION )) {
        optionValue = cfg.GetBool(optionName.c_str());
        valueStr = cfg.GetStr(optionName.c_str());
        break;
      }
    }
  }  // for ii
  return optionValue;
}

