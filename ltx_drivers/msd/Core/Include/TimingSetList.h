#ifndef __TimingSetlist_h__
#define __TimingSetlist_h__

#include "PatternDll.h"
#include "TimingSet.h"

#define TSET_NOTFOUND 0xFFFFFFFF
#define TSET_PREVIOUS 0xFFFFFFFE

class PatternExport TimingSetList
{
 public:
     // copy;
     TimingSetList(const TimingSetList &tsl);

     // create;
     TimingSetList();

     // load from binary file;
     TimingSetList(istream *in,
		   MsgList *ml);

     ~TimingSetList();


     // member access;

     unsigned int    NumTimingSets          (void)                const;
     const TimingSet *GetAtTimingSet         (unsigned int index) const;
     const TimingSet *FindTimingSet          (const char   *name)  const;
     signed int             FindTimingSetReference (const char   *name)  const;

     const TimingSet *AddTimingSet (const TimingSet &ts,
				    MsgList          *ml=(MsgList *)0,
				    const SourceFile *sf=(const SourceFile *)0,
				    const SourceLine *sl=(const SourceLine *)0);

     bool             SameTimingSetList(const TimingSetList &tsl) const;

     bool             operator==       (const TimingSetList &tsl) const;
     bool             operator!=       (const TimingSetList &tsl) const;

 protected:

     const TimingSet *AddTimingSet  (TimingSet *ts);

     const TimingSetList &operator=(const TimingSetList &tsl);

 private:
    
     void Init(void) { m_timingSetList = (TimingSet *)0; }

     TimingSet  *m_timingSetList;
};

#endif 
