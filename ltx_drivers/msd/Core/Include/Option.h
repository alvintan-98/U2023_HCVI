/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __Option_h__
#define __Option_h__

#include "Dlink.h"
#include <string>

#include <cstdlib>
#include <cstring>


#ifdef WS6
using std::string;
#else
using namespace std;
#endif


class ClassUtilsExport Option : public Dlink
{
 public:

     Option (const char *value = (const char *)0) { Init(); m_value = value; }
    
     const char *  Value      (void) const { return m_value.c_str();  }
     const char *  StrValue   (void) const { return m_value.c_str();  }
     double        DoubleValue(void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (double)atof(s);
     return 0;
     }
     long          LongValue  (void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (long)atol(s);
     return 0;
     }
     unsigned long ULongValue (void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (unsigned long)atol(s);
     return 0;
     }
     int           IntValue   (void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (int)atoi(s);
     return 0;
     }
     unsigned int  UIntValue  (void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (unsigned int)atoi(s);
     return 0;
     }
     char          CharValue  (void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (char )*s;
     return 0;
     }
     unsigned char UCharValue  (void) const { const char *s = m_value.c_str();
     if (s && *s) 
	  return (unsigned char)*s;
     return 0;
     }

     bool operator==(const char *s) const { return (s && *s 
						    && strcmp(Value(), s) == 0)
						 ? 1 : 0; }
 private:

     void Init(void) { ; }

     string m_value;

};

#endif
