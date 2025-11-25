#include "ScanPattern.h"
#include <assert.h>

// copy;
ScanPattern::ScanPattern(const ScanPattern &sp) : Dlink()
{
     Init();

     *this = sp;
}

// Load from binary file;
ScanPattern::ScanPattern(istream              *in,
			 MsgList              *ml,
			 bool                  compact)
{
     Init();

     assert(in);
     assert(ml);

	  m_scanLabel = new ScanLabel(in, ml);
	  if (!ml->AddedMsgs())
	  {
	       m_scanVectorList = new ScanVectorList(in, ml, compact);
	       if (ml->AddedMsgs())
	       {
		    delete m_scanVectorList;
		    m_scanVectorList = new ScanVectorList;
	       }
	  }
	  else
	  {
	       delete m_scanLabel;
	       PinList cl;
	       m_scanLabel      = new ScanLabel("UNKNOWN", cl);
	       m_scanVectorList = new ScanVectorList;
	  }
}

// Parse;
ScanPattern::ScanPattern(SourceFile           *sf,
			 MsgList              *ml,
			 VectorLabelList      *vll,
			 unsigned int         offset)
{
     Init();

     assert(sf);
     assert(ml);
     assert(vll);

     m_scanLabel      = new ScanLabel(sf, ml, vll, offset);
     if (sf->NextSourceLine())
     {
	  m_scanVectorList = new ScanVectorList(sf, ml, m_scanLabel);
     }
     else
     {
	  m_scanVectorList = new ScanVectorList;
     }
}

ScanPattern::~ScanPattern()
{
     if (m_scanLabel)
     {
	  delete m_scanLabel;
	  m_scanLabel = (ScanLabel *)0;
     }
     if (m_scanVectorList)
     {
	  delete m_scanVectorList;
	  m_scanVectorList = (ScanVectorList *)0;
     }
}


#ifdef UNUSED_TEST_ScanPattern_CODE
void                  
ScanPattern::WriteASCII        (ostream *out)              const
{
     assert(out);

	  if (m_scanLabel)
	  {
	       m_scanLabel->WriteASCII(out);
	       if (m_scanVectorList)
	       {
		    m_scanVectorList->WriteASCII(out);
	       }
	  }
}
#endif // UNUSED_TEST_ScanPattern_CODE
const char           *
ScanPattern::Name              (void)                      const
{
     return (m_scanLabel)
	  ? m_scanLabel->Name()
	  : (const char *)0;
}

#ifdef UNUSED_TEST_ScanPattern_CODE
unsigned int         
ScanPattern::NumPins           (void)                      const
{
     return (m_scanLabel) ?
	  m_scanLabel->NumPins()
	  : 0;
}
#endif // UNUSED_TEST_ScanPattern_CODE

#ifdef UNUSED_TEST_ScanPattern_CODE
unsigned int         
ScanPattern::NumChannels       (void)                      const
{
     return (m_scanVectorList) 
	  ? m_scanVectorList->NumChannels() 
	  : 0;
}
#endif // UNUSED_TEST_ScanPattern_CODE

unsigned int         
ScanPattern::NumScanVectors    (void)                      const
{
     return (m_scanVectorList) 
	  ? m_scanVectorList->NumScanVectors() 
	  : 0;
}
#ifdef UNUSED_TEST_ScanPattern_CODE
const ScanVector     *
ScanPattern::GetAtScanVector   (unsigned int index)       const
{
     return (m_scanVectorList) 
	  ? m_scanVectorList->GetAtScanVector(index) 
	  : (ScanVector *)0;
}
#endif // UNUSED_TEST_ScanPattern_CODE

// comparison;

bool                  
ScanPattern::SameScanLabel     (const char *n)             const
{
     return (m_scanLabel && m_scanLabel->SameLabel(n)) ? 1 : 0;
}

bool                  
ScanPattern::SameScanLabel     (const Label &l)            const
{
     return (m_scanLabel && m_scanLabel->SameLabel(l)) ? 1 : 0;
}

bool                  
ScanPattern::SameScanLabel     (const ScanLabel &sl)       const
{
     return (m_scanLabel && m_scanLabel->SameScanLabel(sl)) ? 1 : 0;
}

bool                  
ScanPattern::SameScanLabel     (const ScanPattern &sp)       const
{
     return ((!m_scanLabel && !sp.m_scanLabel) ||
	     ( m_scanLabel &&  sp.m_scanLabel &&
	       m_scanLabel->SameScanLabel(*(sp.m_scanLabel)))) ? 1 : 0;
}

bool                         
ScanPattern::SamePinList       (const PinList   &pl)       const
{
     return (m_scanLabel && m_scanLabel->SamePinList(pl))
	  ? 1 : 0;
}

bool                                
ScanPattern::operator==        (const PinList    &pl)      const
{
     return SamePinList(pl);
}

bool                                 
ScanPattern::operator!=        (const PinList    &pl)      const
{
     return (*this == pl) ? 0 : 1;
}

bool                  
ScanPattern::operator==        (const char *n)             const
{
     return SameScanLabel(n);
}

bool                  
ScanPattern::operator==        (const Label &l)            const
{
     return SameScanLabel(l);
}

bool                  
ScanPattern::operator==        (const ScanLabel &sl)       const
{
     return SameScanLabel(sl);
}

bool                  
ScanPattern::operator!=        (const char *n)             const
{
     return (*this == n) ? 0 : 1;
}

bool                  
ScanPattern::operator!=        (const Label &l)            const
{
     return (*this == l) ? 0 : 1;
}

bool                  
ScanPattern::operator!=        (const ScanLabel &sl)       const
{
     return (*this == sl) ? 0 : 1;
}

bool                  
ScanPattern::SameScanVectorList(const ScanVectorList &svl) const
{
     return (m_scanVectorList && m_scanVectorList->SameScanVectorList(svl))
	  ? 1 : 0;
}

bool                  
ScanPattern::SameScanVectorList(const ScanPattern &sp) const
{
     return ((!m_scanVectorList && !sp.m_scanVectorList) ||
	     ( m_scanVectorList &&  sp.m_scanVectorList &&
	       m_scanVectorList->SameScanVectorList(*(sp.m_scanVectorList))))
	  ? 1 : 0;
}

bool                  
ScanPattern::operator==        (const ScanVectorList &svl) const
{
     return SameScanVectorList(svl) ? 1 : 0;
}

bool                  
ScanPattern::operator!=        (const ScanVectorList &svl) const
{
     return (*this == svl) ? 0 : 1;
}

bool                  
ScanPattern::SameScanPattern   (const ScanPattern &sp)     const
{
     return (SameScanLabel     (sp)  &&
	     SameScanVectorList(sp))
	  ? 1 : 0;
}

bool                  
ScanPattern::operator==        (const ScanPattern &sp)     const
{
     return SameScanPattern(sp);
}

bool                  
ScanPattern::operator!=        (const ScanPattern &sp)     const
{
     return (*this == sp) ? 0 : 1;
}

const ScanPattern &   
ScanPattern::operator=(const ScanPattern &sp)
{
	if (this==&sp) return *this;
     if (m_scanLabel)
     {
	  delete m_scanLabel;
	  m_scanLabel = (ScanLabel *)0;
     }
     if (m_scanVectorList)
     {
	  delete m_scanVectorList;
	  m_scanVectorList = (ScanVectorList *)0;
     }

     if (sp.m_scanLabel)
     {
	  m_scanLabel = new ScanLabel(*sp.m_scanLabel);
     }
     if (sp.m_scanVectorList)
     {
	  m_scanVectorList = new ScanVectorList(*sp.m_scanVectorList);
     }
     return *this;
}

#ifdef TEST_ScanPattern

int
main(int args, char **argv)
{
     char *line1 = ".scan scan1";
     char *line2 = " 1 2 3 4";
     char *line3 = "10HL";
     char *line4 = " - - - -";
     char *line5 = "MVT0";

     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 2);
     sf.AddSourceLine(line3, 3);
     sf.AddSourceLine(line4, 4);
     sf.AddSourceLine(line5, 5);

     MsgList ml;

     VectorLabelList(vll);
     VectorLabel vl("scan1", VL_SCAN);
     vll.AddVectorLabel(vl);

     ScanPattern sp1(&sf, &ml, &vll);

     if (ml.NumMsgs()         != 0) return 1;
     if (sp1.NumScanVectors() != 3) return 1;
     if (sp1.NumChannels()    != 4) return 1;
     if (sp1.NumPins()        != 4) return 1;

     const ScanVector *sv;

     sv = sp1.GetAtScanVector(0);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_1) return 1;
     if (sv->GetAtChannelValue(1) != CV_0) return 1;
     if (sv->GetAtChannelValue(2) != CV_H) return 1;
     if (sv->GetAtChannelValue(3) != CV_L) return 1;

     sv = sp1.GetAtScanVector(1);
     if (!sv)                              return 1;
     if (sv->GetAtChannelValue(0) != CV_REP) return 1;
     if (sv->GetAtChannelValue(1) != CV_REP) return 1;
     if (sv->GetAtChannelValue(2) != CV_REP) return 1;
     if (sv->GetAtChannelValue(3) != CV_REP) return 1;

     sv = sp1.GetAtScanVector(2);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_M) return 1;
     if (sv->GetAtChannelValue(1) != CV_V) return 1;
     if (sv->GetAtChannelValue(2) != CV_T) return 1;
     if (sv->GetAtChannelValue(3) != CV_0) return 1;

     ScanPattern *sp2;

     sp2 = new ScanPattern(sp1);

     if (sp1 != *sp2) return 1;

     char *fileName  = "ScanPattern.dat";
     char *asciiFile = "ScanPattern.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     sp2->WriteBinary(&bout);
     bout.close();

     delete sp2;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     sp2 = new ScanPattern(&bin, &ml);
     bin.close();

     if (ml.NumMsgs() != 0) return 1;
     if (sp1 != *sp2)       return 1;
	
     if (sp2->NumScanVectors() != 3) return 1;
     if (sp2->NumChannels()    != 4) return 1;
     if (sp2->NumPins()        != 4) return 1;

     sv = sp2->GetAtScanVector(0);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_1) return 1;
     if (sv->GetAtChannelValue(1) != CV_0) return 1;
     if (sv->GetAtChannelValue(2) != CV_H) return 1;
     if (sv->GetAtChannelValue(3) != CV_L) return 1;

     sv = sp2->GetAtScanVector(1);
     if (!sv)                              return 1;
     if (sv->GetAtChannelValue(0) != CV_REP) return 1;
     if (sv->GetAtChannelValue(1) != CV_REP) return 1;
     if (sv->GetAtChannelValue(2) != CV_REP) return 1;
     if (sv->GetAtChannelValue(3) != CV_REP) return 1;

     sv = sp2->GetAtScanVector(2);
     if (!sv)                            return 1;
     if (sv->GetAtChannelValue(0) != CV_M) return 1;
     if (sv->GetAtChannelValue(1) != CV_V) return 1;
     if (sv->GetAtChannelValue(2) != CV_T) return 1;
     if (sv->GetAtChannelValue(3) != CV_0) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     sp1.WriteASCII(&aout);
     sp2->WriteASCII(&aout);

     aout.close();

     delete sp2;

     return 0;
}

#endif
