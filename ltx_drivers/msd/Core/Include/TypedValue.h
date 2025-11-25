/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __TypedValue_h__
#define __TypedValue_h__

#include "ClassUtilsDLL.h"

#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <stdio.h>

#include <string>

using std::string ;
using std::ostream ;
using std::cout ;
using std::ios ;


typedef enum
{
     TV_BYTE,
     TV_BOOL,
     TV_BYTEARRAY,
     TV_VOID,
     TV_STRING,
     TV_ULONG,
     TV_LONG,
     TV_DOUBLE
} ValueType;

    
class ClassUtilsExport TypedValue 
{
 public:

     // copy;
     TypedValue(const TypedValue &v);

     // create;
     TypedValue() { Init(); }

     TypedValue(unsigned char  v);
     TypedValue(bool           v);
     TypedValue(unsigned char *v,
		unsigned int  size,
		bool           m_mDel = 1);
     TypedValue(void          *v,
		unsigned int  size = 0,
		bool           mDel = 1);
     TypedValue(const char    *v);
     TypedValue(string        v);
     TypedValue(unsigned int  v);
     TypedValue(signed int           v);
     TypedValue(double         v);

     ~TypedValue();

     // delayed constructor;
     void           Assign    (unsigned char     v);
     void           Assign    (bool              v);
     void           Assign    (unsigned char    *v,
			       unsigned int     size,
			       bool              mDel = 1);
     void           Assign    (void             *v,
			       unsigned int     size = 0,
			       bool              mDel = 0);
     void           Assign    (const char       *v);
     void           Assign    (string            v);
     void           Assign    (unsigned int     v);
     void           Assign    (signed int              v);
     void           Assign    (double            v);

     // member functions;

     unsigned int  Size      (void)                    const;

     void           SetValue  (unsigned char     v);
     void           SetValue  (bool              v);
     void           SetValue  (const char       *v);
     void           SetValue  (string            v);
     void           SetValue  (unsigned int     v);
     void           SetValue  (signed int              v);
     void           SetValue  (double            v);

     void           SetValue  (const TypedValue &tv);

     unsigned char  GetByte   (unsigned int index = 0) const;
     bool           GetBool   (void)                    const;
     unsigned char *GetByteArray(void)                  const;
     void          *GetVoidPtr(void)                    const;
     const char    *GetCharPtr(const char *fmt = (const char *)0) const;
     string         GetString (const char *fmt = (const char *)0) const;
     unsigned int  GetULong  (void)                    const;
     signed int           GetLong   (void)                    const;
     double         GetDouble (void)                    const;
	 
     const char *URLDecode(void) const { return URLDecode(GetString()); }
     const char *URLEncode(void) const { return URLEncode(GetString()); }
	 
     operator unsigned char  ()          const;
     operator bool           ()          const;
     operator unsigned char *()          const;
     operator void *         ()          const;
     operator const char *   ()          const;
     operator string         ()          const;
     operator unsigned int  ()          const;
     operator          signed int  ()          const;
     operator          double()          const;

     // does not change type of value;
     TypedValue    &operator= (unsigned char     v);
     TypedValue    &operator= (bool              v);
     TypedValue    &operator= (const char       *v);
     TypedValue    &operator= (string            v);
     TypedValue    &operator= (unsigned int     v);
     TypedValue    &operator= (signed int              v);
     TypedValue    &operator= (double            v);

     // changes type of value;
     TypedValue    &operator= (const TypedValue &v);

     // returns decoded string as part of static string buffer;
     static const char *HTMLDecode(const char *token);
     static const char *HTMLDecode(string      s){return HTMLDecode(s.c_str());}
     static const char *HTMLEncode(const char *token);
     static const char *HTMLEncode(string     s){return HTMLEncode(s.c_str());}

	 #ifdef UNUSED_TEST_TypedValue_CODE
     static const char *URLDecode(const char *token);
     #endif // UNUSED_TEST_TypedValue_CODE
     static const char *URLDecode(string      s) {return URLDecode(s.c_str());}
	 #ifdef UNUSED_TEST_TypedValue_CODE
     static const char *URLEncode(const char *token);
     #endif // UNUSED_TEST_TypedValue_CODE
     static const char *URLEncode(string      s) {return URLEncode(s.c_str());}

     static const char *Decode64(const char *token);
     static const char *Decode64(string      s) { return Decode64(s.c_str()); }
     static const char *Encode64(const char *token);
     static const char *Encode64(string      s) { return Encode64(s.c_str()); }

 private:

     void Init (void);
     void Reset(void);

     ValueType      m_type;
     unsigned int  m_size;
     string         m_string;
     bool           m_mDel;   // delete m_type == TV_VOID && m_void;
     union m_value
     {
	  unsigned char  m_byte;
	  bool           m_bool;
	  unsigned char *m_bytes;
	  unsigned int  m_ulong;
	  signed int           m_long;
	  double         m_double;
	  void          *m_void;
     } m_value;
};

#endif
