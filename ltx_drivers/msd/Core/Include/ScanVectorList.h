#ifndef __ScanVectorList_h__
#define __ScanVectorList_h__

#include "ScanVector.h"
#include "ScanLabel.h"

class PatternExport ScanVectorList
{
 public:

     // copy;
     ScanVectorList(const ScanVectorList    &svl);

     // create;
     ScanVectorList();

     // load from binary file;
     ScanVectorList(istream           *in,
		    MsgList           *ml,
		    bool               compact = 0);

     // Parse;
     ScanVectorList(SourceFile        *sf,
		    MsgList           *ml,
		    const ScanLabel   *sl);

     ~ScanVectorList();

     // members;
#ifdef UNUSED_TEST_ScanVectorList_CODE
     unsigned int      NumChannels        (void)                      const;
#endif // UNUSED_TEST_ScanVectorList_CODE
     unsigned int      NumScanVectors     (void)                      const;
#ifdef UNUSED_TEST_ScanVectorList_CODE
     const ScanVector  *GetAtScanVector    (unsigned int index)       const;
#endif // UNUSED_TEST_ScanVectorList_CODE
	 
     const ScanVector  *AddScanVector      (const ScanVector &sv);

     // comparision;

     bool               SameScanVectorList (const ScanVectorList &svl) const;

     bool               operator==         (const ScanVectorList &svl) const;
     bool               operator!=         (const ScanVectorList &svl) const;

 protected:

     const ScanVectorList    &operator=    (const ScanVectorList &svl);

 private:

     void Init(void) { m_scanVectorList = (ScanVector *)0; }

     ScanVector *m_scanVectorList;
};

#endif
