#ifndef __PinStateList_h__
#define __PinStateList_h__

#include "PinState.h"

class PatternExport PinStateList
{
 public:
     PinStateList() { Init(); }

     // Parse [ \t]* [[ \t]* [<pin state> [ \t]* [, [ \t]]]*
     PinStateList(char              **line,
		  MsgList            *ml,
		  ChannelMapList     *cml,
		  const SourceFile   *sf = (const SourceFile *)0,
		  const SourceLine   *sl = (const SourceLine *)0);
     PinStateList(const PinStateList &pinStateList);

     // load from binary file;
     PinStateList(istream            *in,
		  MsgList            *ml);

     ~PinStateList();

     // save to file;
#ifdef TEST_PinStateList
     const PinState  *FindPinState (const char *name)   const;
#endif
     const PinState  *AddPinState  (const PinState &pinState);

     bool             SamePinStateList(const PinStateList &psl) const;
     bool             operator==      (const PinStateList &psl) const;
     bool             operator!=      (const PinStateList &psl) const;

 private: 

     const PinState  *AddPinState  (PinState *pinState);

     const PinStateList &operator= (const PinStateList &pinStateList);


 private:

     void Init(void) { m_pinStateList = (PinState *)0; }

     PinState *m_pinStateList;
};

#endif
