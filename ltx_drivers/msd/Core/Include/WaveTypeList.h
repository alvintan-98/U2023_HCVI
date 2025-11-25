#ifndef __WaveTypeList_h__
#define __WaveTypeList_h__

#include "WaveType.h"

class PatternExport WaveTypeList
{
 public:

     // create default
     WaveTypeList();

     // copy
     WaveTypeList(const WaveTypeList &wtl);

     // load from binary
     WaveTypeList(istream *in,
		  MsgList *ml);

     // delete
     ~WaveTypeList();


     const WaveType *FindWaveType(const char *name)     const;
     const WaveType *AddWaveType (const WaveType &wt);

     const WaveType *FirstWaveType(void) const { return m_waveTypeList; }


     const WaveTypeList &operator=(const WaveTypeList &wtl);

 private:

     void Blank(void);

     void Init(void)
	  {
	       m_waveTypeList = (WaveType *)0;
	  }

     WaveType *m_waveTypeList;



};

#endif
