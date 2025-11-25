#ifndef __WaveTypeControl_h__
#define __WaveTypeControl_h__

#include "DDTypes.h"
#include "SourceFile.h"
#include "PatternHeader.h"
#include "msd/Core/Include/Label.h"
#include "msd/Core/Include/DDTypes.h"
#include "msd/Core/Include/PatternDll.h"
#include "msd/Core/Include/ChannelMapList.h"
#include "msd/Core/Include/Dlink.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/WaveTypeList.h"
#include "msd/Core/Include/SourceFile.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"

typedef enum
{
     WTC_HOLD = 0,
     WTC_NEXT,
     WTC_START,
     WTC_LAST      // Leave last
} WaveTypeOpcode;

class PatternExport WaveTypeControl
{
public:

     // create default
     WaveTypeControl();

     // create default
     WaveTypeControl(const WaveType &wt,
		     WaveTypeOpcode wto);

     // copy;
     WaveTypeControl(const WaveTypeControl &ms);

     // Load from binary file;
     WaveTypeControl(istream *in,
		     MsgList *ml);

     // Parse
     WaveTypeControl(char                 **line,
		     MsgList               *ml,
		     const PatternHeader   *ph,
		     const SourceFile      *sf = (const SourceFile *)0,
		     const SourceLine      *sl = (const SourceLine *)0);

     ~WaveTypeControl();

     // is <wave type name> ... 

     static bool IsStatement(const char *line, const PatternHeader *ph);

     WaveTypeOpcode   GetWaveTypeOpcode  (void) const; 

     bool             SameWaveTypeControl(const WaveTypeControl &wtc) const;
     
     bool             operator==         (const WaveTypeControl &wtc) const;
     bool             operator!=         (const WaveTypeControl &wtc) const;

     WaveTypeControl &operator=          (const WaveTypeControl &wtc);

private:

     void Init(void) 
	  { 
	       m_waveTypeOpcode = WTC_HOLD; 
	       m_waveType       = (WaveType *)0;
	  }

     WaveTypeOpcode  m_waveTypeOpcode;
     WaveType       *m_waveType;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
