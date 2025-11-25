#include "PinState.h"
#include <assert.h>


PinState::PinState(const PinState &pinState) 
     : Label(pinState)
{
     Init();

     *this = pinState;
}

PinState::PinState(istream *in,
                   MsgList *ml) 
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

	  if (!ml->AddedMsgs())
	  {
	       unsigned char state;
	       in->read((char *)&state, 1);
	       if (in->gcount() != 1)
	       {
		    m_pinDriveState = PINSTATE_DRIVE; 

		    NewErrorMsg(msg, "pin state - ");
		    AddMsgType(msg);

		    msg += "unable to read pin state - setting to drive";

		    ml->AddMsg(msg);
	       }
	       else 
	       {
		    m_pinDriveState = (PinDriveState)state;
	       }
	  }
     }
     catch (...)
     {
	  throw;
     }
}

#define Abort ml->AddMsg(msg); *line = s; return;

// parse <PinState>   := <PinList>    [ \t]* : [ \t]*C|D
// parse <PinState>   := <ChannelMap> [ \t]* : [ \t]*C|D
PinState::PinState (char            **line, 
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

     if (!*s)
     {
	  NewErrorMsg(msg, "pin state - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "expected channel map name or pin list";
	  Abort;
     }
     else if (!isdigit(*s))
     {
	  // channel map;
	  unsigned int n = ml->NumMsgs();
	  Label l(&s, ml, sf, sl);
	  if (n != ml->NumMsgs())
	  {
	       NewErrorMsg(msg, "pin state - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "illegal channel map name";
	       Abort;
	  }

	  Name(l);
	  const ChannelMap *chmap = cml->FindChannelMap(l.Name());
	  if (!chmap)
	  {
	       NewErrorMsg(msg, "pin state - ");
	       AddFileInfo(msg, sf, sl);
	       msg += "undefined channel map name '";
	       msg += l.Name();
	       msg += "' - the channel map name must be defined prior to use";
	       Abort;
	  }
	  else
	  {
	       const PinList *pl = chmap->GetPinList();
	       if (pl)
	       {
		    m_pinList = new PinList(*pl);
	       }
	  }
     }
     else
     {
	  m_pinList = new PinList(&s, ml, sf, sl);
     }

     while(*s && isspace(*s)) s++;

     if (*s != ':')
     {
	  NewWarningMsg(msg, "pin state - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "expected ':'";
	  if (*s)
	  {
	       msg += " not '";
	       msg += *s;
	       msg += "'";
	       s++;
	  }
	  ml->AddMsg(msg);
     }
     else
     {
	  s++;
     }

     while(*s && isspace(*s)) s++;
     if (*s == 'C' || *s == 'c')
     {
	  m_pinDriveState = PINSTATE_COMPARE;
	  s++;
     }
     else if (*s == 'D' || *s == 'd')
     {
	  m_pinDriveState = PINSTATE_DRIVE;
	  s++;
     }
     else
     {
	  NewWarningMsg(msg, "pin state - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "expected 'D' or 'C'";
	  if (*s)
	  {
	       msg += " not '";
	       msg += *s;
	       msg += "'";
	       s++;
	  }
	  msg += " assuming 'D'";
	  ml->AddMsg(msg);
     }
     *line = s;
}

PinState::~PinState()
{
     if (m_pinList)
     {
	  delete m_pinList;
	  m_pinList = (PinList *)0;
     }
}

#ifdef TEST_PinState
unsigned int 
PinState::NumPins   (void) const 
{ 
     if (m_pinList) 
     {
	  return m_pinList->NumPins();
     }
     return 0;
}
#endif

#ifdef TEST_PinState
const Pin    *
PinState::FindPin   (unsigned int v)     const
{ 
     if (m_pinList) 
     {
	  return m_pinList->FindPin(v);
     }
     return (const Pin *)0;
} 
#endif

#ifdef TEST_PinState
PinDriveState  
PinState::DriveState(void)               const 
{ 
     return m_pinDriveState; 
}
#endif

bool           
PinState::SamePinState     (const PinState &ps)  const
{
     return (SameLabel        (ps) &&
	     SamePinDriveState(ps) &&
	     SamePinList      (*ps.m_pinList)) ? 1 : 0;
}

bool           
PinState::SamePinDriveState(const PinState       &ps)  const
{
     return (m_pinDriveState == ps.m_pinDriveState) ? 1 : 0;
}

bool           
PinState::SamePinDriveState(PinDriveState pds)   const
{
     return (m_pinDriveState == pds) ? 1 : 0;
}

bool           
PinState::SamePinList      (const PinList  &pl)  const
{
     return (m_pinList && m_pinList->SamePinList(pl)) ? 1 : 0;
}

bool           
PinState::operator==       (const PinState &ps)  const
{
     return (SamePinState(ps)) ? 1 : 0;
}

bool           
PinState::operator==       (const PinList  &pl)  const
{
     return (SamePinList(pl)) ? 1 : 0;
}

bool           
PinState::operator==       (PinDriveState   pds) const
{
     return (SamePinDriveState(pds)) ? 1 : 0;
}

bool           
PinState::operator!=       (const PinState &ps)  const
{
     return (*this == ps) ? 0 : 1;
}
    
bool           
PinState::operator!=       (const PinList  &pl)  const
{
     return (*this == pl) ? 0 : 1;
}

bool           
PinState::operator!=       (PinDriveState   pds) const
{
     return (*this == pds) ? 0 : 1;
}

bool 
PinState::operator==(const Label &) const
{
    return false;
}

bool 
PinState::operator==(const char  *) const
{
    return false;
}

bool 
PinState::operator!=(const Label &) const
{
    return true;
}

bool 
PinState::operator!=(const char*) const
{
    return true;
}


const PinState &
PinState::operator=(const PinState &pinState)
{
	if (this==&pinState) return *this;
     if (m_pinList)
     {
	  delete m_pinList;
	  m_pinList = (PinList *)0;
     }
     Name(pinState);
     m_pinList       = new PinList(*(pinState.m_pinList));
     m_pinDriveState = pinState.m_pinDriveState;
     return *this;
}

#ifdef TEST_PinState

int
main(int argc, char **argv)
{
     char *line1 = ".chmap Pins1to8 = {1..8}";
     char *line2 = "Pins1to8:D,9 .. 16 : C, ";

     MsgList ml;

     SourceFile sf;
     sf.AddSourceLine(line1, 2);
     ChannelMap     chmap(&sf, &ml);
     ChannelMapList cml;

     cml.AddChannelMap(chmap);

     PinState *pinState1, *pinState2;

     pinState1 = new PinState(&line2, &ml, &cml);
     if (ml.NumMsgs()            != 0  )              return 1;
     if (*line2                  != ',')              return 1;
     if (pinState1->NumPins()    != chmap.NumPins())  return 1;
     if (pinState1->DriveState() != PINSTATE_DRIVE)   return 1;
     if (!pinState1->FindPin(1))                      return 1;

     line2++;

     pinState2 = new PinState(&line2, &ml, &cml);
     if (ml.NumMsgs()            != 0  )              return 1;
     if (*line2                  != ',')              return 1;
     if (pinState2->NumPins()    != 8)                return 1;
     if (pinState2->DriveState() != PINSTATE_COMPARE) return 1;
     if (!pinState2->FindPin(9))                      return 1;

     char *fileName  = "PinState.dat";
     char *asciiFile = "PinState.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     pinState1->WriteBinary(&bout);
     pinState2->WriteBinary(&bout);
     bout.close();

     delete pinState1;
     delete pinState2;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     pinState1 = new PinState(&bin, &ml);
     pinState2 = new PinState(&bin, &ml);
     bin.close();

     if (pinState1->NumPins()    != chmap.NumPins())  return 1;
     if (pinState1->DriveState() != PINSTATE_DRIVE)   return 1;
     if (!pinState1->FindPin(1))                      return 1;

     if (pinState2->NumPins()    != 8)                return 1;
     if (pinState2->DriveState() != PINSTATE_COMPARE) return 1;
     if (!pinState2->FindPin(9))                      return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     chmap.WriteASCII(&aout);
     pinState1->WriteASCII(&aout);
     pinState2->WriteASCII(&aout);

     aout.close();

     delete pinState1;
     delete pinState2;

     return 0;
}

#endif
