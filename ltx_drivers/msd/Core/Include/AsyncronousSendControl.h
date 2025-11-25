#ifndef __AsyncronousSendControl_h__
#define __AsyncronousSendControl_h__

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


typedef enum
{
     ASRM_NOP = 0,
     ASRM_TRIGGER,
     ASRM_MAXTYPE // leave last
} ASRMType;


class PatternExport AsyncronousSendControl
{
 public:

     // Create default
     AsyncronousSendControl();

     AsyncronousSendControl(unsigned int unit,
			    const ASRMType type);

     // Copy;
     AsyncronousSendControl(const AsyncronousSendControl &asrm);

     // Load from Binary
     AsyncronousSendControl(istream *in,
			    MsgList *ml);

     // Parse
     AsyncronousSendControl(char               **line,
			    MsgList             *ml,
			    const PatternHeader *ph,
			    const SourceFile    *sf = (const SourceFile *)0,
			    const SourceLine    *sl = (const SourceLine *)0);

     ~AsyncronousSendControl();

     // is W# = ....
     static bool IsStatement(const char *line);

     ASRMType       GetType    (void) const { return m_type; }
     unsigned int  GetUnit    (void) const { return m_unit; }

     bool operator== (const AsyncronousSendControl &asrm) const;
     bool operator!= (const AsyncronousSendControl &asrm) const;

     AsyncronousSendControl &operator= (const AsyncronousSendControl &asrm);

 private:
     
     void Init(void) 
	  { 
	       m_unit = 0;
	       m_type = ASRM_NOP;
	  }

     unsigned int m_unit;
     ASRMType       m_type;
};

#endif
