//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternCompileSupport.cxx
// Created: Dec 07, 2000
// Description:
//

#include <unistd.h>
#include <tester_config.h>


signed int GetPid()
{
  return getpid();
}

signed int GetUid()
{
  return getuid();
}

signed int GetHostName(char *name, int len)
{
  return gethostname(name,len);
}


//-------------------------------------------------------
// Returns TRUE if the file exists.
//-------------------------------------------------------
int FileExists(const char* filepath)
{
  int status = access(filepath, F_OK);
  if (status != 0)
    return 0;
  else 
    return 1;

}

//-------------------------------------------------------
// Returns TRUE if the file exists.
//-------------------------------------------------------
int FileHasWriteRights(const char* filepath)
{
  int status = access(filepath, W_OK);
  if (status != 0)
    return 0;
  else 
    return 1;

}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
