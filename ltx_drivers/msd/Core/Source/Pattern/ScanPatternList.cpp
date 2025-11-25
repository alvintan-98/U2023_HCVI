#include "ScanPatternList.h"
#include <assert.h>

// copy;
ScanPatternList::ScanPatternList(const ScanPatternList &spl)
{
     Init();

     *this = spl;
}

//create;
ScanPatternList::ScanPatternList()
{
     Init();
}

// Load from binary file;
ScanPatternList::ScanPatternList(istream         *in,
				 MsgList         *ml,
				 bool             compact)
{
     Init();

     assert(in);
     assert(ml);

     try
     {
	  uint32_t n = 0;

	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       NewErrorMsg(msg, "scan pattern list - ");
	       AddMsgType(msg);

	       msg += "unable to read the number of scan patterns - aborting";

	       ml->AddMsg(msg);
	       n = 0;
	  }

	  while(n)
	  {
	       ScanPattern sp(in, ml, compact);
	       if (!ml->AddedMsgs())
	       {
		    AddScanPattern(sp, ml);
		    n--;
	       }
	       else
	       {
		    return;
	       }
	  }
     }
     catch (...)
     {
	  ScanPattern *sp = m_scanPatternList;
	  while(sp)
	  {
	       ScanPattern *n = (ScanPattern *)sp->Next();
	       delete sp;
	       sp = n;
	  }
	  m_scanPatternList = (ScanPattern *)0;

	  throw;
     }
}

//Parse;
ScanPatternList::ScanPatternList(SourceFile      *sf,
				 MsgList         *ml,
				 VectorLabelList *vll,
				 unsigned int    offset)
{
     Init();

     assert(sf);
     assert(ml);
     assert(vll);

     const SourceLine *sl = sf->CurSourceLine();

     while(sl && ScanLabel::IsDirective(sl->Line()))
     {
	  ml->ClearAddedCounters();
	  ScanPattern sp(sf, ml, vll, offset);
	  if (!ml->AddedMsgs())
	  {
	       AddScanPattern(sp, ml);
	  }
	  sl = sf->CurSourceLine();
     }
}

ScanPatternList::~ScanPatternList()
{
     ScanPattern *sp = m_scanPatternList;
     while(sp)
     {
	  ScanPattern *n = (ScanPattern *)sp->Next();
	  delete sp;
	  sp = n;
     }
     m_scanPatternList = (ScanPattern *)0;
}


#ifdef UNUSED_TEST_ScanPatternList_CODE
void               
ScanPatternList::WriteASCII          (ostream *out)        const
{
     assert(out);

	  const ScanPattern *sp = m_scanPatternList;
	  while(sp)
	  {
	       sp->WriteASCII(out);
	       sp = (const ScanPattern *)sp->Next();
	  }
}
#endif // UNUSED_TEST_ScanPatternList_CODE

// members;
unsigned int      
ScanPatternList::NumScanPatterns     (void)                const
{
     return (m_scanPatternList)
	  ? m_scanPatternList->Num()
	  : 0;
}

unsigned int      
ScanPatternList::NumTotalScanVectors (void)                const
{
     unsigned int total = 0;
     const ScanPattern *sp = m_scanPatternList;
     while(sp)
     {
	  total += sp->NumScanVectors();
	  sp = (const ScanPattern *)sp->Next();
     }
     return total;
}
#ifdef UNUSED_TEST_ScanPatternList_CODE
const ScanPattern *
ScanPatternList::GetAtScanPattern    (unsigned int index) const
{
     return (m_scanPatternList) 
	  ? (const ScanPattern *)m_scanPatternList->GetAt(index)
	  : (const ScanPattern *)0;
}
#endif // UNUSED_TEST_ScanPatternList_CODE
const ScanPattern *
ScanPatternList::FindScanPattern     (const char *name)    const
{
     if (name && *name)
     {
	  const ScanPattern *sp = m_scanPatternList;
	  while(sp)
	  {
	       if (*sp == name)
	       {
		    break;
	       }
	       sp = (const ScanPattern *)sp->Next();
	  }
	  return sp;
     }
     return (ScanPattern *)0;
}

const ScanPattern *
ScanPatternList::AddScanPattern      (const ScanPattern &sp,
				      MsgList           *ml)
{
     if (FindScanPattern(sp.Name()))
     {
	  if (ml)
	  {
	       NewErrorMsg(msg, "scan pattern list - ");
	       AddMsgType(msg);

	       msg += "duplicate scan pattern name '";
	       msg += sp.Name();
	       msg += "'";

	       ml->AddMsg(msg);
	  }
	  return (const ScanPattern *)0;
     }
		    
     ScanPattern *nsp = new ScanPattern(sp);
     if (m_scanPatternList)
     {
	  m_scanPatternList->Add((Dlink *)nsp);
     }
     else 
     {
	  m_scanPatternList = nsp;
     }
     return nsp;
}

const ScanPattern *
ScanPatternList::AddScanPattern      (SourceFile      *sf,
				      MsgList         *ml,
				      VectorLabelList *vll,
				      unsigned int    offset)

{
     assert(sf);
     assert(ml);
     assert(vll);

     const SourceLine *sl = sf->CurSourceLine();

     if (sl && ScanLabel::IsDirective(sl->Line()))
     {
	  ml->ClearAddedCounters();
	  ScanPattern sp(sf, ml, vll, offset);
	  if (!ml->AddedMsgs())
	  {
	       return AddScanPattern(sp, ml);
	  }
     }
     return (const ScanPattern *)0;
}

// comparision;

bool  
ScanPatternList::SameScanPatternList   (const ScanPatternList &spl) const
{
     const ScanPattern *sp1 = m_scanPatternList;
     const ScanPattern *sp2 = spl.m_scanPatternList;

     while(sp1 && sp2 && *sp1 == *sp2) 
     {
	  sp1 = (const ScanPattern *)sp1->Next();
	  sp2 = (const ScanPattern *)sp2->Next();
     }
     return (!sp1 && !sp2) ? 1 : 0;
}

bool  
ScanPatternList::operator==            (const ScanPatternList &spl) const
{
     return SameScanPatternList(spl);
}

bool  
ScanPatternList::operator!=            (const ScanPatternList &spl) const
{
     return (*this == spl) ? 0 : 1;
}

ScanPatternList &
ScanPatternList::operator=  (const ScanPatternList &spl)
{
     ScanPattern *sp = m_scanPatternList;
     while(sp)
     {
	  ScanPattern *n = (ScanPattern *)sp->Next();
	  delete sp;
	  sp = n;
     }
     m_scanPatternList = (ScanPattern *)0;

     const ScanPattern *nsp = spl.m_scanPatternList;
     while(nsp)
     {
	  AddScanPattern(*nsp);
	  nsp = (const ScanPattern *)nsp->Next();
     }
     return *this;
}

#ifdef TEST_ScanPatternList

int
main(int argc, char **argv)
{
     char *line1 = ".scan scan1";
     char *line2 = " 1 2 3 4";
     char *line3 = "10HL";
     char *line4 = " - - - -";
     char *line5 = "MVT0";
     char *line6 = ".scan scan2";
     char *line7 = " 1 2 3 4";
     char *line8 = "10HL";
     char *line9 = " - - - -";
     char *line10 = "MVT0";

     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 2);
     sf.AddSourceLine(line3, 3);
     sf.AddSourceLine(line4, 4);
     sf.AddSourceLine(line5, 5);
     sf.AddSourceLine(line6, 6);
     sf.AddSourceLine(line7, 7);
     sf.AddSourceLine(line8, 8);
     sf.AddSourceLine(line9, 9);
     sf.AddSourceLine(line10, 10);

     MsgList ml;

     VectorLabelList vll;

     ScanPatternList spl1(&sf, &ml, &vll);

     if (ml.NumMsgs()         != 0) assert(0);
     if (spl1.NumTotalScanVectors() != 6) assert(0);

     const ScanPattern *sp;
     const ScanVector *sv;

     sp = spl1.GetAtScanPattern(0);
     if (!sp) assert(0);

     sv = sp->GetAtScanVector(0);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_1) assert(0);
     if (sv->GetAtChannelValue(1) != CV_0) assert(0);
     if (sv->GetAtChannelValue(2) != CV_H) assert(0);
     if (sv->GetAtChannelValue(3) != CV_L) assert(0);

     sv = sp->GetAtScanVector(1);
     if (!sv)                              assert(0);
     if (sv->GetAtChannelValue(0) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(1) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(2) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(3) != CV_REP) assert(0);

     sv = sp->GetAtScanVector(2);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_M) assert(0);
     if (sv->GetAtChannelValue(1) != CV_V) assert(0);
     if (sv->GetAtChannelValue(2) != CV_T) assert(0);
     if (sv->GetAtChannelValue(3) != CV_0) assert(0);

     sp = spl1.GetAtScanPattern(1);
     if (!sp) assert(0);

     sv = sp->GetAtScanVector(0);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_1) assert(0);
     if (sv->GetAtChannelValue(1) != CV_0) assert(0);
     if (sv->GetAtChannelValue(2) != CV_H) assert(0);
     if (sv->GetAtChannelValue(3) != CV_L) assert(0);

     sv = sp->GetAtScanVector(1);
     if (!sv)                              assert(0);
     if (sv->GetAtChannelValue(0) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(1) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(2) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(3) != CV_REP) assert(0);

     sv = sp->GetAtScanVector(2);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_M) assert(0);
     if (sv->GetAtChannelValue(1) != CV_V) assert(0);
     if (sv->GetAtChannelValue(2) != CV_T) assert(0);
     if (sv->GetAtChannelValue(3) != CV_0) assert(0);

     char *fileName  = "ScanPatternList.dat";
     char *asciiFile = "ScanPatternList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     spl1.WriteBinary(&bout);
     bout.close();

     ScanPatternList *spl2;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     spl2 = new ScanPatternList(&bin, &ml);
     bin.close();

     if (ml.NumMsgs()         != 0) assert(0);
     if (spl1 != *spl2)             assert(0);
     if (spl2->NumTotalScanVectors() != 6) assert(0);

     sp = spl2->GetAtScanPattern(0);
     if (!sp) assert(0);

     sv = sp->GetAtScanVector(0);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_1) assert(0);
     if (sv->GetAtChannelValue(1) != CV_0) assert(0);
     if (sv->GetAtChannelValue(2) != CV_H) assert(0);
     if (sv->GetAtChannelValue(3) != CV_L) assert(0);

     sv = sp->GetAtScanVector(1);
     if (!sv)                              assert(0);
     if (sv->GetAtChannelValue(0) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(1) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(2) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(3) != CV_REP) assert(0);

     sv = sp->GetAtScanVector(2);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_M) assert(0);
     if (sv->GetAtChannelValue(1) != CV_V) assert(0);
     if (sv->GetAtChannelValue(2) != CV_T) assert(0);
     if (sv->GetAtChannelValue(3) != CV_0) assert(0);

     sp = spl2->GetAtScanPattern(1);
     if (!sp) assert(0);

     sv = sp->GetAtScanVector(0);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_1) assert(0);
     if (sv->GetAtChannelValue(1) != CV_0) assert(0);
     if (sv->GetAtChannelValue(2) != CV_H) assert(0);
     if (sv->GetAtChannelValue(3) != CV_L) assert(0);

     sv = sp->GetAtScanVector(1);
     if (!sv)                              assert(0);
     if (sv->GetAtChannelValue(0) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(1) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(2) != CV_REP) assert(0);
     if (sv->GetAtChannelValue(3) != CV_REP) assert(0);

     sv = sp->GetAtScanVector(2);
     if (!sv)                            assert(0);
     if (sv->GetAtChannelValue(0) != CV_M) assert(0);
     if (sv->GetAtChannelValue(1) != CV_V) assert(0);
     if (sv->GetAtChannelValue(2) != CV_T) assert(0);
     if (sv->GetAtChannelValue(3) != CV_0) assert(0);
	
     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  assert(0);
     }

     spl1.WriteASCII(&aout);
     spl2->WriteASCII(&aout);

     aout.close();

     delete spl2;

     return 0;
}

#endif
