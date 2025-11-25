//
// CSCLogCalRam.h
// Kurt Bunce
// October 31, 2008
// 
// Utility to dump the contents of Cal Ram to a log file
// 
#if !defined( _CSC_LOG_CAL_RAM_H_ )
#define _CSC_LOG_CAL_RAM_H_

#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"

namespace CSC {
    namespace Diag {
	namespace Dpin96{
   
	class CSCLogCalRam :  public CSCDynamicFormatLogic
		{
		public:
		    CSCLogCalRam ( );
		    ~CSCLogCalRam ( );
		    teDiagResult Test ( );
		    void registerTask();
		    int runTask();
            void log_format (const char *fname, U32 fmt);
            void log_edge (const char *fname, const char *ename, U32 fmt, RtTgEdge edge);
		};
	}
    }
}
#endif // _CSC_LOG_CAL_RAM_H_

