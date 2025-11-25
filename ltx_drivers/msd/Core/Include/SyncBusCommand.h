#ifndef __SyncBusCommand_h__
#define __SyncBusCommand_h__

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

#include <assert.h>
#include <stdlib.h>
#include <string>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


class PatternExport SyncBusCommand
{
public:

     // create default
     SyncBusCommand();

     // default;
     SyncBusCommand(const ChannelMapList *cml);

     // copy;
     SyncBusCommand(const SyncBusCommand &sbc);

     // Load from binary file;
     SyncBusCommand(istream *in,
		    MsgList *ml);

     // Parse
     SyncBusCommand(char                 **line,
		    MsgList               *ml,
		    const PatternHeader   *ph,
		    const SourceFile      *sf = (const SourceFile *)0,
		    const SourceLine      *sl = (const SourceLine *)0);

     ~SyncBusCommand();

     // is T=... 

     static bool IsStatement(const char *line);

     const ChannelMapList *GetChannelMapList(void) const { return m_cml; }

     bool          operator==      (const SyncBusCommand &sbc) const;
     bool          operator!=      (const SyncBusCommand &sbc) const;

     SyncBusCommand &operator=     (const SyncBusCommand &sbc);

private:

     void Init(void) { m_cml = (ChannelMapList *)0; }

     ChannelMapList *m_cml;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
