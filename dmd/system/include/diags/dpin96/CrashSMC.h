#if !defined( _CRASH_SMC_H_ )
#define _CRASH_SMC_H_

#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"

namespace CSC {
    namespace Diag {
	namespace Dpin96{
   
	class CrashSMC :  public CSCDynamicFormatLogic
		{
		public:
		    CrashSMC ( );
		    ~CrashSMC ( );
		    teDiagResult Test ( );
		    void registerTask();
		    int runTask();
		};
	}
    }
}
#endif // _CRASH_SMC_H_
