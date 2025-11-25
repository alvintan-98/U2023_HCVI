#ifndef __DataSendControl_h__
#define __DataSendControl_h__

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
     DSC_HOLD = 0,
     DSC_SHIFT,
     DSC_START,
     DSC_NEXT,
     DSC_LREG,
     DSC_MAXTYPE
} DSCType;


class PatternExport DataSendControl
{
 public:

     // Create default
     DataSendControl();

     DataSendControl(unsigned int unit,
		     const DSCType type);

     // Copy;
     DataSendControl(const DataSendControl &dsc);

     // Load from Binary
     DataSendControl(istream *in,
		     MsgList *ml);

     // Parse
     DataSendControl(char               **line,
		     MsgList             *ml,
		     const PatternHeader *ph,
		     const SourceFile    *sf = (const SourceFile *)0,
		     const SourceLine    *sl = (const SourceLine *)0);

     ~DataSendControl();

     // is W# = ....
     static bool IsStatement(const char *line);

     DSCType       GetType    (void) const { return m_type; }
     unsigned int GetUnit    (void) const { return m_unit; }

     bool operator== (const DataSendControl &dsc) const;
     bool operator!= (const DataSendControl &dsc) const;

     DataSendControl &operator= (const DataSendControl &dsc);

 private:
     
     void Init(void) 
	  { 
	       m_unit = 0;
	       m_type = DSC_HOLD;
	  }

     unsigned int m_unit;
     DSCType       m_type;
};

#endif
