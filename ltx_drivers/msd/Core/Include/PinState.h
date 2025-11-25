#ifndef __PinState_h__
#define __PinState_h__

#include "ChannelMapList.h"

typedef enum
{
     PINSTATE_DRIVE = 0,
     PINSTATE_COMPARE
} PinDriveState;

class PatternExport PinState : public Label
{
 public:

     PinState(const PinState   &pinState);

     // load from binary file;
     PinState(istream          *in,
	      MsgList          *ml);

     // parse <PinState>   := <PinList>    [ \t]* : [ \t]*C|D
     // parse <PinState>   := <ChannelMap> [ \t]* : [ \t]*C|D
     PinState (char            **line, 
	       MsgList          *ml, 
	       ChannelMapList   *cml,
	       const SourceFile *sf = (const SourceFile *)0,
	       const SourceLine *sl = (const SourceLine *)0);

     ~PinState();


#ifdef TEST_PinState
     unsigned long  NumPins    (void)               const;
#endif

#ifdef TEST_PinState
     const Pin     *FindPin    (unsigned int v)     const;
#endif
#ifdef TEST_PinState
     PinDriveState  DriveState (void)               const;
#endif
     bool           SamePinState     (const PinState &ps)  const;

     bool           SamePinDriveState(const PinState &ps)  const;
     bool           SamePinDriveState(PinDriveState  pds)  const;
     bool           SamePinList      (const PinList  &pl)  const;


     bool           operator==       (const PinState &ps)  const;
     bool           operator==       (const PinList  &pl)  const;
     bool           operator==       (PinDriveState   pds) const;

     bool           operator!=       (const PinState &ps)  const;
     bool           operator!=       (const PinList  &pl)  const;
     bool           operator!=       (PinDriveState   pds) const;

 protected:

     const PinState &operator= (const PinState &pinState);

 private:

     bool operator==(const Label &l2) const;
     bool operator==(const char  *l2) const;
     bool operator!=(const Label &l2) const;
     bool operator!=(const char  *l2) const;

     void Init(void) { m_pinList       = (PinList *)0;
     m_pinDriveState = PINSTATE_DRIVE; }

     PinList       *m_pinList;
     PinDriveState  m_pinDriveState;
};


#endif
