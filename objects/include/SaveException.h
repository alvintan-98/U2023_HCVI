////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef SAVE_EXCEPTION
#define SAVE_EXCEPTION

#include <iostream>

// Save an exception occurred in the TMFamily constructor to rethrow later
// for proper rewinding of the call stack

class SaveException
{
public:
  static void store(std::exception &e);
  static void store(const std::string &msg);
  static void clear();
  static void checkAndThrow();

private:
  // disallow implicit method
  SaveException();
};

#endif
