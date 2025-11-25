/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "TypedValue.h"
#include "msd/Core/Include/port.h"

#include <cstdlib>
#include <ctype.h>

#include <cstring>


#ifdef UNUSED_TEST_TypedValue_CODE
const char *
TypedValue::URLDecode(const char *token)
{
     static string  decode;

     string temp = token;
     token = temp.c_str();

     decode = "";
     while(*token)
     {
	  if (*token == '+') 
	  {
	       decode += " ";
	  } 
	  else if (*token == '%' && isxdigit(token[1]) && isxdigit(token[2])) 
	  {
	       /*
		*			Convert %nn to a single character
		*/
	       token++;
	       int i, num;
	       num = 0;

	       for (i = 0; i < 2; i++, token++) 
	       {
		    char c = tolower(*token);
		    if (c >= 'a' && c <= 'f') {
			 num = (num * 16) + 10 + c - 'a';
		    } 
		    else 
		    {
			 num = (num * 16) + c - '0';
		    }
	       }
	       decode += (char)num;
	       token--;
	  } 
	  else 
	  {
	       decode += *token;
	  }
	  token++;
     }
     return decode.c_str();
}
#endif // UNUSED_TEST_TypedValue_CODE


#ifdef UNUSED_TEST_TypedValue_CODE
const char *
TypedValue::URLEncode(const char *token)
{
     static string  encode;

     string temp = token;
     token = temp.c_str();

     encode = "";
     while(*token)
     {
	  if (*token == ' ') 
	  {
	       encode += "+";
	  } 
	  else if (!(isalnum(*token)))
	  {
	       /*
		*	Convert single charater to %nn 
		*/
	       encode += '%';
	       char buf[20];
	       sprintf(buf, "%02x", (int)*token);
	       encode += buf;
	  } 
	  else 
	  {
	       encode += *token;
	  }
	  token++;
		 
     }
     return encode.c_str();
}
#endif // UNUSED_TEST_TypedValue_CODE


// copy;
TypedValue::TypedValue(const TypedValue &v)
{
     Init();

     *this = v;
}

// create;
TypedValue::TypedValue(unsigned char  v)
{
     Init();

     Assign(v);
}

TypedValue::TypedValue(bool           v)
{
     Init();

     Assign(v);
}

TypedValue::TypedValue(unsigned char *v,
		       unsigned int  size,
		       bool           mDel)
{
     Init();

     Assign(v, size, mDel);
}

TypedValue::TypedValue(void          *v,
		       unsigned int  size,
		       bool           mDel)
{
     Init();

     Assign(v, size, mDel);
}

TypedValue::TypedValue(const char    *v)
{
     Init();

     Assign(v);
}

TypedValue::TypedValue(string          v)
{
     Init();

     Assign(v.c_str());
}

TypedValue::TypedValue(unsigned int  v)
{
     Init();

     Assign(v);
}

TypedValue::TypedValue(signed int           v)
{
     Init();

     Assign(v);
}

TypedValue::TypedValue(double         v)
{
     Init();

     Assign(v);
}


TypedValue::~TypedValue()
{
     Reset();
}

// delayed constructor;
void           
TypedValue::Assign    (unsigned char     v)
{
     Reset();

     m_type         = TV_BYTE;
     m_size         = sizeof(m_value.m_byte);
     m_value.m_byte = v;
}

void           
TypedValue::Assign    (bool              v)
{
     Reset();

     m_type         = TV_BOOL;
     m_size         = sizeof(m_value.m_bool);
     m_value.m_bool = v;
}

void           
TypedValue::Assign    (unsigned char    *v,
		       unsigned int     size,
		       bool              mDel)
{
     Reset();

     m_type          = TV_BYTEARRAY;
     m_size          = size;

     if (mDel)
     {
	  m_value.m_bytes = new unsigned char[m_size];
	  m_mDel = 1;
	  if (v)
	  {
	       memcpy(m_value.m_bytes, v, m_size);
	  }
	  else
	  {
	       memset(m_value.m_bytes, 0, m_size);
	  }
     }
     else
     {
	  m_mDel          = 0;
	  m_value.m_bytes = v;
     }
}

void           
TypedValue::Assign    (void             *v,
		       unsigned int     size,
		       bool              mDel)
{
     Reset();

     m_type          = TV_VOID;
     m_size          = size;

     if (mDel)
     {
	  m_value.m_void = (void *)new unsigned char[m_size];
	  m_mDel = 1;
	  if (v)
	  {
	       memcpy(m_value.m_void, v, m_size);
	  }
	  else
	  {
	       memset(m_value.m_void, 0, m_size);
	  }
     }
     else
     {
	  m_mDel         = 0;
	  m_value.m_void = v;
     }
}

void           
TypedValue::Assign    (const char       *v)
{
     Reset();

     m_type          = TV_STRING;
     if (v)
     {
	  m_string = v;
	  m_size   = m_string.size();
     }
     else
     {
	  m_string = "";
	  m_size   = 0;
     }
}

void           
TypedValue::Assign    (string              v)
{
     Reset();

     m_type          = TV_STRING;
     m_string        = v.c_str();
     m_size          = m_string.size();
}

void           
TypedValue::Assign    (unsigned int     v)
{
     Reset();

     m_type          = TV_ULONG;
     m_size          = sizeof(m_value.m_ulong);
     m_value.m_ulong = v;
}

void           
TypedValue::Assign    (signed int              v)
{
     Reset();

     m_type          = TV_LONG;
     m_size          = sizeof(m_value.m_long);
     m_value.m_long  = v;
}

void           
TypedValue::Assign    (double            v)
{
     Reset();

     m_type           = TV_DOUBLE;
     m_size           = sizeof(m_value.m_double);
     m_value.m_double = v;
}

unsigned int
TypedValue::Size      (void)                    const
{
     return m_size;
}

void           
TypedValue::SetValue  (unsigned char  v)
{
     if (m_type == TV_BYTE)
     {
	  m_value.m_byte = v;
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void           
TypedValue::SetValue  (bool           v)
{
     if (m_type == TV_BOOL)
     {
	  m_value.m_bool = v;
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void           
TypedValue::SetValue  (const char    *v)
{
     if (m_type == TV_STRING)
     {
	  m_string = v;
	  m_size   = m_string.size();
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void           
TypedValue::SetValue  (string          v)
{
     if (m_type == TV_STRING)
     {
	  m_string = v;
	  m_size   = m_string.size();
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void           
TypedValue::SetValue  (unsigned int  v)
{
     if (m_type == TV_ULONG)
     {
	  m_value.m_ulong = v;
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void           
TypedValue::SetValue  (signed int           v)
{
     if (m_type == TV_LONG)
     {
	  m_value.m_long = v;
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void           
TypedValue::SetValue  (double         v)
{
     if (m_type == TV_DOUBLE)
     {
	  m_value.m_double = v;
     }
     else
     {
	  TypedValue nv(v);
	  SetValue(nv);
     }
}

void
TypedValue::SetValue(const TypedValue &nv)
{
     switch(m_type)
     {
     case TV_BYTE:
     {
	  Assign(nv.GetByte());
	  break;
     }
     case TV_BOOL:
     {
	  Assign(nv.GetBool());
	  break;
     }
     case TV_BYTEARRAY:
     {
	  Assign(nv.GetByteArray(), nv.Size(), 1);
	  break;
     }
     case TV_VOID:
     {
	  Assign(nv.GetVoidPtr(), nv.Size(), 1);
	  break;
     }
     case TV_STRING:
     {
	  Assign(nv.GetString());
	  break;
     }
     case TV_ULONG:
     {
	  Assign(nv.GetULong());
	  break;
     }
     case TV_LONG:
     {
	  Assign(nv.GetLong());
	  break;
     }
     case TV_DOUBLE:
     {
	  Assign(nv.GetDouble());
	  break;
     }
     }
}

unsigned char  
TypedValue::GetByte   (unsigned int index) const
{
     unsigned char ret = '\0';

     switch (m_type)
     {
     case TV_BYTE:
     {
	  ret = m_value.m_byte;
	  break;
     }
     case TV_BOOL:
     {
	  ret = (unsigned char)m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  if (m_value.m_bytes &&
	      index < m_size)
	  {
	       unsigned char *x = m_value.m_bytes;
	       ret = x[index];
	  }
	  break;
     }
     case TV_VOID:
     {
	  if (m_value.m_void &&
	      index < m_size)
	  {
	       unsigned char *x = (unsigned char *)m_value.m_void;
	       ret = x[index];
	  }
	  break;
     }
     case TV_STRING:
     {
	  if (index < m_string.size())
	  {
	       const char *s = m_string.c_str();
	       ret = (unsigned char)(*(s+index));
	  }
	  break;
     }
     case TV_ULONG:
     {
	  if (index < sizeof(m_value.m_ulong))
	  {
	       unsigned char *x = (unsigned char *)&(m_value.m_ulong);
	       ret = x[index];
	  }
	  break;
     }
     case TV_LONG:
     {
	  if (index < sizeof(m_value.m_long))
	  {
	       unsigned char *x = (unsigned char *)&(m_value.m_long);
	       ret = x[index];
	  }
	  break;
     }
     case TV_DOUBLE:
     {
	  if (index < sizeof(m_value.m_double))
	  {
	       unsigned char *x = (unsigned char *)&(m_value.m_double);
	       ret = x[index];
	  }
	  break;
     }
     }
     return ret;
}

bool
TypedValue::GetBool   (void) const
{
     bool ret = 0;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  if (m_value.m_byte)
	       ret = 1;
	  break;
     }
     case TV_BOOL:
     {
	  ret = m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     case TV_VOID:
     case TV_STRING:
     {
	  signed int x = GetLong();
	  if (x)
	       ret = 1;
	  break;
     }
     case TV_ULONG:
     {
	  if (m_value.m_ulong)
	       ret = 1;
	  break;
     }
     case TV_LONG:
     {
	  if (m_value.m_long)
	       ret = 1;
	  break;
     }
     case TV_DOUBLE:
     {
	  if (m_value.m_double)
	       ret = 1;
	  break;
     }
     }
     return ret;
}

unsigned char *
TypedValue::GetByteArray(void)                  const
{
     unsigned char *ret = (unsigned char *)0;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  ret = (unsigned char *)&m_value.m_byte;
	  break;
     }
     case TV_BOOL:
     {
	  ret = (unsigned char *)&m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  ret = (unsigned char *)m_value.m_bytes;
	  break;
     }
     case TV_VOID:
     {
	  ret = (unsigned char *)m_value.m_void;
	  break;
     }
     case TV_STRING:
     {
	  const char *s = m_string.c_str();
	  ret = (unsigned char *)s;
	  break;
     }
     case TV_ULONG:
     {
	  ret = (unsigned char *)&(m_value.m_ulong);
	  break;
     }
     case TV_LONG:
     {
	  ret = (unsigned char *)&(m_value.m_long);
	  break;
     }
     case TV_DOUBLE:
     {
	  ret = (unsigned char *)&(m_value.m_double);
	  break;
     }
     }
     return ret;
}

void *
TypedValue::GetVoidPtr(void) const
{
     void *ret = (void *)0;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  ret = (void *)&m_value.m_byte;
	  break;
     }
     case TV_BOOL:
     {
	  ret = (void *)&m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  ret = (void *)m_value.m_bytes;
	  break;
     }
     case TV_VOID:
     {
	  ret = m_value.m_void;
	  break;
     }
     case TV_STRING:
     {
	  const char *s = m_string.c_str();
	  ret = (void *)s;
	  break;
     }
     case TV_ULONG:
     {
	  ret = (void *)&(m_value.m_ulong);
	  break;
     }
     case TV_LONG:
     {
	  ret = (void *)&(m_value.m_long);
	  break;
     }
     case TV_DOUBLE:
     {
	  ret = (void *)&(m_value.m_double);
	  break;
     }
     }
     return ret;
}

const char *
TypedValue::GetCharPtr(const char *fmt) const
{
     if (m_type != TV_STRING)
     {
	  // convert and use string data or temp storage;
	  // crazy stuf to keep class as const;
	  string  x = GetString(fmt);
	  TypedValue *t = (TypedValue *)this;
	  t->m_string = x.c_str();
     }
     return m_string.c_str();
}

string        
TypedValue::GetString(const char *fmt)                    const
{
     string  ret;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  char buf[20];
	  memset(buf, 0, sizeof(buf));

	  if (!fmt || !*fmt)
	  {
	       fmt = "%c";
	  }
	  _snprintf(buf, sizeof(buf),
		    fmt,
		    m_value.m_byte);
	  ret = buf;
	  break;
     }
     case TV_BOOL:
     {
	  char buf[20];
	  memset(buf, 0, sizeof(buf));

	  if (!fmt || !*fmt)
	  {
	       fmt = "%d";
	  }
	  _snprintf(buf, sizeof(buf),
		    fmt,
		    m_value.m_bool);
	  ret = buf;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  if (m_value.m_bytes)
	  {
	       ret.assign((const char *)m_value.m_bytes, m_size);
	  }
	  break;
     }
     case TV_VOID:
     {
	  if (m_value.m_bytes)
	  {
	       ret.assign((const char *)m_value.m_void, m_size);
	  }
	  break;
     }
     case TV_STRING:
     {
	  ret = m_string.c_str();
	  break;
     }
     case TV_ULONG:
     {
	  char buf[20];
	  memset(buf, 0, sizeof(buf));

	  if (!fmt || !*fmt)
	  {
	       fmt = "%lu";
	  }
	  _snprintf(buf, sizeof(buf), 
		    fmt, 
		    m_value.m_ulong);
	  ret = buf;
	  break;
     }
     case TV_LONG:
     {
	  char buf[20];
	  memset(buf, 0, sizeof(buf));

	  if (!fmt || !*fmt)
	  {
	       fmt = "%ld";
	  }
	  _snprintf(buf, sizeof(buf), 
		    fmt,
		    m_value.m_long);
	  ret = buf;
	  break;
     }
     case TV_DOUBLE:
     {
	  char buf[20];
	  memset(buf, 0, sizeof(buf));

	  if (!fmt || !*fmt)
	  {
	       fmt = "%f";
	  }
	  _snprintf(buf, sizeof(buf), 
		    fmt,
		    m_value.m_double);
	  ret = buf;
	  break;
     }
     }
     return ret;
}

unsigned int  
TypedValue::GetULong  (void)                    const
{
     unsigned int ret = 0;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  ret = (unsigned int)m_value.m_byte;
	  break;
     }
     case TV_BOOL:
     {
	  ret = (unsigned int)m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  if (m_value.m_bytes)
	  {
	       unsigned int *x = (unsigned int *)m_value.m_bytes;
	       ret = *x;
	  }

	  break;
     }
     case TV_VOID:
     {
	  if (m_value.m_void)
	  {
	       unsigned int *x = (unsigned int *)m_value.m_void;
	       ret = *x;
	  }

	  break;
     }
     case TV_STRING:
     {
	  ret = (unsigned int)atol(m_string.c_str());
	  break;
     }
     case TV_ULONG:
     {
	  ret = m_value.m_ulong;
	  break;
     }
     case TV_LONG:
     {
	  ret = (unsigned int)m_value.m_long;
	  break;
     }
     case TV_DOUBLE:
     {
	  ret = (unsigned int)m_value.m_double;
	  break;
     }
     }
     return ret;
}

signed int           
TypedValue::GetLong   (void)                    const
{
     signed int ret = 0;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  ret = (signed int)m_value.m_byte;
	  break;
     }
     case TV_BOOL:
     {
	  ret = (signed int)m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  if (m_value.m_bytes)
	  {
	       signed int *x = (signed int *)m_value.m_bytes;
	       ret = *x;
	  }

	  break;
     }
     case TV_VOID:
     {
	  if (m_value.m_void)
	  {
	       signed int *x = (signed int *)m_value.m_void;
	       ret = *x;
	  }

	  break;
     }
     case TV_STRING:
     {
	  ret = atoi(m_string.c_str());
	  break;
     }
     case TV_ULONG:
     {
	  ret = (signed int)m_value.m_ulong;
	  break;
     }
     case TV_LONG:
     {
	  ret = m_value.m_long;
	  break;
     }
     case TV_DOUBLE:
     {
	  ret = (signed int)m_value.m_double;
	  break;
     }
     }
     return ret;
}

double         
TypedValue::GetDouble (void)                    const
{
     double ret = 0;

     switch (m_type)
     {
     case TV_BYTE:
     {
	  ret = (double)m_value.m_byte;
	  break;
     }
     case TV_BOOL:
     {
	  ret = (double)m_value.m_bool;
	  break;
     }
     case TV_BYTEARRAY:
     {
	  if (m_value.m_bytes)
	  {
	       double *x = (double *)m_value.m_bytes;
	       ret = *x;
	  }

	  break;
     }
     case TV_VOID:
     {
	  if (m_value.m_void)
	  {
	       double *x = (double *)m_value.m_void;
	       ret = *x;
	  }

	  break;
     }
     case TV_STRING:
     {
	  ret = (double)atof(m_string.c_str());
	  break;
     }
     case TV_ULONG:
     {
	  ret = (double)m_value.m_ulong;
	  break;
     }
     case TV_LONG:
     {
	  ret = (double)m_value.m_long;
	  break;
     }
     case TV_DOUBLE:
     {
	  ret = m_value.m_double;
	  break;
     }
     }
     return ret;
}

TypedValue::operator unsigned char  ()          const
{
     return GetByte();
}

TypedValue::operator bool           ()          const
{
     return GetBool();
}

TypedValue::operator unsigned char *()          const
{
     return GetByteArray();
}

TypedValue::operator void *         ()          const
{
     return GetVoidPtr();
}

TypedValue::operator const char *   ()          const
{
     return GetCharPtr();
}

TypedValue::operator string          ()          const
{
     return GetString();
}

TypedValue::operator unsigned int  ()          const
{
     return GetULong();
}

TypedValue::operator          signed int  ()          const
{
     return GetLong();
}

TypedValue::operator          double()          const
{
     return GetDouble();
}

// does not change type of value;
TypedValue    &
TypedValue::operator= (unsigned char     v)
{
     SetValue(v);
     return *this;
}

TypedValue    &
TypedValue::operator= (bool              v)
{
     SetValue(v);
     return *this;
}

TypedValue    &
TypedValue::operator= (const char       *v)
{
     SetValue(v);
     return *this;
}

TypedValue    &
TypedValue::operator= (string             v)
{
     SetValue(v);
     return *this;
}

TypedValue    &
TypedValue::operator= (unsigned int     v)
{
     SetValue(v);
     return *this;
}

TypedValue    &
TypedValue::operator= (signed int              v)
{
     SetValue(v);
     return *this;
}

TypedValue    &
TypedValue::operator= (double            v)
{
     SetValue(v);
     return *this;
}

// changes type of value;
TypedValue    &
TypedValue::operator= (const TypedValue &v)
{
     switch (v.m_type)
     {
     case TV_BYTE:
     {
	  Assign(v.m_value.m_byte);
	  break;
     }
     case TV_BOOL:
     {
	  Assign(v.m_value.m_bool);
	  break;
     }
     case TV_BYTEARRAY:
     {
	  Assign(v.m_value.m_bytes, v.m_size, v.m_mDel);
	  break;
     }
     case TV_VOID:
     {
	  Assign(v.m_value.m_void, v.m_size, v.m_mDel);
	  break;
     }
     case TV_STRING:
     {
	  Assign(v.m_string.c_str());
	  break;
     }
     case TV_ULONG:
     {
	  Assign(v.m_value.m_ulong);
	  break;
     }
     case TV_LONG:
     {
	  Assign(v.m_value.m_long);
	  break;
     }
     case TV_DOUBLE:
     {
	  Assign(v.m_value.m_double);
	  break;
     }
     }
     return *this;
}


//*************************

void 
TypedValue::Init(void)
{
     memset(&m_value, 0, sizeof(m_value));
     m_type = TV_LONG;
     m_size = sizeof(m_value.m_long);
     m_mDel = 0;
}

void
TypedValue::Reset(void)
{
     if (m_mDel)
     {
	  if (m_type == TV_BYTEARRAY)
	  {
	       if (m_value.m_bytes)
	       {
		    delete m_value.m_bytes;
	       }
	       m_value.m_bytes = (unsigned char *)0;
	       m_size = 0;
	  }
	  else if (m_type == TV_VOID)
	  {
	       if (m_value.m_void)
	       {
		    unsigned char *v = (unsigned char *)m_value.m_void;
		    delete v;
	       }
	       m_value.m_void  = (void *)0;
	       m_size = 0;
	  }
     }
     m_mDel   = 0;
     m_string = "";
}

#ifdef TEST_TypedValue

#include <assert.h>

int
main(int argc, char **argv)
{
     TypedValue sValue("123");
     TypedValue lValue(sValue.GetLong());
     TypedValue dValue(sValue.GetDouble());

     if ((long)sValue != 123L) assert(0);
     if ((long)sValue >= 124L) assert(0);
     if ((long)sValue <= 122L) assert(0);

     if ((long)lValue != 123L) assert(0);
     if ((long)lValue >= 124L) assert(0);
     if ((long)lValue <= 122L) assert(0);

     if ((long)dValue != 123L) assert(0);
     if ((long)dValue >= 124L) assert(0);
     if ((long)dValue <= 122L) assert(0);

     dValue = sValue;
     if (dValue.Type() != sValue.Type()) assert(0);
     if (dValue.Size() != sValue.Size()) assert(0);

     long        l = sValue;
     string      s = sValue;

     if (l != 123) assert(0);

     s = "=>68 44\n\t";
     cout << "normal string '" << s << "'\n";
     s = TypedValue::Encode64(s.c_str());
     cout << "encode 64: '" << s << "'\n";

     s = TypedValue::Decode64(s.c_str());
     cout << "decode 64: '" << s << "'\n";

     s = "=>68 44\n\t";
     cout << "normal string '" << s << "'\n";
     s = TypedValue::URLEncode(s.c_str());
     cout << "encode 64: '" << s << "'\n";

     s = TypedValue::URLDecode(s.c_str());
     cout << "decode 64: '" << s << "'\n";

     return 0;

}

#endif
