#ifndef __WaveFormControl_h__
#define __WaveFormControl_h__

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
     WFC_LADDR,
     WFC_LCNTR,
     WFC_LADDR_INDIRECT_DSPSEND,
     WFC_LCNTR_INDIRECT_DSPSEND,
     WFC_LADDR_INDIRECT_CAPTURE,
     WFC_LCNTR_INDIRECT_CAPTURE,
     WFC_LADDR_INDIRECT_REGSEND,
     WFC_LCNTR_INDIRECT_REGSEND,
     WFC_LAST                       // Leave last
} WaveFormOpcode;

class PatternExport WaveFormControl
{
public:

     // create default
     WaveFormControl();

     // create default
     WaveFormControl(WaveFormOpcode wfo,
		     const WaveForm *wf);

     // copy;
     WaveFormControl(const WaveFormControl &wfc);

     // Load from binary file;
     WaveFormControl(istream *in,
		     MsgList *ml);

     // Parse
     WaveFormControl(char                 **line,
		     MsgList               *ml,
		     const PatternHeader   *ph,
		     const SourceFile      *sf = (const SourceFile *)0,
		     const SourceLine      *sl = (const SourceLine *)0);

     ~WaveFormControl();

     // is <wave form name> ... 

     static bool IsStatement(const char *line, const PatternHeader *ph);

#ifdef UNUSED_TEST_WaveFormControl_CODE
     WaveFormOpcode   GetWaveFormOpcode  (void) const; 
     const WaveForm  *GetWaveForm        (void) const;
#endif // UNUSED_TEST_WaveFormControl_CODE
     bool             SameWaveFormControl(const WaveFormControl &wfc) const;
     
     bool             operator==         (const WaveFormControl &wfc) const;
     bool             operator!=         (const WaveFormControl &wfc) const;

     WaveFormControl &operator=          (const WaveFormControl &wfc);

private:

     void Init(void) 
	  { 
	       m_waveFormOpcode = WFC_LAST; 
	       m_waveForm       = (WaveForm *)0;
	  }

     WaveFormOpcode  m_waveFormOpcode;
     WaveForm       *m_waveForm;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
