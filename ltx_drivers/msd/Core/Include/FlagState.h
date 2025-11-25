#ifndef __FlagState_h__
#define __FlagState_h__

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


#define FLAG_S1        0x00000001  // LTXFX_DD1 },
#define FLAG_NOTS1     0x00000002  // LTXFX_DD1 },
#define FLAG_GF        0x00000004  // LTXFX_DD1 },
#define FLAG_NOTGF     0x00000008  // LTXFX_DD1 },
#define FLAG_F1        0x00000010  // LTXFX_DD1 },
#define FLAG_NOTF1     0x00000020  // LTXFX_DD1 },
#define FLAG_F2        0x00000040  // LTXFX_DD1 },
#define FLAG_NOTF2     0x00000080  // LTXFX_DD1 },
#define FLAG_F3        0x00000100  // LTXFX_DD1 },
#define FLAG_NOTF3     0x00000200  // LTXFX_DD1 },

class PatternExport FlagState
{
public:

     // create default
     FlagState();

     // create default
     FlagState(unsigned int state);

     // copy;
     FlagState(const FlagState &ms);

     // Load from binary file;
     FlagState(istream *in,
	       MsgList *ml);

     // Parse
     FlagState(char                 **line,
	       MsgList               *ml,
	       const PatternHeader   *ph,
	       const SourceFile      *sf = (const SourceFile *)0,
	       const SourceLine      *sl = (const SourceLine *)0);

     ~FlagState();

     // is FLAG={ ... 

     static bool IsStatement(const char *line);

     //parse
     unsigned int AddFlagState (char                 **line,
				 MsgList               *ml,
				 const SourceFile      *sf = (const SourceFile *)0,
				 const SourceLine      *sl = (const SourceLine *)0);

     bool          operator==   (const FlagState &ms) const;
     bool          operator!=   (const FlagState &ms) const;

     FlagState &operator=       (const FlagState &ms);

private:

     void Init(void) { m_flagState = 0x0; }

     uint32_t m_flagState;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
