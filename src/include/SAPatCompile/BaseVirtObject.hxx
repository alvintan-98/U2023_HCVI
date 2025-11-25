//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: BaseVirtObject.hxx
// Created: Dec 09, 1999
// Description:
//

#ifndef BASEVIRTOBJECT_HXX
#define BASEVIRTOBJECT_HXX
#include <string.h>

class BaseVirtObject
{
private:
  // Used by Indent(), it is how many spaces are in the
  // indent string per level passed in. For DebugDump()s. 
  static const int indent_step;
				
protected:
  BaseVirtObject() {};
  virtual ~BaseVirtObject() {};
public:
  static const char *Indent(int indent);
};


inline const char* BaseVirtObject::Indent(int indent)
  {
    static char buf[200];
    memset (buf, ' ', sizeof (buf));
    buf[indent * indent_step] = '\0';
    return buf;
  }

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif






