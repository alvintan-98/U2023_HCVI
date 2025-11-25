#ifndef __DataAcquireControl_h__
#define __DataAcquireControl_h__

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
     DAC_HOLD = 0,
     DAC_SHIFT,
     DAC_STORE,
     DAC_SHIFTST,
     DAC_NEXT,
     DAC_MAXTYPE
} DACType;


class PatternExport DataAcquireControl
{
 public:

     // Create default
     DataAcquireControl();

     DataAcquireControl(unsigned int unit,
			const DACType type);

     // Copy;
     DataAcquireControl(const DataAcquireControl &dac);

     // Load from Binary
     DataAcquireControl(istream *in,
			MsgList *ml);

     // Parse
     DataAcquireControl(char                 **line,
			MsgList               *ml,
			const PatternHeader   *ph,
			const SourceFile      *sf = (const SourceFile *)0,
			const SourceLine      *sl = (const SourceLine *)0);

     ~DataAcquireControl();

     // is W# = ....
     static bool IsStatement(const char *line);

     DACType       GetType    (void) const { return m_type; }
     unsigned int GetUnit    (void) const { return m_unit; }

     bool operator== (const DataAcquireControl &dac) const;
     bool operator!= (const DataAcquireControl &dac) const;

     DataAcquireControl &operator= (const DataAcquireControl &dac);

 private:
     
     void Init(void) 
	  { 
	       m_unit = 0;
	       m_type = DAC_HOLD;
	  }

     unsigned int m_unit;
     DACType       m_type;
};

#endif
