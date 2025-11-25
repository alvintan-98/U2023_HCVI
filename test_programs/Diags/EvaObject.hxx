//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: EvaObject.hxx
// Created: Jun 03, 1995
// Description:
//
// The purpose of this class is to read from a file stream object that contains
// sequence of zero or more EVA objects in ascii format. This class will read
// only on object from the stream. All comments and other no object ascii text
// will be sent to stdout(cout).
//
// The reading in of the of the EVA object is handled in the constructor of the
// object. The Print() member function is used to dump the final version of the
// object to stdout(cout). Print insures that any processing that needs to be
// done is done prior to output. The processing can be things like adding port
// actions etc.
//
// History:
//
// June 3, 1995
// Proto Implementation of the class.


#ifndef EVAOBJECT_HXX
#define EVAOBJECT_HXX

#include <rw/tvdlist.h>
#include <rw/cstring.h>
#include <fstream.h>


class EvaObject {
    
RWTValDlist<RWCString> Text;
RWCString              Name;
RWCString              Type;

public:

  EvaObject();                            // Read one set of parameters into linked list
 ~EvaObject() {}

  void Output();                          // Output one set of parameters
  
  void DebugDump();                       // Used for debugging only
  };

#endif
