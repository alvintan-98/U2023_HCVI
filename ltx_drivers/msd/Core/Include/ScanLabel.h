#ifndef __ScanLabel_h__
#define __ScanLabel_h__

#include "PatternDll.h"
#include "PinList.h"
#include "Label.h"
#include "VectorLabelList.h"

class PatternExport ScanLabel : public Label
{
 public:
    
     // copy;
     ScanLabel(const ScanLabel &sl);

     // create;
     ScanLabel(const char      *name,
	       const PinList   &channelList);

     // load from binary file;
     ScanLabel(istream         *in,
	       MsgList         *ml);

     // Parse;
     ScanLabel(SourceFile      *sf,
	       MsgList         *ml,
	       VectorLabelList *vll,
	       unsigned int    offset = 0);

     ~ScanLabel();
     unsigned int  NumPins    (void)                   const;
     bool           SamePinList(const ScanLabel &sl)    const;
     bool           SamePinList(const PinList   &pl)    const;

     bool           operator== (const PinList    &pl)   const;
     bool           operator!= (const PinList    &pl)   const;

     // comparision;

     bool           SameLabel  (const char        *n)   const;    
     bool           SameLabel  (const Label       &l)   const;    
     bool           SameLabel  (const ScanLabel   &sl)  const;    
     bool           SameScanLabel(const ScanLabel &sl)  const;
    
     bool           operator== (const char *n)          const;
     bool           operator!= (const char *n)          const;

     bool           operator== (const Label      &l)    const;
     bool           operator!= (const Label      &l)    const;

     bool           operator== (const ScanLabel &sl)    const;
     bool           operator!= (const ScanLabel &sl)    const;

     // new members;
     static bool    IsDirective  (const char *line);

 protected:

     const ScanLabel &operator=(const ScanLabel &sl);

 private:

     void Init(void) { m_pinList = (PinList *)0; }

     PinList       *m_pinList;

};

#endif
