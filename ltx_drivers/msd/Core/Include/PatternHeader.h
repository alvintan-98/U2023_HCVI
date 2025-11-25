#ifndef __PatternHeader_h__
#define __PatternHeader_h__


#include "PTDIList.h"
#include "PatternInfo.h"
#include "VectorLabelList.h"
#include "TimingSetList.h"
#include "PatternLabel.h"
#include "WaveFormList.h"
#include "PatternExecMode.h"

// to avoid adding args to stack, just add any new pattern header info
// here - this will get passed to the vector parsing routines which can then access
// all of the pattern header data
// none of the pointers are owned by this class - they are all owned by the pattern

class PatternExport PatternHeader
{
 public:

     PatternHeader();
     ~PatternHeader();

     const PTDI            *GetPTDI           (void) const;
     const PatternInfo     *GetPatternInfo    (void) const;
     const ChannelMapList  *GetChannelMapList (void) const;
     const VectorLabelList *GetVectorLabelList(void) const;
     const TimingSetList   *GetTimingSetList  (void) const;
     const PatternLabel    *GetPatternLabel   (void) const;
     const WaveTypeList    *GetWaveTypeList   (void) const;
     const WaveFormList    *GetWaveFormList   (void) const;
     const PatternExecMode *GetExecMode       (void) const;

     void  SetPTDI           (const PTDI            *ptdi);
     void  SetPatternInfo    (const PatternInfo     *pi);
     void  SetChannelMapList (const ChannelMapList  *cml);
     void  SetVectorLabelList(const VectorLabelList *vll);
     void  SetTimingSetList  (const TimingSetList   *tsl);
     void  SetPatternLabel   (const PatternLabel    *pl);
     void  SetWaveTypeList   (const WaveTypeList    *wtl);
     void  SetWaveFormList   (const WaveFormList    *wfl);
     void  SetExecMode       (const PatternExecMode *exm);

     static bool IsDirective  (const char *line);
 private:

     void Init(void) { 
	  m_ptdi            = (PTDI            *)0;
	  m_patternInfo     = (PatternInfo     *)0;
	  m_channelMapList  = (ChannelMapList  *)0;
	  m_vectorLabelList = (VectorLabelList *)0;
	  m_timingSetList   = (TimingSetList   *)0;
	  m_patternLabel    = (PatternLabel    *)0;
	  m_waveTypeList    = (WaveTypeList    *)0;
	  m_waveFormList    = (WaveFormList    *)0;
      m_execMode        = (PatternExecMode *)0;
     }

     const PTDI            * m_ptdi;
     const PatternInfo     * m_patternInfo;
     const ChannelMapList  * m_channelMapList;
     const VectorLabelList * m_vectorLabelList;
     const TimingSetList   * m_timingSetList;
     const PatternLabel    * m_patternLabel;
     const WaveTypeList    * m_waveTypeList;
     const WaveFormList    * m_waveFormList;
     const PatternExecMode * m_execMode;

};

#endif

