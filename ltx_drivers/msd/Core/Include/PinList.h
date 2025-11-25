#ifndef __PinList_h__
#define __PinList_h__

#include "PatternDll.h"
#include "Pin.h"
#include "Dlink.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"

class PatternExport PinList : public Dlink
{
 public:

     // copy;
     PinList (const PinList &pinList);

     // create;
     PinList ();

     // parse <PinList>   := ([ \t]* <pin> | <pin range> [ \t]* [,[ \t]*])* ;
     //       <pin range> := <pin> [ \t]* .. [ \t]* <pin>                   ;
     PinList (char            **line, 
	      MsgList          *ml,
	      const SourceFile *sf = (const SourceFile *)0,
	      const SourceLine *sl = (const SourceLine *)0,
	      int               n  = -1);

     // load from binary file;
     PinList (istream       *in,
	      MsgList       *ml);

     ~PinList();

     const Pin     *GetAtPin   (unsigned int index) const;

     unsigned int  NumPins    (void)               const;
     const Pin     *FirstPin   (void)               const;
     const Pin     *FindPin    (unsigned int v)     const;
     const Pin     *AddPin     (unsigned int  v);
     const Pin     *AddPin     (const Pin     &pin);

     bool           SamePinList(const PinList &pl) const;

     bool           operator== (const PinList &pl) const;
     bool           operator!= (const PinList &pl) const;

     const PinList  &operator=(const PinList &pinList);

 private:
     const Pin *AddPin(Pin *pin);

 private:
     void Init(void) { m_pinList = m_lastPin = (Pin *)0; 
     m_numPins = 0;
     }

     unsigned int  m_numPins;
     Pin           *m_pinList;
     Pin           *m_lastPin;
};
        
#endif
