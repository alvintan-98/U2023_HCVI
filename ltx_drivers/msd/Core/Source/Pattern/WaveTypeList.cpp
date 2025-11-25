#include "WaveTypeList.h"

#include <assert.h>

// create default
WaveTypeList::WaveTypeList()
{
     Init();
}

// copy
WaveTypeList::WaveTypeList(const WaveTypeList &wtl)
{
     Init();

     *this = wtl;
}

// load from binary
WaveTypeList::WaveTypeList(istream *in,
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
	       NewErrorMsg(msg, "wave type list: - unable to read number of wave types");
	       ml->AddMsg(msg);
	       return;
	  }

	  unsigned int n = ml->NumMsgs();

	  while(nw)
	  {
	       WaveType *wt = new WaveType(in, ml);
	       if (n != ml->NumMsgs())
	       {
		    // abort
		    delete wt;
		    return;
	       }

	       if (m_waveTypeList)
	       {
		    m_waveTypeList->Add((Dlink *)wt);
	       }
	       else
	       {
		    m_waveTypeList = wt;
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
WaveTypeList::~WaveTypeList()
{
     Blank();
}


const WaveType *
WaveTypeList::FindWaveType(const char *name) const
{
     assert(name && *name);

     WaveType *wt = m_waveTypeList;
     while(wt)
     {
	  if (wt->SameLabel(name))
	  {
	       return wt;
	  }
	  wt = (WaveType *)wt->Next();
     }
     return (const WaveType *)0;
}

const WaveType *
WaveTypeList::AddWaveType (const WaveType &wt)
{
     WaveType *nwt = new WaveType(wt);

     if (!m_waveTypeList)
     {
	  m_waveTypeList = nwt;
     }
     else
     {
	  m_waveTypeList->Add((Dlink *)nwt);
     }
     return nwt;
}
     

const WaveTypeList &
WaveTypeList::operator=(const WaveTypeList &wtl)
{
     Blank();

     WaveType *wt = wtl.m_waveTypeList;
     while(wt)
     {
	  AddWaveType(*wt);
	  wt = (WaveType *)wt->Next();
     }
     return *this;
}

void
WaveTypeList::Blank(void)
{
     WaveType *wt = m_waveTypeList;
     while(wt)
     {
	  WaveType *nwt = (WaveType *)wt->Next();
	  delete wt;
	  wt = nwt;
     }
     m_waveTypeList = (WaveType *)0;
}     

#ifdef TEST_WaveTypeList

int
main(int argc, char **argv)
{
     DDType::SetDDType(LTXFX_DD1);

     char *line1 = ".wavetype W1 dspsend serial msb 256 = { 1..16 }";
     char *line2 = ".wavetype A1 capture serial lsb 256 = { 1..16 }";

     MsgList        ml;
     ChannelMapList cml;

     WaveType w1(&line1, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveType a1(&line2, &ml, &cml);
     if (ml.NumMsgs() != 0) return 1;

     WaveTypeList wtl;
     wtl.AddWaveType(w1);
     wtl.AddWaveType(a1);

     if (wtl.NumWaveTypes() != 2) return 1;

     const WaveType *fwt;

     fwt = wtl.FindWaveType("W1");
     if (!fwt) return 1;
     if (*fwt != w1) return 1;

     fwt = wtl.FindWaveType("A1");
     if (!fwt) return 1;
     if (*fwt != a1) return 1;

     char *fileName = "WaveTypeList.dat";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     wtl.WriteBinary(&bout);
     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     WaveTypeList *nwtl = new WaveTypeList(&bin,
					   &ml);

     if (ml.NumMsgs() != 0) return 1;
     if (nwtl->NumWaveTypes() != 2) return 1;

     fwt = nwtl->FindWaveType("W1");
     if (!fwt) return 1;
     if (*fwt != w1) return 1;

     fwt = nwtl->FindWaveType("A1");
     if (!fwt) return 1;
     if (*fwt != a1) return 1;

     fileName = "WaveTypeList.txt";

     ofstream aout(fileName, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     nwtl->WriteASCII(&aout);
     wtl.WriteASCII(&aout);

     aout.close();
     delete nwtl;

     return 0;
}

#endif
