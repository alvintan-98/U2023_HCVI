#ifndef __TimingSet_h__
#define __TimingSet_h__

#include "PatternDll.h"
#include "Label.h"
#include "PinStateList.h"
#include "PinList.h"
#include "PatternDll.h"

class PatternExport TimingSet : public Label
{
public:

    // copy;
    TimingSet (const TimingSet &tset);

    // create;
    TimingSet (const char       *name, const PinStateList &pinStateList);

    // Parse .tset [ \t]+ <label> [ \t]* =[ \t]*{<pin state list>} [ \t]* ;
    TimingSet (SourceFile *sf, MsgList *ml, ChannelMapList *cml);

    // create from binary file;
    TimingSet(istream           *in,
	      MsgList           *ml);

    ~TimingSet();

#ifdef TEST_TimingSet
    unsigned long       NumPinStates   (void)               const;
#endif
#ifdef TEST_TimingSet
    const PinState     *FindPinState   (const char *name)   const;
#endif

    bool                SameTimingSet    (const TimingSet    &ts)  const;

    bool                SamePinStateList (const TimingSet    &ts)  const;

    bool                operator==       (const TimingSet    &ts)  const;
    bool                operator!=       (const TimingSet    &ts)  const;

    static bool    IsDirective  (const char *line);

protected:

    const TimingSet &operator=(const TimingSet &tset);

private:
    bool operator==(const Label &l2) const;
    bool operator==(const char  *l2) const;
    bool operator!=(const Label &l2) const;
    bool operator!=(const char  *l2) const;

    void Init(void) { m_pinStateList = (PinStateList *)0; }

    PinStateList *m_pinStateList;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */

