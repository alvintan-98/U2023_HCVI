#include "Pin.h"
#include "DDTypes.h"
#include <assert.h>
#include <stdlib.h>
#include <ctype.h>

Pin::Pin(const char  *pin)
{
     Init();

     assert(pin && isdigit(*pin));

     m_pin = (unsigned int)atol(pin);
}

Pin::Pin(unsigned int pin)
{
     Init();

     assert(pin || DDType::GetDDType() == LTXFX_DD1); // FX allows pin 0

     m_pin = pin;
}

Pin::Pin(const Pin    &pin) : Dlink()
{
     Init();

     *this = pin;
     m_name = pin.m_name;
}

#define Abort ml->AddMsg(msg); *line = s; return;

Pin::Pin(char            **line, 
         MsgList          *ml,
         const SourceFile *sf,
         const SourceLine *sl)
{
     Init();

     assert(line && *line);
     assert(ml);

     char *s;
    
     s = *line;
     while(*s && isspace(*s)) s++;
     if (isdigit(*s))
     {
	  Value(s);
	  while(*s && isdigit(*s)) s++;

	  if (m_pin == 0 && DDType::GetDDType() != LTXFX_DD1)
	  {
	       NewErrorMsg(msg, "pin - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "pin numbers must be greater than 0";
	       Abort;
	  }
     }
     else
     {
	  NewErrorMsg(msg, "pin - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "expected integer value";
	  if (*s)
	  {
	       msg += " not '";
	       msg += *s;
	       msg += "'";
	  }
	  Abort;
     }
     *line = s;
}

Pin::Pin(istream *in,
         MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  if (!BinaryFile::Read32BitLong(in, &m_pin))
	  {
	       m_pin = 0;

	       NewErrorMsg(msg, "pin - ");
	       AddMsgType(msg);
	       msg += "bad file read setting pin value to 0";
	       ml->AddMsg(msg);
	  }
     }
     catch(...)
     {
	  throw; // pass exception up;
     }
}


void          
Pin::Value      (unsigned int  p)
{
     m_pin = p;
}

void          
Pin::Value      (const char    *p)
{
     m_pin = (unsigned int)atol(p);
}

void          
Pin::Value      (const Pin     &p)
{
     m_pin = p.m_pin;
}

bool          
Pin::SamePin    (unsigned int p) const
{
     return (m_pin == p) ? 1 : 0;
}

bool          
Pin::SamePin    (const char   *p) const
{
     Pin np(p);
     return SamePin(np);
}

bool          
Pin::SamePin    (const Pin    &p) const
{
     return (m_pin == p.m_pin) ? 1 : 0;
}

bool          
Pin::operator== (unsigned int p) const
{
     return (SamePin(p)) ? 1 : 0;
}

bool          
Pin::operator== (const char   *p) const
{
     return (SamePin(p)) ? 1 : 0;
}

bool          
Pin::operator== (const Pin    &p) const
{
     return (SamePin(p)) ? 1 : 0;
}


bool          
Pin::operator!= (unsigned int p) const
{
     return (*this == p) ? 0 : 1;
}

bool          
Pin::operator!= (const char   *p) const
{
     return (*this == p) ? 0 : 1;
}


bool          
Pin::operator!= (const Pin    &p) const
{
     return (*this == p) ? 0 : 1;
}


const Pin    &
Pin::operator=  (unsigned int  p)
{
     Value(p);
     return *this;
}

const Pin    &
Pin::operator=  (const char    *p)
{
     Value(p);
     return *this;
}

const Pin &
Pin::operator=(const Pin &p)
{
     Value(p);
     return *this;
}
