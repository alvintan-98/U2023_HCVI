#ifndef __ScanPattern_h__
#define __ScanPattern_h__

#include "ScanLabel.h"
#include "ScanVectorList.h"

class PatternExport ScanPattern : public Dlink
{
 public:

     // copy;
     ScanPattern(const ScanPattern &sp);
     // Load from binary file;
     ScanPattern(istream             *in,
		 MsgList              *ml,
		 bool                  compact = 0);

     // Parse;
     ScanPattern(SourceFile           *sf,
		 MsgList              *ml,
		 VectorLabelList      *vll,
		 unsigned int         offset = 0);

     ~ScanPattern();


#ifdef UNUSED_TEST_ScanPattern_CODE
     void                  WriteASCII        (ostream *out)              const;
#endif // UNUSED_TEST_ScanPattern_CODE
	 
     const char           *Name              (void)                      const;

#ifdef UNUSED_TEST_ScanPattern_CODE
     unsigned int         NumPins           (void)                      const;
#endif // UNUSED_TEST_ScanPattern_CODE

#ifdef UNUSED_TEST_ScanPattern_CODE
     unsigned int         NumChannels       (void)                      const;
#endif // UNUSED_TEST_ScanPattern_CODE
     unsigned int         NumScanVectors    (void)                      const;
#ifdef UNUSED_TEST_ScanPattern_CODE
     const ScanVector     *GetAtScanVector   (unsigned int index)       const;
#endif // UNUSED_TEST_ScanPattern_CODE
     // comparison;

     bool                  SameScanLabel     (const char *n)             const;
     bool                  SameScanLabel     (const Label &l)            const;
     bool                  SameScanLabel     (const ScanLabel &sl)       const;
     bool                  SameScanLabel     (const ScanPattern &sp)     const;
     bool                  SamePinList       (const PinList   &pl)       const;

     bool                  operator==        (const PinList    &pl)      const;
     bool                  operator!=        (const PinList    &pl)      const;


     bool                  operator==        (const char *n)             const;
     bool                  operator==        (const Label &l)            const;
     bool                  operator==        (const ScanLabel &sl)       const;
     bool                  operator!=        (const char *n)             const;
     bool                  operator!=        (const Label &l)            const;
     bool                  operator!=        (const ScanLabel &sl)       const;

     bool                  SameScanVectorList(const ScanVectorList &svl) const;
     bool                  SameScanVectorList(const ScanPattern &sp)     const;

     bool                  operator==        (const ScanVectorList &svl) const;
     bool                  operator!=        (const ScanVectorList &svl) const;

     bool                  SameScanPattern   (const ScanPattern &sp)     const;

     bool                  operator==        (const ScanPattern &sp)     const;
     bool                  operator!=        (const ScanPattern &sp)     const;
 protected:

     const ScanPattern &   operator=(const ScanPattern &sp);

 private:

     void Init() { m_scanLabel      = (ScanLabel *)0; 
     m_scanVectorList = (ScanVectorList *)0;
     }


     ScanLabel      *m_scanLabel;
     ScanVectorList *m_scanVectorList;

};

#endif
