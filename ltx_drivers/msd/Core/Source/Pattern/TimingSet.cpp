#include "TimingSet.h"

#include "DDTypes.h"
#include <assert.h>
#include <string>

TimingSet::TimingSet (const TimingSet &tset) 
    : Label(tset) 
{ 
    Init(); 
    *this = tset; 
}

TimingSet::TimingSet (const char       *name, 
                      const PinStateList &pinStateList)
    : Label(name)
{
    Init();
    m_pinStateList = new PinStateList(pinStateList);
}


// Parse .tset [ \t]+ <label> [ \t]* [=[ \t]*{<pin state list>} [ \t]*]

#define Abort ml->AddMsg(msg); return;

TimingSet::TimingSet (SourceFile *sf, MsgList *ml, ChannelMapList *cml)
{
    Init();

    assert(sf);
    assert(ml);
    assert(cml);

    const   SourceLine *sl   = sf->CurSourceLine(); 
    assert(sl);
    string             line = sl->Line();
    unsigned int       x   = line.size();
    char               *s   = new char[x+1];
    char               *h   = s;

    strncpy(s, line.c_str(), x);
    s[x] = '\0';

    string directive;

    while(*s &&  isspace(*s)) s++;  
    while(*s && !isspace(*s)) directive += *s++;

    if (_stricmp(directive.c_str(), ".tset") != 0)
    {
	NewErrorMsg(msg, ".tset directive - ");
	AddFileInfo(msg, sf, sl);
	if (!directive.empty())
	{
	    msg += "expected '.tset' not '";
	    msg += directive.c_str();
	    msg += "'";
	}
	else
	{
	    msg += "missing '.tset' directive";
	}
	delete []h;
	h = NULL;
	Abort;
    }

    unsigned int n = ml->NumMsgs();

    Label l(&s, ml, sf, sl);

    if (ml->NumMsgs() != n)
    {
	NewErrorMsg(msg, ".tset directive - ");
	AddFileInfo(msg, sf, sl);
	msg += "invalid timing set name";
	delete []h;
	h = NULL;
	Abort;
    }

    // assign channel map name;
    Name(l);

    while(*s &&  isspace(*s)) s++;      
    if (*s)
    {
	if (*s != '=')
	{
	    NewWarningMsg(msg, ".tset directive - ");
	    AddFileInfo(msg, sf, sl);
	    if (*s)
	    {
		msg += "expected '=' not '";
		msg += *s;
		msg += "'";
	    }
	    else
	    {
		msg += "missing '='";
	    }
	    ml->AddMsg(msg);
	}
	else
	{
	    s++;
	}

	while(*s &&  isspace(*s)) s++;
	if (*s != '{')
	{
	    NewWarningMsg(msg, ".tset directive - ");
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
	m_pinStateList = new PinStateList(&s, ml, cml, sf, sl);

	if (*s != '}')
	{
	    NewWarningMsg(msg, ".tset directive - ");
	    AddFileInfo(msg, sf, sl);
	    if (*s)
	    {
		msg += "expected '}' not '";
		msg += *s;
		msg += "'";
		s++;
	    }
	    else
	    {
		msg += "missing '}'";
	    }
	    ml->AddMsg(msg);
	}
	else
	{
	    s++;
	}
    }
        
    while(*s && isspace(*s)) s++;
    if (*s != '\0')
    {
	NewWarningMsg(msg, ".tset directive - ");
	AddFileInfo(msg, sf, sl);
	msg += "unexpected extra characters '";
	msg += s;
	msg += "'";
	ml->AddMsg(msg);
    }
    delete []h;
	h = NULL;

    if (DDType::GetDDType() == MTEST_DUTIO_DD1)
    {
	NewWarningMsg(msg, ".tset directive - ");
	AddFileInfo(msg, sf, sl);
	msg += "not supported by the target dynamic digital subsystem - ignoring";
	ml->AddMsg(msg);
    }
}

TimingSet::TimingSet(istream           *in,
                     MsgList           *ml)
    : Label(in, ml)
{
    Init();

    assert(in);
    assert(ml);

    try
    {
	if (!ml->AddedMsgs())
	{
	    m_pinStateList = new PinStateList(in, ml);
	}
	else
	{
	    m_pinStateList = new PinStateList;
	}
    }
    catch(...)
    {
	if (m_pinStateList) 
	{
	    delete m_pinStateList;
	    m_pinStateList = (PinStateList *)0;
	}
	throw;
   }
}


TimingSet::~TimingSet()
{ 
    if (m_pinStateList)
    {
	delete m_pinStateList;
	m_pinStateList = (PinStateList *)0;
    }
}  

#ifdef TEST_TimingSet
unsigned int
TimingSet::NumPinStates (void)               const
{ 
    if (m_pinStateList) 
    {
	return m_pinStateList->NumPinStates();
    }
    return 0;
}
#endif


#ifdef TEST_TimingSet
const PinState *
TimingSet::FindPinState(const char *name)    const
{ 
    if (m_pinStateList)
    {
	return m_pinStateList->FindPinState(name);
    }
    return (const PinState *)0;
}
#endif

bool                
TimingSet::SameTimingSet  (const TimingSet &ts) const
{
    return (SameLabel(ts) &&
	    SamePinStateList(ts)) ? 1 : 0;
}

bool                
TimingSet::SamePinStateList (const TimingSet    &ts) const
{
    return ((!m_pinStateList && !ts.m_pinStateList) ||
	    ( m_pinStateList &&  ts.m_pinStateList &&
	      m_pinStateList->SamePinStateList(*ts.m_pinStateList))) ? 1 : 0;
}

bool                
TimingSet::operator==     (const TimingSet &ts) const
{
    return (SameTimingSet(ts)) ? 1 : 0;
}

bool                
TimingSet::operator!=     (const TimingSet &ts) const
{
    return (*this == ts) ? 0 : 1;
}

bool 
TimingSet::operator==(const Label &) const
{
    return 0;
}

bool 
TimingSet::operator==(const char  *) const
{
    return 0;
}

bool 
TimingSet::operator!=(const Label &l2) const
{
    return (*this == l2) ? 0 : 1;
}

bool 
TimingSet::operator!=(const char  *l2) const
{
    return (*this == l2) ? 0 : 1;
}

bool    
TimingSet::IsDirective  (const char *line)
{
    const char *s    = line;

    if (!s || !*s) return 0;

    string directive;

    while(*s &&  isspace(*s)) s++;  
    while(*s && !isspace(*s)) directive += *s++;

    return (_stricmp(directive.c_str(), ".tset") == 0) ? 1 : 0;
}


const TimingSet &
TimingSet::operator=(const TimingSet &tset)
{ 
	if (this==&tset) return *this;
    if (m_pinStateList)
    {
	delete m_pinStateList;
	m_pinStateList = (PinStateList *)0;
    }
    Name(tset.Name());
    if (tset.m_pinStateList)
    {
	m_pinStateList = new 
	    PinStateList(*tset.m_pinStateList);
    }
    return *this;
}

#ifdef TEST_TimingSet

int
main(int argc, char **argv)
{
    char *line1 = ".chmap Pins1to8 = {1..8}";
    char *line2 = " .tset Tset1 = { Pins1to8:D , 9..16:C } ";

    MsgList ml;

    SourceFile sf;
    sf.AddSourceLine(line1, 1);
    sf.AddSourceLine(line2, 2);
    ChannelMap     chmap(&sf, &ml);
    ChannelMapList cml;
    cml.AddChannelMap(chmap);

    sf.NextSourceLine();
    TimingSet *tset = new TimingSet(&sf, &ml, &cml);

    if (ml.NumMsgs()         != 0) return 1;
    if (tset->NumPinStates() != 2) return 1;
    if (tset->FindPinState("Pins1to8") == (const PinState *)0) return 1;
    if (_stricmp(tset->Name(), "Tset1") != 0) return 1;

    char *fileName      = "TimingSet.dat";
    char *asciiFile     = "TimingSet.txt";

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    tset->WriteBinary(&bout);
    bout.close();

    delete tset;

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    tset = new TimingSet(&bin, &ml);
    bin.close();

    if (tset->NumPinStates() != 2) return 1;
    if (tset->FindPinState("pins1To8") == (const PinState *)0) return 1;

    const PinState *pinstate = tset->FindPinState("Pins1to8");
    if (!pinstate) return 1;
    if (pinstate->NumPins() != 8) return 1;

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    chmap.WriteASCII(&aout);
    tset->WriteASCII(&aout);
    aout.close();

    delete tset;
    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */

