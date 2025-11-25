#include "WaveForm.h"

#include <assert.h>

#define STATEMENT ".waveform"

// create default
WaveForm::WaveForm()
{
     Init();

     m_vectorReferenceList = new VectorReferenceList;
}

// create specific
WaveForm::WaveForm(const char            *name,
		   const WaveType        &wt)
     : Label(name)
{
     assert(name && *name);

     Init();

     m_waveType       = new WaveType(wt);

     m_vectorReferenceList = new VectorReferenceList;
}

// copy;
WaveForm::WaveForm(const WaveForm &wf)
     : Label(wf)
{
     Init();

     *this = wf;
}

// load from Binary
WaveForm::WaveForm(istream    *in,
		   MsgList    *ml)
     : Label(in, ml)
{
     assert(in);
     assert(ml);

     Init();

     try
     {
	  m_waveType            = new WaveType(in, ml);
	  m_vectorReferenceList = new VectorReferenceList(in, ml);
     }
     catch(...)
     {
	  throw;
     }
}

#define Abort ml->AddMsg(msg); *line = s; return;

// parse - used for .waveform <name> <wavetype name>
WaveForm::WaveForm(char                 **line, 
		   MsgList               *ml, 
		   const WaveTypeList    *wtl,
		   const SourceFile      *sf,
		   const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(wtl);

     char *s = *line;

     while(*s && isspace(*s)) s++;
     
     if (_strnicmp(s, STATEMENT, strlen(STATEMENT)) == 0)
     {
	  s += strlen(STATEMENT);
	  while(*s && isspace(*s)) s++;

	  unsigned int n = ml->NumMsgs();

	  Label l(&s, ml, sf, sl);

	  if (ml->NumMsgs() != n)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " directive - ";
	       AddFileInfo(msg, sf, sl);
	       msg += "invalid label name";
	       Abort;
	  }

	  // assign name
	  Label::Name(l);

	  // Wave Source
	  while(*s && isspace(*s)) s++;

	  if (!*s)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " directive - missing wave type name";
	       ml->AddMsg(msg);
	       Abort;
	  }
	  
	  Label w(&s, ml, sf, sl);
	  if (ml->NumMsgs() != n)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " directive - ";
	       AddFileInfo(msg, sf, sl);
	       msg += "invalid label name";
	       Abort;
	  }

	  const WaveType *wt = wtl->FindWaveType(w.Name());
	  if (!wt)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " directive - wave type '";
	       msg += w.Name();
	       msg += "' is not defined";
	       ml->AddMsg(msg);
	       Abort;
	  }
	  
	  m_waveType            = new WaveType(*wt);
	  m_vectorReferenceList = new VectorReferenceList;
     }
     *line = s;
}

WaveForm::~WaveForm()
{
     if (m_waveType)
     {
	  delete m_waveType;
	  m_waveType = (WaveType *)0;
     }

     if (m_vectorReferenceList)
     {
	  delete m_vectorReferenceList;
	  m_vectorReferenceList = (VectorReferenceList *)0;
     }
}

// returns true if .waveform statement
bool 
WaveForm::IsDirective(const char *s)
{
     assert(s);

     while(*s && isspace(*s)) s++;
     return (_strnicmp(s, STATEMENT, strlen(STATEMENT)) == 0) ? true : false;
}

bool          
WaveForm::SameWaveForm   (const WaveForm &wt)  const
{
     return (SameLabel(wt) &&
	     m_waveType && wt.m_waveType     &&
	     m_waveType->SameWaveType(*wt.m_waveType))
	  ? true : false;
}

bool          
WaveForm::operator==     (const WaveForm &wt)  const
{
     return SameWaveForm(wt) ? true : false;
}

bool          
WaveForm::operator!=     (const WaveForm &wt)  const
{
     return SameWaveForm(wt) ? false : true;
}

bool 
WaveForm::operator==(const Label &l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
WaveForm::operator==(const char  *l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
WaveForm::operator!=(const Label &l2) const
{
     return (*this == l2) ? 0 : 1;
}

bool 
WaveForm::operator!=(const char  *l2) const
{
     return (*this == l2) ? 0 : 1;
}

const WaveForm &
WaveForm::operator=     (const WaveForm &wt)
{
	if (this==&wt) return *this;
     assert(wt.m_waveType);

     if (m_waveType)
     {
	  delete m_waveType;
	  m_waveType = (WaveType *)0;
     }
     if (m_vectorReferenceList)
     {
	  delete m_vectorReferenceList;
	  m_vectorReferenceList = (VectorReferenceList *)0;
     }

     m_waveType            = new WaveType(*wt.m_waveType);
     m_vectorReferenceList = new VectorReferenceList(*wt.m_vectorReferenceList);

     return *this;
}

#ifdef TEST_WaveForm

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     char *line1 = ".wavetype W1 dspsend parallel 256 = { 1..16 }";
     char *line2 = ".waveform Send1 W1";

     MsgList        ml;
     ChannelMapList cml;

     WaveType wt1(&line1, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveTypeList    wtl;
     const WaveType *fwt = wtl.AddWaveType(wt1);

     if (!fwt) return 1;
     if (*fwt != wt1) return 1;

     WaveForm wf1 (&line2, &ml, &wtl);

     if (ml.NumMsgs() != 0) return 1;
     if (!wf1.SameLabel("Send1")) return 1;

     fwt = wf1.GetWaveType();

     if (!fwt) return 1;
     if (*fwt != wt1) return 1;

     char *fileName = "WaveForm.dat";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wf1.WriteBinary(&bout);

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     WaveForm *nwf = new WaveForm(&bin, &ml);
     bin.close();

     if (ml.NumMsgs() != 0) return 1;
     if (!nwf->SameLabel("Send1")) return 1;

     fwt = nwf->GetWaveType();

     if (!fwt) return 1;
     if (*fwt != wt1) return 1;

     fileName = "WaveForm.txt";

     ofstream aout(fileName, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wf1.WriteASCII(&aout);
     nwf->WriteASCII(&aout);

     delete nwf;

     return 0;
}

#endif
