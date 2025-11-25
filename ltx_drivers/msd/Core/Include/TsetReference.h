#ifndef __TsetReference_h__
#define __TsetReference_h__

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


class PatternExport TsetReference : Label
{
public:

     // create default
     TsetReference();

     // create default
     TsetReference(const char *name);

     // copy;
     TsetReference(const TsetReference &tsr);

     // Load from binary file;
     TsetReference(istream *in,
		   MsgList *ml);

     // Parse
     TsetReference(char                 **line,
		   MsgList               *ml,
		   const PatternHeader   *ph,
		   const SourceFile      *sf = (const SourceFile *)0,
		   const SourceLine      *sl = (const SourceLine *)0);

     ~TsetReference();

     // is T=... 

     static bool IsStatement(const char *line);

     const char   *GetName         (void) const { return Name(); }

     bool          operator==      (const TsetReference &tsr) const;
     bool          operator!=      (const TsetReference &tsr) const;

     TsetReference &operator=       (const TsetReference &tsr);

private:

     void Init(void) {  }

     bool operator==(const Label &l2) const;
     bool operator==(const char  *l2) const;
     bool operator!=(const Label &l2) const;
     bool operator!=(const char  *l2) const;

};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-style: k&r
 * End:
 */
