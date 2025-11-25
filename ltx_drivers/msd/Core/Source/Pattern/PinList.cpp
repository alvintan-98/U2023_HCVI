#include "PinList.h"
#include "DDTypes.h"
#include <assert.h>

PinList::PinList (const PinList &pinList) : Dlink()
{
     Init();

     Pin *pin = pinList.m_pinList;
     while(pin)
     {
         Pin npin (pin->Value());
         npin.Name(pin->Name());
         AddPin(npin);
         pin = (Pin *)pin->Next();
     }
}

PinList::PinList()
{
     Init();
}

// parse <PinList>   := ([ \t]* <pin> | <pin range> [ \t]* [,[ \t]*])* ;
//       <pin range> := <pin> [ \t]* .. [ \t]* <pin>                   ;

#define Abort ml->AddMsg(msg); *line = s; return;

PinList::PinList (char            **line, 
                  MsgList          *ml,
                  const SourceFile *sf,
                  const SourceLine *sl,
                  int                n)
{
     Init();

     assert(line && *line);
     assert(ml);

     char *s;
     s = *line;

     while(*s && isspace(*s)) s++;

     while(*s && isdigit(*s) && n)
     {
	  Pin pin1(&s, ml, sf, sl);

	  while(*s && isspace(*s)) s++;
	  if (*s == '.' && *(s+1) == '.')
	  {
	       s += 2;
	       while(*s && isspace(*s)) s++;
	       if (!*s || !isdigit(*s))
	       {
		    NewErrorMsg(msg, "channel list - ");
		    AddFileInfo(msg, sf, sl);
		    if (*s)
		    {
			 msg += "missing channel range, '";
			 msg += pin1.Value();
			 msg += "'..<n>";
		    }
		    else
		    {
			 msg += "illegal channel range, '";
			 msg += pin1.Value();
			 msg += "'..'";
			 msg += *s;
			 msg += "' expected <n>";
		    }
		    Abort;
	       }
	       Pin pin2(&s, ml, sf, sl);

	       unsigned int i, nn;
	       i = pin1.Value();
	       nn = pin2.Value();

	       if (i == 0 && DDType::GetDDType() != LTXFX_DD1)
	       {
		    NewWarningMsg(msg, "channel list - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "Illegal channel number '0', ";
		    msg += "channel numbers start at '1'";
		    ml->AddMsg(msg);
		    i = 1;
	       }

	       if (nn == 0 && DDType::GetDDType() != LTXFX_DD1)
	       {
		    NewWarningMsg(msg, "channel list - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "Illegal channel number '0', ";
		    msg += "channel numbers start at '1'";
		    ml->AddMsg(msg);
		    nn = 1;
	       }

	       if (i < nn)
	       {
		    while(i <= nn)
		    {
			 if (FindPin(i))
			 {
			      NewWarningMsg(msg, "channel list - ");
			      AddFileInfo(msg, sf, sl);
			      msg += "duplicate channel number '";
			      msg += i;
			      msg += "' in list";
			      ml->AddMsg(msg);
			 }
			 AddPin(i++);
		    }
	       }
	       else
	       {
		    while(i >= nn)
		    {
			 if (FindPin(i))
			 {
			      NewWarningMsg(msg, "channel list - ");
			      AddFileInfo(msg, sf, sl);
			      msg += "duplicate channel number '";
			      msg += i;
			      msg += "' in list";
			      ml->AddMsg(msg);
			 }
			 AddPin(i);
             // in FX digital pin can be 0, so extra code to avoid infinite loop
             if (i == 0) 
                 break;
             else
                 i--;
		    }
	       }
	  }
	  else
	  {
	       unsigned int i = pin1.Value();

	       if (FindPin(i))
	       {
		    NewWarningMsg(msg, "channel list - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "duplicate channel number '";
		    msg += i;
		    msg += "' in list";
	       }
	       if (i == 0 && DDType::GetDDType() != LTXFX_DD1)
	       {
		    NewWarningMsg(msg, "channel list - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "Illegal channel number '0', ";
		    msg += "channel numbers start at '1'";
		    ml->AddMsg(msg);
		    i = 1;
	       }
	       AddPin(i);
	  }

	  while(*s && isspace(*s)) s++;
	  if (*s == ',')
	  {
	       s++;
	       while(*s && isspace(*s)) s++;
	  }
	  if (n > 0) n--;
     }
     *line = s;
}

PinList::PinList (istream    *in,
                  MsgList    *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t numPins = 0;
     Pin *pin              = (Pin *)0;

     try
     {
	  if (!BinaryFile::Read32BitLong(in, &numPins))
	  {
	       numPins = 0;

	       NewErrorMsg(msg, "pinlist - ");
	       AddMsgType(msg);
	       msg += "unable to read pin count";
	       ml->AddMsg(msg);
	  }

	  unsigned int i;
	  for(i=0; i < numPins; i++)
	  {
	       pin = new Pin(in, ml);
	       if (!ml->AddedMsgs())
	       {
		    AddPin(pin);
		    pin = (Pin *)0;
	       }
	       else
	       {
		    delete pin;
		    return;
	       }
	  }
     }
     catch (...)
     {
	  if (pin) delete pin;
	  pin = m_pinList;
	  while(pin)
	  {
	       Pin *n = (Pin *)pin->Next();
	       delete pin;
	       pin = n;
	  }
	  m_pinList = m_lastPin = (Pin *)0;
	  m_numPins = 0;

	  throw;
     }
}

PinList::~PinList()
{
     Pin *pin = m_pinList;
     while(pin)
     {
	  Pin *n = (Pin *)pin->Next();
	  delete pin;
	  pin = n;
     }
     m_pinList = m_lastPin = (Pin *)0;
     m_numPins = 0;
}


const Pin *
PinList::GetAtPin(unsigned int index) const
{
     if (m_pinList)
     {
	  return (const Pin *)m_pinList->GetAt(index);
     }
     return (const Pin *)0;
}

const Pin *
PinList::FirstPin(void)               const
{
     return m_pinList;
}

const Pin *
PinList::FindPin (unsigned int v)   const
{
     if (m_pinList)
     {
	  const Pin *pin = m_pinList;
	  while(pin)
	  {
	       if (pin->Value() == v)
		    return pin;
	       pin = (const Pin *)pin->Next();
	  }
     }
     return (const Pin *)0;
}


unsigned int 
PinList::NumPins(void) const
{
     return m_numPins;
}


const Pin *
PinList::AddPin(unsigned int  v)
{
     Pin *pin = new Pin(v);
     return AddPin(pin);
}

const Pin *
PinList::AddPin(const Pin     &v)
{
     Pin *pin = new Pin(v);
     return AddPin(pin);
}

const Pin *
PinList::AddPin(Pin     *pin)
{
     if (m_lastPin)
     {
	  m_lastPin->Add((Dlink *)pin, DLINK_ADD_AFTER_THIS);
	  m_lastPin = pin;
	  m_numPins++;
     }
     else
     {
	  m_pinList = m_lastPin = pin;
	  m_numPins = 1;
     }
     return (const Pin *)pin;
}

bool           
PinList::SamePinList(const PinList &pl) const
{
     const Pin *p1 = m_pinList;
     const Pin *p2 = pl.m_pinList;
    
     while(p1 && p2 && *p1 == *p2)
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     return (!p1 && !p2) ? 1 : 0;
}

bool           
PinList::operator== (const PinList &pl) const
{
     return (SamePinList(pl)) ? 1 : 0;
}

bool           
PinList::operator!= (const PinList &pl) const
{
     return (*this == pl) ? 0 : 1;
}

const PinList  &
PinList::operator=(const PinList &pinList)
{
     Pin *pin = m_pinList;
     while(pin)
     {
	  Pin *n = (Pin *)pin->Next();
	  delete pin;
	  pin = n;
     }
     m_pinList = (Pin *)0;

     pin = pinList.m_pinList;
     while(pin)
     {
	  AddPin(*pin);
	  pin = (Pin *)pin->Next();
     }
     return *this;
}

#ifdef TEST_PinList

int
main(int argc, char **argv)
{
     const char *fileName = "PinListTest.dat";
     const char *asciiFile = "PinListTest.txt";

     PinList pinList;
     MsgList ml;

     unsigned int i;

     for(i=1; i < 10; i++)
     {
	  pinList.AddPin(i);
     }
     if (pinList.NumPins() != i-1) assert(0);

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     pinList.WriteBinary(&bout);

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin) 
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     PinList *pl = new PinList(&bin, &ml);
     bin.close();

     if (pinList.NumPins() != pl->NumPins()) assert(0);

     const Pin *p1 = pinList.FirstPin();
     const Pin *p2 = pl    ->FirstPin();

     while(p1 && p2 && p1->Value() == p2->Value())
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     if (p1 || p2) assert(0);

     delete pl;

     pl = new PinList(pinList);

     if (pinList.NumPins() != pl->NumPins()) assert(0);

     p1 = pinList.FirstPin();
     p2 = pl    ->FirstPin();

     while(p1 && p2 && p1->Value() == p2->Value())
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     if (p1 || p2) assert(0);

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  assert(0);
     }

     pl->WriteASCII(&aout);

     aout.close();

     delete pl;

     char  **linePtr;
     char   *line;

     line     = "1..2,5..3 ,6 7,8,}";
     linePtr  = &line;

     pl = new PinList(linePtr, &ml);

     if (pl->NumPins() != 8)   assert(0);
     if (ml.NumMsgs()  != 0)   assert(0);
     if (**linePtr     != '}') assert(0);

     const Pin *p = pl->GetAtPin(3);
     if (*p != 4)              assert(0);

     delete pl;

     return 0;
}

#endif
