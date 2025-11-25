#ifndef __Pin_h__
#define __Pin_h__

#include "PatternDll.h"
#include "Dlink.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"
#include "SourceFile.h"
#include <string>

#include <iostream>
#include <fstream>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


class PatternExport Pin : public Dlink
{
 public:
     Pin(const char   *pin);
     Pin(unsigned int pin);
     Pin(const Pin    &pin);

     // parse [ \t]* <n> where n >= 1;
     Pin(char            **line, 
	 MsgList          *ml,
	 const SourceFile *sf = (const SourceFile *)0,
	 const SourceLine *sl = (const SourceLine *)0);
         
     // create from binary file;
     Pin(istream      *in,
	 MsgList      *ml); 


     unsigned int Value      (void)         const { return m_pin;      }

     bool          SamePin    (unsigned int p) const;
     bool          SamePin    (const char   *p) const;
     bool          SamePin    (const Pin    &p) const;

     bool          operator== (unsigned int p) const;
     bool          operator== (const char   *p) const;
     bool          operator== (const Pin    &p) const;

     bool          operator!= (unsigned int p) const;
     bool          operator!= (const char   *p) const;
     bool          operator!= (const Pin    &p) const;

     const char *Name(void) const		{ return m_name.c_str(); }
     void		Name(const char *l)		{ m_name = l;}

protected:

     void          Value      (unsigned int  p);
     void          Value      (const char    *p);
     void          Value      (const Pin     &p);

     const Pin    &operator=  (unsigned int  p);
     const Pin    &operator=  (const char    *p);
     const Pin    &operator=  (const Pin     &p);

 private:

     void Init(void) { m_pin = 0; }

     uint32_t m_pin;
     string m_name;
};
        
#endif
