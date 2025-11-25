#ifndef __DSPSendControl_h__
#define __DSPSendControl_h__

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


class PatternExport DSPSendControl
{
 public:

     // Create default
     DSPSendControl();

     DSPSendControl(unsigned int segmentID);

     // Copy;
     DSPSendControl(const DSPSendControl &dsc);

     // Load from Binary
     DSPSendControl(istream *in,
		     MsgList *ml);

     // Parse
     DSPSendControl(char               **line,
		     MsgList             *ml,
		     const PatternHeader *ph,
		     const SourceFile    *sf = (const SourceFile *)0,
		     const SourceLine    *sl = (const SourceLine *)0);

     ~DSPSendControl();

     // is INIT ....
     static bool IsStatement(const char *line);

     unsigned int GetSegmentID    (void) const { return m_segmentID; }

     bool operator== (const DSPSendControl &dsc) const;
     bool operator!= (const DSPSendControl &dsc) const;

     DSPSendControl &operator= (const DSPSendControl &dsc);

 private:
     
     void Init(void) 
	  { 
	       m_segmentID = 0;
	  }

     unsigned int m_segmentID;
};

#endif
