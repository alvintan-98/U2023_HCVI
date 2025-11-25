#include "ChannelMap.h"
#include <assert.h>
#include <string>
#include <cstring>


ChannelMap::ChannelMap (const ChannelMap &chmap) 
     : Label(chmap)
{
     Init();
     *this = chmap;
}

ChannelMap::ChannelMap (const char       *name, const PinList &pinList, bool multiplex, bool hvdp) 
     : Label(name)
{
     Init();
     m_pinList = new PinList(pinList);
     m_multiplex = multiplex;
     m_hvdp = hvdp;
}

#define Abort ml->AddMsg(msg); return;

ChannelMap::ChannelMap (SourceFile *sf, MsgList *ml)
{
     Init();

     assert(sf);
     assert(ml);

     const   SourceLine *sl   = sf->CurSourceLine(); 
     assert(sl);
     string             line  = sl->Line();
     unsigned int       x    = line.size();
     char               *s    = new char[x+1];
     char               *h    = s;
     strncpy(s, line.c_str(), x);
     s[x] = '\0';

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     if (_stricmp(directive.c_str(), ".chmap") != 0)
     {
	  NewErrorMsg(msg, ".chmap directive - ");
	  AddFileInfo(msg, sf, sl);
	  if (!directive.empty())
	  {
	       msg += "expected '.chmap' not '";
	       msg += directive.c_str();
	       msg += "'";
	  }
	  else
	  {
	       msg += "missing '.chmap' directive";
	  }
	  delete []h;
	  h = NULL;
	  Abort;
     }

     unsigned int n = ml->NumMsgs();

     Label l(&s, ml, sf, sl);

     if (ml->NumMsgs() != n)	{
	  NewErrorMsg(msg, ".chmap directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "invalid channel map name";
	  delete []h;
	  h = NULL;
	  Abort;
     }

     if (_stricmp(l.Name(),"MULTIPLEX") == 0){
	  SetMultiplex();
	  n = ml->NumMsgs();
	  Label k(&s, ml, sf, sl);
	  if (ml->NumMsgs() != n)	{
	       NewErrorMsg(msg, ".chmap directive - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "invalid channel map name";
	       delete []h;
		   h = NULL;
	       Abort;
	  }
	  Name(k);
	
     }else if (_stricmp(l.Name(),"HVDP") == 0){
	  SetHVDP();
	  n = ml->NumMsgs();
	  Label k(&s, ml, sf, sl);
	  if (ml->NumMsgs() != n)	{
	       NewErrorMsg(msg, ".chmap directive - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "invalid channel map name";
	       delete []h;
		   h = NULL;
	       Abort;
	  }
	  Name(k);
	
     }else{
	  Name(l);
     }

     while(*s &&  isspace(*s)) s++;      
     if (*s != '=')
     {
		 if (*s)  {
			 NewErrorMsg(msg, ".chmap directive - ");
			 AddFileInfo(msg, sf, sl);
			 msg += "expected '=' or end of line, not'";
			 msg += *s;
			 msg += "'";
	  ml->AddMsg(msg);
     }
		 else {
			 m_pinList = new PinList();
			 delete []h;
			 h = NULL;
			 return;
		 }
     }
     else
     {
	  s++;
     }

     while(*s &&  isspace(*s)) s++;
     if (*s != '{')
     {
	  NewWarningMsg(msg, ".chmap directive - ");
	  AddFileInfo(msg, sf, sl);
	  if (*s)
	  {
	       msg += "expected '{' not '";
	       msg += *s;
	       msg += "'";
	  }
	  else
	  {
	       msg += "missing '{'";
	  }
	  ml->AddMsg(msg);
     }
     else
     {
	  s++;
     }

     while(*s &&  isspace(*s)) s++;
     m_pinList = new PinList(&s, ml);

     if (*s != '}')
     {
	  NewWarningMsg(msg, ".chmap directive - ");
	  AddFileInfo(msg, sf, sl);
	  if (*s)
	  {
	       msg += "expected '}' not '";
	       msg += *s;
	       msg += "'";
	  }
	  else
	  {
	       msg += "missing '}'";
	  }
	  ml->AddMsg(msg);
     }

     s++;
     while(*s && isspace(*s)) s++;
     if (*s != '\0')
     {
	  NewWarningMsg(msg, ".chmap directive - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "unexpected extra characters '";
	  msg += s;
	  msg += "'";
	  ml->AddMsg(msg);
     }
     delete []h;
	 h = NULL;
}

// create from binary file;
ChannelMap::ChannelMap(istream           *in,
                       MsgList           *ml)
     : Label(in, ml)
{
     Init();

     if (_stricmp(Name(),"MULTIPLEX") == 0){
	  SetMultiplex();
	  Label * l = new Label(in, ml);
	  Name(l->Name());
	  delete l;
     } else if (_stricmp(Name(),"HVDP") == 0){
	  SetHVDP();
	  Label * l = new Label(in, ml);
	  Name(l->Name());
	  delete l;
     }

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
	  if (m_pinList) 
	  {
	       delete m_pinList;
	       m_pinList = (PinList *)0;
	  }
	  throw;
     }
}

ChannelMap::~ChannelMap()
{
     if (m_pinList)
     {
	  delete m_pinList;
	  m_pinList = (PinList *)0;
     }
}


const Pin     *
ChannelMap::GetAtPin   (unsigned int index) const
{
     if (m_pinList) return (const Pin *)m_pinList->GetAtPin(index);
     return (const Pin *)0;
}

unsigned int 
ChannelMap::NumPins   (void) const
{
     if (m_pinList) return m_pinList->NumPins();
     return 0;
}

const Pin    *
ChannelMap::FirstPin  (void) const
{
     if (m_pinList)
     {
	  return m_pinList->FirstPin();
     }
     return (const Pin *)0;
}

const PinList *
ChannelMap::GetPinList(void) const
{
     return m_pinList;
}

bool           
ChannelMap::SameChannelMap(const ChannelMap &chmap) const
{
     return (SameLabel  (chmap) &&
	     SamePinList(chmap)) ? 1 : 0;
}

bool           
ChannelMap::SamePinList   (const ChannelMap &chmap) const
{
     return ((!m_pinList && !chmap.m_pinList) ||
	     ( m_pinList &&  chmap.m_pinList &&
	       m_pinList->SamePinList(*chmap.m_pinList))) ? 1 : 0;
}

bool           
ChannelMap::operator==    (const ChannelMap &chmap) const
{
     return (SameChannelMap(chmap)) ? 1 : 0;
}

bool           
ChannelMap::operator!=    (const ChannelMap &chmap) const
{
     return (*this == chmap) ? 0 : 1;
}

bool 
ChannelMap::operator==(const Label &l2) const
{
    return (SameLabel(l2)) ? 1 : 0;
}

bool 
ChannelMap::operator==(const char  *l2) const
{
    return (SameLabel(l2)) ? 1 : 0;
}

bool 
ChannelMap::operator!=(const Label &l2) const
{
    return (*this == l2) ? 0 : 1;
}

bool 
ChannelMap::operator!=(const char  *l2) const
{
    return (*this == l2) ? 0 : 1;
}

const ChannelMap &
ChannelMap::operator=(const ChannelMap &chmap)
{
	 if (this==&chmap) return *this;
     if (m_pinList)
     {
	  delete m_pinList;
	  m_pinList = (PinList *)0;
     }
     Name(chmap.Name());
     SetMultiplex(chmap.m_multiplex);
     SetHVDP(chmap.m_hvdp);
     if (chmap.m_pinList)
     {
	  m_pinList = new PinList(*(chmap.m_pinList));
     }
     return *this;
}

bool    
ChannelMap::IsDirective  (const char *line)
{
     const char *s    = line;

     if (!s || !*s) return 0;

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     return (_stricmp(directive.c_str(), ".chmap") == 0) ? 1 : 0;
}

bool    
ChannelMap::IsEva  (const char *line)
{
     const char *s    = line;

     if (!s || !*s) return 0;

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     return (_stricmp(directive.c_str(), ".eva") == 0) ? 1 : 0;
}

bool    
ChannelMap::IsWEva  (const char *line)
{
     const char *s    = line;

     if (!s || !*s) return 0;

     string directive;

     while(*s &&  isspace(*s)) s++;  
     while(*s && !isspace(*s)) directive += *s++;

     return (_stricmp(directive.c_str(), ".weva") == 0) ? 1 : 0;
}

const bool ChannelMap::IsMultiplex(void) const 
{
     if (m_multiplex == true)
	  return true;
     else 
	  return false;
}


void ChannelMap::SetMultiplex (bool val)
{
     m_multiplex = val;
}

void ChannelMap::SetHVDP (bool val)
{
     m_hvdp = val;
}

#ifdef TEST_ChannelMap


int
main(int argc, char **argv)
{
     const char *fileName  = "ChannelMapTest.dat";
     const char *asciiFile = "ChannelMapTest.txt";

     PinList pinList;

     unsigned int i;

     for(i=1; i < 10; i++)
     {
	  pinList.AddPin(i);
     }

     const char *name = "Pins1To9";

     ChannelMap *chmap = new ChannelMap(name, pinList);

     if (chmap->NumPins() != pinList.NumPins()) assert(0);

     const Pin *p1 = pinList.FirstPin();
     const Pin *p2 = chmap ->FirstPin();

     while(p1 && p2 && p1->Value() == p2->Value())
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     if (p1 || p2) assert(0);


     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     chmap->WriteBinary(&bout);
     delete chmap;

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     MsgList ml;
     chmap = new ChannelMap(&bin, &ml);

     bin.close();

     if (chmap->NumPins() != pinList.NumPins()) assert(0);

     p1 = pinList.FirstPin();
     p2 = chmap ->FirstPin();

     while(p1 && p2 && p1->Value() == p2->Value())
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     if (p1 || p2) assert(0);

     if (strcmp(chmap->Name(), name) != 0) assert(0);

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  assert(0);
     }

     chmap->WriteASCII(&aout);
     chmap->WriteASCII(&aout);

     aout.close();

     delete chmap;

     char *line = ".chmap foobar  =  { 1,2 ,5..3,}";

     SourceFile sf;

     sf.AddSourceLine(line, 1);

     chmap = new ChannelMap(&sf, &ml);

     if (chmap->NumPins()                != 5) assert(0);
     if (strcmp(chmap->Name(), "foobar") != 0) assert(0);
     if ((chmap->FirstPin())->Value()    != 1) assert(0);
     if (ml.NumMsgs()                    != 0) assert(0);

     delete chmap;

     line = ".chmap foobar_1={1..8,8..1}";
     sf.AddSourceLine(line, 2);
     sf.NextSourceLine();

     chmap = new ChannelMap(&sf, &ml);

     if (chmap->NumPins()                  != 16) assert(0);
     if (strcmp(chmap->Name(), "foobar_1") != 0) assert(0);
     if ((chmap->FirstPin())->Value()      != 1) assert(0);
     if (ml.NumMsgs()                      != 8) assert(0);

     const Pin *p = chmap->GetAtPin(9);
     if (!p)       assert(0);
     if (*p !=  7) assert(0);

     delete chmap;

     return 0;
}

#endif
