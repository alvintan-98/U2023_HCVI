#include "ScanLabel.h"
#include <assert.h>
#include <string>

#include <cstring>

    
// copy;
ScanLabel::ScanLabel(const ScanLabel &sl) : Label(sl)
{
     Init();

     *this = sl;
}

// create;

ScanLabel::ScanLabel(const char      *name,
		     const PinList   &channelList)
     : Label(name)
{
     Init();

     m_pinList = new PinList(channelList);
}

// load from binary file;
ScanLabel::ScanLabel(istream         *in,
		     MsgList         *ml)
     : Label(in, ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  if (!ml->AddedMsgs())
	  {
	       m_pinList = new PinList(in, ml);
	  }
	  else
	  {
	       m_pinList = new PinList;
	  }
     }
     catch(...)
     {
	  throw;
    }
}

// Parse;
// .scan <label> [ \t\n]* <pin list> [ \t]*

#define Abort ml->AddMsg(msg); return;

ScanLabel::ScanLabel(SourceFile      *sf,
		     MsgList         *ml,
		     VectorLabelList *vll,
		     unsigned int    offset)
{
     Init();

     assert(sf);
     assert(ml);
     assert(vll);

     const   SourceLine *sl   = sf->CurSourceLine(); 
     assert(sl);
     string             line = sl->Line();
     unsigned int       x    = line.size();
     char               *s    = new char[x+1];
     char               *h = s;
     strncpy(s, line.c_str(), x);
     s[x] = '\0';

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     if (_stricmp(directive.c_str(), ".scan") != 0)
     {
	  NewErrorMsg(msg, ".scan directive - ");
	  AddFileInfo(msg, sf, sl);
	  if (!directive.empty())
	  {
	       msg += "expected '.scan' not '";
	       msg += directive.c_str();
	       msg += "'";
	  }
	  else
	  {
	       msg += "missing '.scan' directive";
	  }
	  delete []h;
	  h = NULL;
	  Abort;
     }

     unsigned int n = ml->NumMsgs();

     Label l(&s, ml, sf, sl);

     if (ml->NumMsgs() != n)
     {
	  NewErrorMsg(msg, ".scan directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "invalid scan name";
	  delete []h;
	  h = NULL;
	  Abort;
     }

     VectorLabel *vl = (VectorLabel *)vll->FindVectorLabel(l.Name());
     if (vl)
     {
	  NewErrorMsg(msg, ".scan directive - ");
	  AddFileInfo(msg, sf, sl);

	  if (vl->IsScan())
	  {
	       if (vl->IsDefined())
	       {
		    msg += "duplicate scan pattern defined for '";
		    msg += l.Name();
		    msg += "'";
	       }
	       else
	       {
		    vl->Offset(offset); // side effect - define vl;
		    goto assign;        // no error;
	       }
	  }
	  else
	  {
	       msg += "scan pattern names must be unique, scan pattern name '";
	       msg += l.Name();
	       msg +="' conflicts with vector label name";
	  }
	  ml->AddMsg(msg);
     }
     else
     {
	  VectorLabel vl_1(l.Name(), VL_SCAN | VL_DEFINED, offset);
	  vll->AddVectorLabel(vl_1);
     }

 assign:

     // assign scan pattern name;
     Name(l);

     while(*s && isspace(*s)) s++;
     if (!*s)
     {
	  sl   = sf->NextSourceLine(); 
	  if (!sl)
	  {
	       NewErrorMsg(msg, ".scan directive - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "missing scan channel list";
	       Abort;
	  }
	  delete []h;
	  h = NULL;
	  line            = sl->Line();
	  unsigned int xx = line.size();
	  s = h           = new char[xx+1];
	  strncpy(s, line.c_str(), xx);
	  s[xx] = '\0';
     }
    
     n = ml->NumMsgs();
     m_pinList = new PinList(&s, ml, sf, sl);
     if (ml->NumMsgs() != n)
     {
	  NewErrorMsg(msg, ".scan directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "invalid scan channel list";
	  delete []h;
	  h = NULL;
	  Abort;
     }

     while(*s && isspace(*s)) s++;
     if (*s)
     {
	  NewErrorMsg(msg, ".scan directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "unexpected extra characters in scan channel list";
	  delete []h;
	  h = NULL;
	  Abort;
     }
     delete []h;
	 h = NULL;
}


ScanLabel::~ScanLabel()
{
     if (m_pinList)
     {
	  delete m_pinList;
	  m_pinList = (PinList *)0;
     }
}
unsigned int  
ScanLabel::NumPins    (void)                   const
{
     if (!m_pinList)
     {
	  return 0;
     }
     return m_pinList->NumPins();
}


bool           
ScanLabel::SamePinList(const ScanLabel &sl)    const
{
     return ((!m_pinList && !sl.m_pinList) ||
	     ( m_pinList &&  sl.m_pinList && 
	       m_pinList->SamePinList(*(sl.m_pinList))))
	  ? 1 : 0;
}
		  
bool           
ScanLabel::SamePinList(const PinList   &pl)    const
{
     return (m_pinList && *m_pinList == pl) ? 1 : 0;
}

bool           
ScanLabel::operator== (const PinList    &pl)   const
{
     return SamePinList(pl);
}

bool           
ScanLabel::operator!= (const PinList    &pl)   const
{
     return (*this == pl) ? 0 : 1;
}

// comparision;

bool           
ScanLabel::SameLabel  (const char   *n)        const
{
     return Label::SameLabel(n);
}
    
bool           
ScanLabel::SameLabel  (const Label       &l)   const
{
     return Label::SameLabel(l);
}

bool           
ScanLabel::SameLabel  (const ScanLabel  &sl)   const   
{
     return Label::SameLabel(sl.Name());
}

bool           
ScanLabel::SameScanLabel(const ScanLabel &sl)  const
{
     return (SameLabel  (sl) &&
	     SamePinList(sl)) ? 1 : 0;
}

bool               
ScanLabel::operator== (const char *n)          const
{
     return SameLabel(n);
}

bool               
ScanLabel::operator!= (const char *n)          const
{
     return (*this == n) ? 0 : 1;
}

bool           
ScanLabel::operator== (const Label      &l)    const
{
     return SameLabel(l);
}

bool           
ScanLabel::operator!= (const Label      &l)    const
{
     return (*this == l) ? 0 : 1;
}

bool           
ScanLabel::operator==   (const ScanLabel &sl)  const
{
     return SameScanLabel(sl);
}

bool           
ScanLabel::operator!=   (const ScanLabel &sl)  const
{
     return (*this == sl) ? 0 : 1;
}

// new members;
bool    
ScanLabel::IsDirective  (const char *line)
{
     const char *s    = line;

     if (!s || !*s) return 0;

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     return (_stricmp(directive.c_str(), ".scan") == 0) ? 1 : 0;
}

const ScanLabel &
ScanLabel::operator=(const ScanLabel &sl)
{
     if(this == &sl)
	  return *this;
     if (m_pinList)
     {
	  delete m_pinList;
	  m_pinList = (PinList *)0;
     }
     Name(sl.Name());
     if (sl.m_pinList)
     {
	  m_pinList = new PinList(*(sl.m_pinList));
     }
     return *this;
}

#ifdef TEST_ScanLabel

int
main(int argc, char **argv)
{
     PinList pl;
     pl.AddPin(1);
     pl.AddPin(2);
     pl.AddPin(3);
     pl.AddPin(4);

     ScanLabel sl1("scan1", pl);

     if (!sl1.Label::SameLabel("SCAN1"))     return 1;
     if (sl1 != pl)                   return 1;
     if (sl1.NumPins() != 4)          return 1;

     char *line1 = ".scan scan1";
     char *line2 = " 1 2 3 4";

     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 2);

     MsgList         ml;
     VectorLabelList vll;

     ScanLabel sl2(&sf, &ml, &vll);

     if (ml.NumMsgs() != 0)  return 1;
     if (sl1 != sl2)         return 1;

     ScanLabel *sl3 = new ScanLabel(sl2);

     if (sl2 != *sl3)        return 1;

     char *fileName  = "ScanLabel.dat";
     char *asciiFile = "ScanLabel.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     sl3->WriteBinary(&bout);
     bout.close();

     delete sl3;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     sl3 = new ScanLabel(&bin, &ml);
     bin.close();

     if (ml.NumMsgs() != 0)  return 1;
     if (sl2 != *sl3)        return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     sl3->WriteASCII(&aout);
     sl2.WriteASCII (&aout);
     sl1.WriteASCII (&aout);

     aout.close();
     delete sl3;

     return 0;
}

#endif
