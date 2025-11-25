#include "WaveFormControl.h"
#include "MatchWord.h"

#include <assert.h>

typedef struct
{
     const char    *name;
     unsigned int   min;
     unsigned int  ddType;
} WFOpcode;

static WFOpcode opcodes[] = 
{
     { "laddr",                      5,  LTXFX_DD1 },
     { "lcntr",                      5,  LTXFX_DD1 },
     { "laddr indirect dspsend",    22,  LTXFX_DD1 },
     { "lcntr indirect dspsend",    22,  LTXFX_DD1 },
     { "laddr indirect capture",    22,  LTXFX_DD1 },
     { "lcntr indirect capture",    22,  LTXFX_DD1 },
     { "laddr indirect regsend",    22,  LTXFX_DD1 },
     { "lcntr indirect regsend",    22,  LTXFX_DD1 },
     { (const char *)0,              0, LTXFX_DD1 },
};

// create default
WaveFormControl::WaveFormControl()
{
     Init();
}

// create default
WaveFormControl::WaveFormControl(WaveFormOpcode wfo,
				 const WaveForm *wf)
{
     Init();

     assert(wfo >= WFC_LADDR && wfo < WFC_LAST);

     m_waveFormOpcode  = wfo;
     if (wfo == WFC_LADDR || wfo == WFC_LCNTR)
     {
	  assert(wf);
	  assert(wf->Name());

	  m_waveForm        = new WaveForm(*wf);
     }
}


// copy;
WaveFormControl::WaveFormControl(const WaveFormControl &wfc)
{
     Init();

     *this = wfc;
}

// Load from binary file;
WaveFormControl::WaveFormControl(istream *in,
				 MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  unsigned char c;

	  in->read((char *)&c, 1);
	  if ((WaveFormOpcode)c >= WFC_LAST)
	  {
	       NewErrorMsg(msg, "wave form control - unable to read opcode");
	       ml->AddMsg(msg);
	       return;
	  }
	  m_waveFormOpcode = (WaveFormOpcode)c;
	  if (m_waveFormOpcode >= WFC_LADDR && m_waveFormOpcode <= WFC_LCNTR)
	  {
	       m_waveForm       = new WaveForm(in, ml);
	  }
     }
     catch (...)
     {
	  throw;
     }
}

// Parse
WaveFormControl::WaveFormControl(char                 **line,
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

     while(*s && isspace(*s)) s++;

     int i = WFC_LAST-1;
     while(i >= 0)
     {
	  if (MatchWord::IgnoreCaseAndSpace(&s, opcodes[i].name))
	  {
	       break;
	  }
	  i--;
     }

     if (i < 0)
     {
	  NewErrorMsg(msg, "wave for control - illegal statement syntax - ignoring directive");
	  ml->AddMsg(msg);
	  s += 5; // must have been laddr or lcntr or we should not be here
	  *line = s;
	  return;
     }

     m_waveFormOpcode = (WaveFormOpcode)i;

     if (m_waveFormOpcode >= WFC_LADDR && m_waveFormOpcode <= WFC_LCNTR)
     {
	  while(*s && isspace(*s)) s++;
	  
	  if (*s != '=')
	  {
	       NewWarningMsg(msg, "wave form control");
	       if (*s)
	       {
		    msg += " - expected '=' not '";
		    msg += *s;
		    msg += "'";
	       }
	       else
	       {
		    msg += " - missing expected '='";
	       }
	       ml->AddMsg(msg);
	  }
	  else
	  {
	       s++;
	  }
	  while(*s && isspace(*s)) s++;

	  unsigned int n = Label::IsLabel(s);
	  if (!n)
	  {
	       NewErrorMsg(msg, "wave form control - missing wave form name - ignoring directive");
	       ml->AddMsg(msg);
	       *line = s;
	       return;
	  }

	  Label wfn(&s, ml, sf, sl);
	       
	  const WaveFormList *wfl = ph->GetWaveFormList();
	  assert(wfl);

	  const WaveForm *wf = wfl->FindWaveForm(wfn.Name());
	  if (!wf)
	  {
	       NewErrorMsg(msg, "wave form control - wave form name '");
	       msg += wfn.Name();
	       msg += "' is undefined - ignoring directive";
	       *line = s;
	       ml->AddMsg(msg);
	       return;
	  }

	  m_waveForm = new WaveForm(*wf);
     }

     *line = s;
}

WaveFormControl::~WaveFormControl()
{
     if (m_waveForm)
     {
	  delete m_waveForm;
	  m_waveForm = (WaveForm *)0;
     }
}

// is laddr or lcntr
bool 
WaveFormControl::IsStatement(const char *s, const PatternHeader *)
{
     assert(s);

     return (_strnicmp(s, "laddr", 5) == 0 ||
	     _strnicmp(s, "lcntr", 5) == 0)
	  ? true : false;
}

#ifdef UNUSED_TEST_WaveFormControl_CODE
WaveFormOpcode   
WaveFormControl::GetWaveFormOpcode  (void) const
{
     return m_waveFormOpcode;
}

const WaveForm  *
WaveFormControl::GetWaveForm        (void) const
{
     return m_waveForm;
}
#endif // UNUSED_TEST_WaveFormControl_CODE

bool             
WaveFormControl::SameWaveFormControl(const WaveFormControl &wfc) const
{
     if (m_waveFormOpcode >= WFC_LADDR && m_waveFormOpcode <= WFC_LCNTR)
     {
	  return (m_waveFormOpcode == wfc.m_waveFormOpcode &&
		  m_waveForm       && wfc.m_waveForm       &&
		  m_waveForm->SameWaveForm(*wfc.m_waveForm))
	       ? true : false;
     }
     return (m_waveFormOpcode == wfc.m_waveFormOpcode)
	  ? true : false;
}

bool             
WaveFormControl::operator==         (const WaveFormControl &wfc) const
{
     return SameWaveFormControl(wfc);
}

bool             
WaveFormControl::operator!=         (const WaveFormControl &wfc) const
{
     return (SameWaveFormControl(wfc)) ? false : true;
}

WaveFormControl &
WaveFormControl::operator=          (const WaveFormControl &wfc)
{
	if (this==&wfc) return *this;
     assert(wfc.m_waveFormOpcode >= WFC_LADDR && wfc.m_waveFormOpcode < WFC_LAST);

     if (m_waveForm)
     {
	  delete m_waveForm;
	  m_waveForm = (WaveForm *)0;
     }

     m_waveFormOpcode = wfc.m_waveFormOpcode;

     if (m_waveFormOpcode >= WFC_LADDR && m_waveFormOpcode <= WFC_LCNTR)
     {
	  assert(wfc.m_waveForm);
	  m_waveForm       = new WaveForm(*wfc.m_waveForm);
     }
     return *this;
}

#ifdef TEST_WaveFormControl

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     char *line1 = ".wavetype W1 dspsend parallel 256 = { 1..16 }";
     char *line2 = ".waveform Send1 W1";
     char *line3 = "laddr=Send1";
     char *line4 = "lcntr indirect regsend";

     MsgList        ml;
     ChannelMapList cml;

     WaveType wt(&line1, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveTypeList    wtl;
     const WaveType *fwt = wtl.AddWaveType(wt);

     if (!fwt) return 1;
     if (*fwt != wt) return 1;

     WaveForm wf (&line2, &ml, &wtl);

     if (ml.NumMsgs() != 0) return 1;

     WaveFormList wfl;
     wfl.AddWaveForm(wf);

     PatternHeader ph;
     ph.SetWaveTypeList(&wtl);
     ph.SetWaveFormList(&wfl);

     WaveFormControl wfc1(&line3, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;

     if (wfc1.GetWaveFormOpcode() != WFC_LADDR) return 1;
     const WaveForm *fwf = wfc1.GetWaveForm();
     if (!fwf) return 1;
     if (*fwf != wf) return 1;
     
     WaveFormControl wfc2(&line4, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;

     if (wfc2.GetWaveFormOpcode() != WFC_LCNTR_INDIRECT_REGSEND) return 1;
     fwf = wfc2.GetWaveForm();
     if (fwf) return 1;

     char *fileName = "WaveFormControl.dat";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wfc1.WriteBinary(&bout);
     wfc2.WriteBinary(&bout);

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     WaveFormControl *nwfc1 = new WaveFormControl(&bin, &ml);
     if (ml.NumMsgs() != 0) return 1;

     if (*nwfc1 != wfc1) return 1;
     if (nwfc1->GetWaveFormOpcode() != WFC_LADDR) return 1;
     fwf = nwfc1->GetWaveForm();
     if (!fwf) return 1;
     if (*fwf != wf) return 1;

     WaveFormControl *nwfc2 = new WaveFormControl(&bin, &ml);
     if (ml.NumMsgs() != 0) return 1;
     if (*nwfc2 != wfc2) return 1;
     if (nwfc2->GetWaveFormOpcode() != WFC_LCNTR_INDIRECT_REGSEND) return 1;
     fwf = nwfc2->GetWaveForm();
     if (fwf) return 1;

     bin.close();

     fileName = "WaveFormControl.txt";

     ofstream aout(fileName, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wfc1.WriteASCII(&aout);
     wfc2.WriteASCII(&aout);
     nwfc1->WriteASCII(&aout);
     nwfc2->WriteASCII(&aout);

     aout.close();

     return 0;
}

#endif


/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
