#include "WaveFormList.h"

#include <assert.h>

// create default
WaveFormList::WaveFormList()
{
     Init();
}

// copy
WaveFormList::WaveFormList(const WaveFormList &wfl)
{
     Init();

     *this = wfl;
}

// load from binary
WaveFormList::WaveFormList(istream *in,
			   MsgList *ml)
{
     assert(in);
     assert(ml);

     Init();

     try
     {
	  uint32_t nw;
	  if (!BinaryFile::Read32BitLong(in, &nw))
	  {
	       NewErrorMsg(msg, "wave form list: - unable to read number of wave forms");
	       ml->AddMsg(msg);
	       return;
	  }

	  unsigned int n = ml->NumMsgs();

	  while(nw)
	  {
	       WaveForm *wf = new WaveForm(in, ml);
	       if (n != ml->NumMsgs())
	       {
		    // abort
		    delete wf;
		    return;
	       }

	       if (m_waveFormList)
	       {
		    m_waveFormList->Add((Dlink *)wf);
	       }
	       else
	       {
		    m_waveFormList = wf;
	       }
	       nw--;
	  }
     }
     catch (...)
     {
	  throw;
     }
}

// delete
WaveFormList::~WaveFormList()
{
     Blank();
}


const WaveForm *
WaveFormList::FindWaveForm(const char *name) const
{
     assert(name && *name);

     WaveForm *wf = m_waveFormList;
     while(wf)
     {
	  if (wf->SameLabel(name))
	  {
	       return wf;
	  }
	  wf = (WaveForm *)wf->Next();
     }
     return (const WaveForm *)0;
}

const WaveForm *
WaveFormList::AddWaveForm (const WaveForm &wf)
{
     WaveForm *nwf = new WaveForm(wf);

     if (!m_waveFormList)
     {
	  m_waveFormList = nwf;
     }
     else
     {
	  m_waveFormList->Add((Dlink *)nwf);
     }
     return nwf;
}
     

const WaveFormList &
WaveFormList::operator=(const WaveFormList &wfl)
{
     Blank();

     WaveForm *wf = wfl.m_waveFormList;
     while(wf)
     {
	  AddWaveForm(*wf);
	  wf = (WaveForm *)wf->Next();
     }
     return *this;
}

void
WaveFormList::Blank(void)
{
     WaveForm *wf = m_waveFormList;
     while(wf)
     {
	  WaveForm *nwf = (WaveForm *)wf->Next();
	  delete wf;
	  wf = nwf;
     }
     m_waveFormList = (WaveForm *)0;
}     

#ifdef TEST_WaveFormList

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     char *line1 = ".wavetype W1 dspsend serial msb 256 = { 1..16 }";
     char *line2 = ".waveform Send1 W1";

     MsgList        ml;
     ChannelMapList cml;

     WaveType w1(&line1, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveTypeList wtl;
     wtl.AddWaveType(w1);

     WaveForm wf(&line2, &ml, &wtl);
     if (ml.NumMsgs() != 0) return 1;

     WaveFormList wfl;
     wfl.AddWaveForm(wf);

     char *fileName = "WaveFormList.dat";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wfl.WriteBinary(&bout);
     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     WaveFormList *nwfl = new WaveFormList(&bin,
					   &ml);

     if (ml.NumMsgs() != 0) return 1;
     if (nwfl->NumWaveForms() != 1) return 1;

     const WaveForm *fwf = nwfl->FindWaveForm("Send1");
     if (!fwf) return 1;
     if (*fwf != wf) return 1;

     fileName = "WaveFormList.txt";

     ofstream aout(fileName, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     nwfl->WriteASCII(&aout);
     wfl.WriteASCII(&aout);

     aout.close();
     delete nwfl;

     return 0;
}

#endif
