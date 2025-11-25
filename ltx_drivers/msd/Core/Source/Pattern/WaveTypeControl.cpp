#include "WaveTypeControl.h"
#include "MatchWord.h"

#include <assert.h>

typedef struct
{
     const char    *name;
     unsigned int   min;
     unsigned int  ddType;
} WTOpcode;

static WTOpcode opcodes[] = 
{
     { "hold",          4, LTXFX_DD1 },
     { "next",          4, LTXFX_DD1 },
     { "start",         5, LTXFX_DD1 },
     { (const char *)0, 0, LTXFX_DD1 },
};

// create default
WaveTypeControl::WaveTypeControl()
{
     Init();
}

// create default
WaveTypeControl::WaveTypeControl(const WaveType &wt,
				 WaveTypeOpcode wto)
				 
{
     Init();

     assert(wto >= WTC_HOLD && wto < WTC_LAST);
     assert(wt.Name());

     m_waveTypeOpcode  = wto;
     m_waveType        = new WaveType(wt);
}


// copy;
WaveTypeControl::WaveTypeControl(const WaveTypeControl &wtc)
{
     Init();

     *this = wtc;
}

// Load from binary file;
WaveTypeControl::WaveTypeControl(istream *in,
				 MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  unsigned char c;

	  in->read((char *)&c, 1);
	  if ((WaveTypeOpcode)c >= WTC_LAST)
	  {
	       NewErrorMsg(msg, "wave type control - unable to read opcode");
	       ml->AddMsg(msg);
	       return;
	  }
	  m_waveTypeOpcode = (WaveTypeOpcode)c;
	  m_waveType       = new WaveType(in, ml);
     }
     catch (...)
     {
	  throw;
     }
}

// Parse
WaveTypeControl::WaveTypeControl(char                 **line,
				 MsgList               *ml,
				 const PatternHeader   *ph,
				 const SourceFile      *sf,
				 const SourceLine      *sl)
{
     assert(line && *line);
     assert(ml);
     assert(ph);

     Init();

     MsgList mml;

     char *s = *line;
     char *t = s;

     while(*s && isspace(*s)) s++;
     unsigned int n = Label::IsLabel(s);

     t = s;

     // move t past label to '='
     t += n;
     while(*t && isspace(*t)) t++;

     if (n && *t == '=')
     {
	  t++;
	  while(*t && isspace(*t)) t++;

	  Label wn(&s, ml, sf, sl);
	  s = t;

	  const WaveTypeList *wtl = ph->GetWaveTypeList();
	  assert(wtl);

	  const WaveType     *wt  = wtl->FindWaveType(wn.Name());
	  if (!wt)
	  {
	       NewErrorMsg(msg, "wave type control - undefined wave type name '");
	       msg += wn.Name();
	       msg += "' - ignoring directive";
	       ml->AddMsg(msg);
	       *line = s;
	       return;
	  }

	  unsigned int i;
	  for(i=0; opcodes[i].name != (const char *)0; i++)
	  {
	       if (MatchWord::IgnoreCaseAndSpace(&s, opcodes[i].name))
	       {
		    break;
	       }
	  }

	  if (opcodes[i].name != (const char *)0)
	  {
	       m_waveTypeOpcode = (WaveTypeOpcode)i;
	       m_waveType       = new WaveType(*wt);
	  }
	  else
	  {
	       NewErrorMsg(msg, "wave type control");
	       if (*s)
	       {
		    msg += " - undefined opcode '";
		    msg += s;
		    msg += "'";
	       }
	       else
	       {
		    msg += " - missing opcode - ignoring directive";
	       }
	       ml->AddMsg(msg);

	       // skip bad opcode
	       while(*s && !isspace(*s)) s++;
	  }

     }

     *line = s;
}

WaveTypeControl::~WaveTypeControl()
{
     if (m_waveType)
     {
	  delete m_waveType;
	  m_waveType = (WaveType *)0;
     }
}

// is <wave type name> ... 
bool 
WaveTypeControl::IsStatement(const char *s, const PatternHeader *ph)
{
     assert(s);
     assert(ph);

     const WaveTypeList *wtl = ph->GetWaveTypeList();
     if (wtl && Label::IsLabel(s))
     {
	  
	  while(*s && isspace(*s)) s++;
	  MsgList ml;

	  unsigned int x = strlen(s);
	  char *tmp = new char[x+1];
	  strncpy(tmp, s, x);
	  tmp[x] = '\0';
	  char *line = tmp;

	  Label l(&line, &ml); 
	  const char *n = l.Name();
	  if (n && *n && wtl->FindWaveType(n))
	  {
	       delete [] tmp;
	       return true;
	  }
	  delete [] tmp;
     }
     return false;
}

WaveTypeOpcode   
WaveTypeControl::GetWaveTypeOpcode  (void) const
{
     return m_waveTypeOpcode;
}


bool             
WaveTypeControl::SameWaveTypeControl(const WaveTypeControl &wtc) const
{
     return (m_waveTypeOpcode == wtc.m_waveTypeOpcode &&
	     m_waveType       && wtc.m_waveType       &&
	     m_waveType->SameWaveType(*wtc.m_waveType))
	  ? true : false;
}

bool             
WaveTypeControl::operator==         (const WaveTypeControl &wtc) const
{
     return SameWaveTypeControl(wtc);
}

bool             
WaveTypeControl::operator!=         (const WaveTypeControl &wtc) const
{
     return (SameWaveTypeControl(wtc)) ? false : true;
}

WaveTypeControl &
WaveTypeControl::operator=          (const WaveTypeControl &wtc)
{
	if (this==&wtc) return *this;
     assert(wtc.m_waveType);

     if (m_waveType)
     {
	  delete m_waveType;
	  m_waveType = (WaveType *)0;
     }

     m_waveTypeOpcode = wtc.m_waveTypeOpcode;
     m_waveType       = new WaveType(*wtc.m_waveType);
     return *this;
}

#ifdef TEST_WaveTypeControl

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     char *line1 = ".wavetype W1 dspsend serial msb 256 = { 1..16 }";
     char *line2 = ".wavetype A1 capture serial lsb 256 = { 1..16 }";
     char *line3 = "A1=next";

     MsgList        ml;
     ChannelMapList cml;

     WaveType w1(&line1, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveType a1(&line2, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveTypeList wtl;
     wtl.AddWaveType(w1);
     wtl.AddWaveType(a1);

     PatternHeader ph;
     ph.SetWaveTypeList(&wtl);

     if (wtl.NumWaveTypes() != 2) return 1;

     if (!WaveTypeControl::IsStatement(line3, &ph)) return 1;

     WaveTypeControl wtc(&line3, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;

     WaveTypeControl wtc2(a1, WTC_NEXT);
     if (wtc2 != wtc) return 1;

     char *fileName = "WaveTypeControl.dat";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wtc.WriteBinary(&bout);
     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     WaveTypeControl *nwtc = new WaveTypeControl(&bin,
						 &ml);

     if (ml.NumMsgs() != 0) return 1;

     if (*nwtc != wtc) return 1;

     fileName = "WaveTypeControl.txt";

     ofstream aout(fileName, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     nwtc->WriteASCII(&aout);
     wtc.WriteASCII(&aout);

     aout.close();
     delete nwtc;

     return 0;
}

#endif


/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
