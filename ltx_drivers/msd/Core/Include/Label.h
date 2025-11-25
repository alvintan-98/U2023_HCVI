#ifndef __Label_h__
#define __Label_h__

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


class PatternExport Label : public Dlink
{
 protected:
     Label() { Init(); }

 public:

     // copy;
     Label(const Label &l);

     // Parse [ \t]* (A-Za-z) [A-Za-z0-9_]*
     Label(char            **line, 
	   MsgList          *ml, 
	   const SourceFile *sf = (const SourceFile *)0, 
	   const SourceLine *sl = (const SourceLine *)0,
	   const bool        allowDash = 0);

     // construct from binary image;
     Label(istream          *in,
	   MsgList          *ml);

     Label(const char *name);

     const char *Name(void)                const { return m_name.c_str(); }

     // returns sizeof label 0 if not a label syntax;
     // may not have leading whitespace!!
     static unsigned int IsLabel(const char *s);

     // case insensitive comparision;

     bool SameLabel (const Label &l2) const;
     bool SameLabel (const char  *l2) const;

     bool operator==(const Label &l2) const;
     bool operator==(const char  *l2) const;
     bool operator!=(const Label &l2) const;
     bool operator!=(const char  *l2) const;

 protected:

     void         Name     (const char    *l) { m_name = l;        }
     void         Name     (const Label   &l) { m_name = l.m_name; }

     const Label &operator=(const char    *l);
     const Label &operator=(const Label   &l);

 private:

     void Init(void) {;}

     string m_name;
};

#endif
