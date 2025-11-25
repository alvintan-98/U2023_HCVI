#include "PinStateList.h"
#include <assert.h>



// Parse [ \t]* [[ \t]* [<pin state> [ \t]* [, [ \t]]]* ;

#define Abort ml->AddMsg(msg); *line = s; return;

PinStateList::PinStateList(char            **line,
                           MsgList          *ml,
                           ChannelMapList   *cml,
                           const SourceFile *sf,
                           const SourceLine *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(cml);

     char *s;
     s = *line;
     while(*s && isspace(*s)) s++;

     while(*s && isalnum(*s))
     {
	  unsigned int n = ml->NumMsgs();
	  PinState *pinState = new PinState(&s, ml, cml, sf, sl);
	  if (ml->NumMsgs() == n)
	  {
	       AddPinState(pinState);
	  }
	  else
	  {
	       NewErrorMsg(msg, "pin state - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "illegal pin state definition";
	       delete pinState;
	       Abort;
	  }

	  while(*s && isspace(*s)) s++;
	  if (*s == ',') s++;
	  {
	       while(*s && isspace(*s)) s++;
	  }
     }
     *line = s;
}

PinStateList::PinStateList(const PinStateList &pinStateList)
{
     Init();
     *this = pinStateList;
}

PinStateList::PinStateList(istream *in,
                           MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t n    = 0;
     PinState *pinState = (PinState *)0;
     try
     {
	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       n = 0;

	       NewErrorMsg(msg, "pin state list - ");
	       AddMsgType(msg);

	       msg += "unable to read number of pin states - setting to zero";
	       ml->AddMsg(msg);
	  }

	  while(n)
	  {
	       pinState = new PinState(in, ml);
	       if (!ml->AddedMsgs())
	       {
		    AddPinState(pinState);
		    pinState = (PinState *)0;
		    n--;
	       }
	       else
	       {
		    delete pinState;
		    return;
	       }
	  }
     }
     catch(...)
     {
	  if (pinState) delete pinState;
	  pinState = m_pinStateList;
	  while(pinState)
	  {
	       PinState *nn = (PinState *)pinState->Next();
	       delete pinState;
	       pinState = nn;
	  }
	  m_pinStateList = (PinState *)0;
	  throw;
    }
}

PinStateList::~PinStateList()
{ 
     PinState *pinState = m_pinStateList;
     while(pinState)
     {
	  PinState *n=(PinState *)pinState->Next();
	  delete pinState;
	  pinState = n;
     }
     m_pinStateList = (PinState *)0;
}

#ifdef TEST_PinStateList
const PinState *
PinStateList::FindPinState(const char *name) const
{ 
     const PinState *pinState = m_pinStateList;
     while(pinState && name && *name)
     {
	  if (_stricmp(pinState->Name(), name) == 0)
	  {
	       return pinState;
	  }
	  pinState = (const PinState *)pinState->Next();
     }
     return (const PinState *)0;
}
#endif

const PinState *
PinStateList::AddPinState(const PinState &pinState)
{ 
     PinState *npinState = new PinState(pinState);
     return AddPinState(npinState);
}

const PinState  *
PinStateList::AddPinState(PinState *pinState)
{ 
     if (m_pinStateList)
     {
	  m_pinStateList->Add((Dlink *)pinState);
     }
     else
     {
	  m_pinStateList = pinState;
     }
     return (const PinState *)pinState;
}

bool             
PinStateList::SamePinStateList(const PinStateList &psl) const
{


     const PinState *ps1 = m_pinStateList;
     const PinState *ps2 = psl.m_pinStateList;

     while(ps1 && ps2 && *ps1 == *ps2)
     {
	  ps1 = (const PinState *)ps1->Next();
	  ps2 = (const PinState *)ps2->Next();
     }
     return (!ps1 && !ps2) ? 1 : 0;
}

bool             
PinStateList::operator==      (const PinStateList &psl) const
{
     return (SamePinStateList(psl)) ? 1 : 0;
}

bool             
PinStateList::operator!=      (const PinStateList &psl) const
{
     return (*this == psl) ? 1 : 0;
}


const PinStateList &
PinStateList::operator=(const PinStateList &pinStateList)
{ 
	if (this==&pinStateList) return *this;
     if (m_pinStateList)
     {
	  delete m_pinStateList;
	  m_pinStateList = (PinState *)0;
     }
     const PinState *pl = pinStateList.m_pinStateList;
     while(pl)
     {
	  AddPinState(*pl);
	  pl = (const PinState *)pl->Next();
     }
     return *this;
}





#ifdef TEST_PinStateList

int
main(int argc, char **argcv)
{
     char *line1 = ".chmap Pins1to8 = {1..8}";
     char *line2 = " Pins1to8:D,9 .. 16 : C ";

     MsgList ml;

     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     ChannelMap     chmap(&sf, &ml);
     ChannelMapList cml;
     cml.AddChannelMap(chmap);

     PinStateList *psl;

     psl = new PinStateList(&line2, &ml, &cml);

     if (psl->NumPinStates() != 2) return 1;
     if (psl->FindPinState("Pins1to8") == (const PinState *)0) return 1;

     char *fileName      = "PinStateList.dat";
     char *asciiFile     = "PinStateList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     psl->WriteBinary(&bout);
     bout.close();

     delete psl;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     psl = new PinStateList(&bin, &ml);
     bin.close();

     if (psl->NumPinStates() != 2) return 1;
     if (psl->FindPinState("pins1To8") == (const PinState *)0) return 1;

     const PinState *pinstate = psl->FindPinState("Pins1to8");
     if (!pinstate) return 1;
     if (pinstate->NumPins() != 8) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     chmap.WriteASCII(&aout);
     psl->WriteASCII(&aout);
     aout.close();

     delete psl;
     return 0;
}


#endif


