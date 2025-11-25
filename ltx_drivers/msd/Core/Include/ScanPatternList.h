#ifndef __ScanPattern_List_h__
#define __ScanPattern_List_h__

#include "ScanPattern.h"

class PatternExport ScanPatternList
{
 public:

     // copy;
     ScanPatternList(const ScanPatternList &spl);

     //create;
     ScanPatternList();

     // Load from binary file;
     ScanPatternList(istream         *in,
		     MsgList         *ml,
		     bool             compact = 0);

     //Parse;
     ScanPatternList(SourceFile      *sf,
		     MsgList         *ml,
		     VectorLabelList *vll,
		     unsigned int    offset = 0);

     ~ScanPatternList();


#ifdef UNUSED_TEST_ScanPatternList_CODE
     void               WriteASCII          (ostream *out)        const;
#endif // UNUSED_TEST_ScanPatternList_CODE

     // members;
     unsigned int      NumScanPatterns     (void)                const;
     unsigned int      NumTotalScanVectors (void)                const;

#ifdef UNUSED_TEST_ScanPatternList_CODE
     const ScanPattern *GetAtScanPattern    (unsigned int index) const;
#endif // UNUSED_TEST_ScanPatternList_CODE
     const ScanPattern *FindScanPattern     (const char *name)    const;

     const ScanPattern *AddScanPattern      (const ScanPattern &sp,
					     MsgList         *ml = (MsgList *)0);

     const ScanPattern *AddScanPattern      (SourceFile      *sf,
					     MsgList         *ml,
					     VectorLabelList *vll,
					     unsigned int    offset = 0);

     // comparision;

     bool  SameScanPatternList   (const ScanPatternList &spl) const;

     bool  operator==            (const ScanPatternList &spl) const;
     bool  operator!=            (const ScanPatternList &spl) const;

 protected:

     ScanPatternList &operator=  (const ScanPatternList &spl);

 private:

     void Init(void) { m_scanPatternList = (ScanPattern *)0; }

     ScanPattern *m_scanPatternList;
};

#endif
