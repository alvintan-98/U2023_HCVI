#ifndef __ControlFlags_h__
#define __ControlFlags_h__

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

#include <iostream>
#include <fstream>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


#define CF_MASK        0x00000001  // STEPTECH_DD1 },                  
#define CF_BREAK       0x00000002  // STEPTECH_DD1 | MTEST_DUTIO_DD1 },
#define CF_MATCH       0x00000004  // STEPTECH_DD1 | MTEST_DUTIO_DD1 },
#define CF_TMUARM      0x00000008  // STEPTECH_DD1 },                  
#define CF_A0SYNC      0x00000010  // STEPTECH_DD1 },                  
#define CF_A1SYNC      0x00000020  // STEPTECH_DD1 },                  
#define CF_S1FLAG      0x00000040  // STEPTECH_DD1 | MTEST_DUTIO_DD1 },
#define CF_S2FLAG      0x00000080  // STEPTECH_DD1 | MTEST_DUTIO_DD1 },
#define CF_DIGSYNC     0x00000100  // STEPTECH_DD1 },                  
#define CF_WGSYNC      0x00000200  // STEPTECH_DD1 },                  
#define CF_SCOPESYNC   0x00000400  // STEPTECH_DD1 },                  
#define CF_SEQSYNCT0   0x00000800  // STEPTECH_DD1 }, // SVM only;     
#define CF_SEQMASTER   0x00001000  // STEPTECH_DD1 }, // SVM only;     
#define CF_SBSYNC      0x00002000  // STEPTECH_DD1 }, // SVM only;     
#define CF_TDIO_WGTRIG 0x00004000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_WDTRIG 0x00008000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_ADSYNC 0x00010000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_AATRIG 0x00020000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_PPTRIG 0x00040000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_PITRIG 0x00080000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_GPTRIG 0x00100000  //                MTEST_DUTIO_DD1 },
#define CF_TDIO_PATRIG 0x00200000  //                MTEST_DUTIO_DD1 },

/**
 * WGENTRIG   -- Waveform-Generator Trigger: TDIO initiates a remote waveform-generator burst.
 * WDIGTRIG   -- Waveform-Digitizer Trigger: TDIO initiates a remote waveform-digitizer burst.
 * ADCSYNC    -- Analog-Digital Converter Sync: synchronizes TDIO A/D converters.
 * ANAACQTRIG -- Analog-Acquisition Trigger: initiates a TDIO analog-sampling burst.
 * PRMPRGTRIG -- PROM-Programming Trigger: initiates a DUT PROM-programming pulse.
 * PMUINTTRIG -- PMU-Integration Trigger: initiates a TDIO PMU-integrating current-measurement cycle.
 * TDIOGPTRIG -- TDIO General-Purpose Trigger: TDIO generates a general-purpose trigger (onto SyncBus) to initiate a remote-instrument 
 *               (and possibly also local) function. 
 */

class PatternExport ControlFlags
{
public:


     // create default
     ControlFlags(unsigned int flags);

     // copy;
     ControlFlags(const ControlFlags &cf);

     // Load from binary file;
     ControlFlags(istream *in,
		  MsgList *ml);

     // Parse
     ControlFlags(char                 **line,
		  MsgList               *ml,
		  const PatternHeader   *ph,
		  const SourceFile      *sf = (const SourceFile *)0,
		  const SourceLine      *sl = (const SourceLine *)0);

     ~ControlFlags();

     // is C={ ... 

     static bool IsStatement(const char *line);

     unsigned int GetControlFlags(void) const; 
#ifdef TEST_ControlFlags
     bool          HasControlFlags(unsigned int flag) const;
#endif
     //parse
     unsigned int AddControlFlags(char                 **line,
				   MsgList               *ml,
				   const PatternHeader   *ph,
				   const SourceFile      *sf = (const SourceFile *)0,
				   const SourceLine      *sl = (const SourceLine *)0);

     bool          operator==      (const ControlFlags &cf) const;
     bool          operator!=      (const ControlFlags &cf) const;

     ControlFlags &operator=       (const ControlFlags &cf);

private:

     void Init(void) { m_controlFlags = 0x0; }

     uint32_t m_controlFlags;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
