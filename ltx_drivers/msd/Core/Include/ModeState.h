#ifndef __ModeState_h__
#define __ModeState_h__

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


#define MODE_IFON      0x00000001  // LTXFX_DD1 },
#define MODE_IFOFF     0x00000002  // LTXFX_DD1 },
#define MODE_TCION     0x00000004  // LTXFX_DD1 },
#define MODE_TCIOFF    0x00000008  // LTXFX_DD1 },

class PatternExport ModeState
{
public:

     // create default
     ModeState();

     // create default
     ModeState(unsigned int state);

     // copy;
     ModeState(const ModeState &ms);

     // Load from binary file;
     ModeState(istream *in,
	       MsgList *ml);

     // Parse
     ModeState(char                 **line,
	       MsgList               *ml,
	       const PatternHeader   *ph,
	       const SourceFile      *sf = (const SourceFile *)0,
	       const SourceLine      *sl = (const SourceLine *)0);

     ~ModeState();

     // is MODE={ ... 

     static bool IsStatement(const char *line);

#ifdef TEST_ModeState
     bool          HasModeState (unsigned int flag) const;
#endif

     //parse
     unsigned int AddModeState (char                 **line,
				 MsgList               *ml,
				 const SourceFile      *sf = (const SourceFile *)0,
				 const SourceLine      *sl = (const SourceLine *)0);

     bool          operator==   (const ModeState &ms) const;
     bool          operator!=   (const ModeState &ms) const;

     ModeState &operator=       (const ModeState &ms);

private:

     void Init(void) { m_modeState = 0x0; }

     uint32_t m_modeState;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
