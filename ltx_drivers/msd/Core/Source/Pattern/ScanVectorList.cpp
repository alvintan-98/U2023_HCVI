#include "ScanVectorList.h"
#include "PatternLabel.h"
#include <assert.h>

// copy;
ScanVectorList::ScanVectorList(const ScanVectorList    &svl)
{
     Init();

     *this = svl;
}

// create;
ScanVectorList::ScanVectorList()
{
     Init();
}

// load from binary file;
ScanVectorList::ScanVectorList(istream           *in,
			       MsgList           *ml,
			       bool               compact)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t n = 0;
	
	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       NewErrorMsg(msg, "scan vector list - ");
	       AddMsgType(msg);

	       msg += "unable to read number of scan vectors - aborting";
	       ml->AddMsg(msg);

	       return;
	  }

	  uint32_t numPins = 0;
	  if (compact)
	  {
	       if (!BinaryFile::Read32BitLong(in, &numPins))
	       {
		    NewErrorMsg(msg, "scan vector list - ");
		    AddMsgType(msg);

		    msg += "unable to read number of scan channels - aborting";
		    ml->AddMsg(msg);

		    return;
	       }
	  }	    

	  while(n)
	  {
	       ScanVector sv(in, ml, numPins);
	       if (ml->AddedMsgs())
	       {
		    return;
	       }
	       AddScanVector(sv);
	       n--;
	  }
     }
     catch (...)
     {
	  ScanVector *sv = m_scanVectorList;
	  while(sv)
	  {
	       ScanVector *n = (ScanVector *)sv->Next();
	       delete sv;
	       sv = n;
	  }
	  m_scanVectorList = (ScanVector *)0;

	  throw;
     }
}

// Parse;
ScanVectorList::ScanVectorList(SourceFile        *sf,
			       MsgList           *ml,
			       const ScanLabel   *scl)
{
     Init();

     assert(sf);
     assert(ml);
     assert(scl);

     const SourceLine *sl;

     sl = sf->CurSourceLine();

     unsigned int numPins = scl->NumPins();

     while(sl && !ScanLabel::IsDirective(sl->Line()) && !PatternLabel::IsDirective(sl->Line()))
     {
	  string             line = sl->Line();
	  unsigned int       x    = line.size();
	  char               *s    = new char[x+1];
	  char               *h    = s;

	  strncpy(s, line.c_str(), x);
	  s[x] = '\0';

	  ScanVector          sv(&s, ml, numPins, sf, sl);

	  AddScanVector(sv);
	  sl = sf->NextSourceLine();
	  delete h;
     }
}

ScanVectorList::~ScanVectorList()
{
     ScanVector *sv = m_scanVectorList;
     while(sv)
     {
	  ScanVector *n = (ScanVector *)sv->Next();
	  delete sv;
	  sv = n;
     }
     m_scanVectorList = (ScanVector *)0;
}

// save to file;

// members;

#ifdef UNUSED_TEST_ScanVectorList_CODE
unsigned int      
ScanVectorList::NumChannels        (void)                      const
{
     return (m_scanVectorList) 
	  ? m_scanVectorList->NumPins()
	  : 0;
}
#endif // UNUSED_TEST_ScanVectorList_CODE
unsigned int      
ScanVectorList::NumScanVectors     (void)                      const
{
     return (m_scanVectorList) 
	  ? m_scanVectorList->Num()
	  : 0;
}
#ifdef UNUSED_TEST_ScanVectorList_CODE
const ScanVector  *
ScanVectorList::GetAtScanVector    (unsigned int index)       const
{
     return (m_scanVectorList) 
	  ? (const ScanVector *)m_scanVectorList->GetAt(index) 
	  : (const ScanVector *)0;
}
#endif // UNUSED_TEST_ScanVectorList_CODE

const ScanVector  *
ScanVectorList::AddScanVector      (const ScanVector &sv)
{
     ScanVector *nsv = new ScanVector(sv);

     if (m_scanVectorList)
     {
	  m_scanVectorList->Add((Dlink *)nsv);
     }
     else
     {
	  m_scanVectorList = nsv;
     }
     return nsv;
}

// comparision;

bool               
ScanVectorList::SameScanVectorList (const ScanVectorList &svl) const
{
     const ScanVector *sv1;
     const ScanVector *sv2;

     sv1 = m_scanVectorList;
     sv2 = svl.m_scanVectorList;

     while(sv1 && sv2 && *sv1 == *sv2)
     {
	  sv1 = (const ScanVector *)sv1->Next();
	  sv2 = (const ScanVector *)sv2->Next();
     }
     return (!sv1 && !sv2) ? 1 : 0;
}

bool               
ScanVectorList::operator==         (const ScanVectorList &svl) const
{
     return SameScanVectorList(svl);
}

bool               
ScanVectorList::operator!=         (const ScanVectorList &svl) const
{
     return (*this == svl) ? 0 : 1;
}

const ScanVectorList    &
ScanVectorList::operator=    (const ScanVectorList &svl)
{
     ScanVector *sv = m_scanVectorList;
     while(sv)
     {
	  ScanVector *n = (ScanVector *)sv->Next();
	  delete sv;
	  sv = n;
     }
     m_scanVectorList = (ScanVector *)0;

     const ScanVector *nsv = svl.m_scanVectorList;
     while(nsv)
     {
	  AddScanVector(*nsv);
	  nsv = (const ScanVector *)nsv->Next();
     }
     return *this;
}

#ifdef TEST_ScanVectorList

int
main(int argc, char **argv)
{
     PinList pl;
     pl.AddPin(1);
     pl.AddPin(2);
     pl.AddPin(3);
     pl.AddPin(4);

     ScanLabel sl("scan1", pl);

     char *line1 = "10HL";
     char *line2 = " - - - -";
     char *line3 = "MVT0";

     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 2);
     sf.AddSourceLine(line3, 3);

     MsgList ml;

     ScanVectorList svl1(&sf, &ml, &sl);

     if (ml.NumMsgs()         != 0) return 1;
     if (svl1.NumScanVectors() != 3) return 1;
     if (svl1.NumChannels()    != 4) return 1;

     const ScanVector *sv;

     sv = svl1.GetAtScanVector(0);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_1) return 1;
     if (sv->GetAtChannelValue(1) != CV_0) return 1;
     if (sv->GetAtChannelValue(2) != CV_H) return 1;
     if (sv->GetAtChannelValue(3) != CV_L) return 1;

     sv = svl1.GetAtScanVector(1);
     if (!sv)                              return 1;
     if (sv->GetAtChannelValue(0) != CV_REP) return 1;
     if (sv->GetAtChannelValue(1) != CV_REP) return 1;
     if (sv->GetAtChannelValue(2) != CV_REP) return 1;
     if (sv->GetAtChannelValue(3) != CV_REP) return 1;

     sv = svl1.GetAtScanVector(2);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_M) return 1;
     if (sv->GetAtChannelValue(1) != CV_V) return 1;
     if (sv->GetAtChannelValue(2) != CV_T) return 1;
     if (sv->GetAtChannelValue(3) != CV_0) return 1;

     ScanVectorList *svl2;

     svl2 = new ScanVectorList(svl1);

     if (svl1 != *svl2) return 1;

     sv = svl2->GetAtScanVector(0);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_1) return 1;
     if (sv->GetAtChannelValue(1) != CV_0) return 1;
     if (sv->GetAtChannelValue(2) != CV_H) return 1;
     if (sv->GetAtChannelValue(3) != CV_L) return 1;

     sv = svl2->GetAtScanVector(1);
     if (!sv)                              return 1;
     if (sv->GetAtChannelValue(0) != CV_REP) return 1;
     if (sv->GetAtChannelValue(1) != CV_REP) return 1;
     if (sv->GetAtChannelValue(2) != CV_REP) return 1;
     if (sv->GetAtChannelValue(3) != CV_REP) return 1;

     sv = svl2->GetAtScanVector(2);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_M) return 1;
     if (sv->GetAtChannelValue(1) != CV_V) return 1;
     if (sv->GetAtChannelValue(2) != CV_T) return 1;
     if (sv->GetAtChannelValue(3) != CV_0) return 1;

     char *fileName  = "ScanVectorList.dat";
     char *asciiFile = "ScanVectorList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     svl2->WriteBinary(&bout);
     bout.close();

     delete svl2;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     svl2 = new ScanVectorList(&bin, &ml);

     bin.close();

     if (ml.NumMsgs() != 0) return 1;
     if (svl1 != *svl2)     return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     svl2->WriteASCII(&aout);
     svl1.WriteASCII (&aout);

     aout.close();

     delete svl2;

     return 0;
}

#endif
