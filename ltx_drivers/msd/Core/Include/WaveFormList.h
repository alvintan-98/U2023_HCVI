#ifndef __WaveFormList_h__
#define __WaveFormList_h__

#include "WaveForm.h"

class PatternExport WaveFormList
{
 public:

     // create default
     WaveFormList();

     // copy
     WaveFormList(const WaveFormList &wfl);

     // load from binary
     WaveFormList(istream *in,
		  MsgList *ml);

     // delete
     ~WaveFormList();


     const WaveForm *FindWaveForm(const char *name)     const;
     const WaveForm *AddWaveForm (const WaveForm &wf);


     const WaveFormList &operator=(const WaveFormList &wfl);

 private:

     void Blank(void);

     void Init(void)
	  {
	       m_waveFormList = (WaveForm *)0;
	  }

     WaveForm *m_waveFormList;
};

#endif
