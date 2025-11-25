
#if !defined(_TASK_DPS16_CAL_H)
#define      _TASK_DPS16_CAL_H

#include "dcTaskBase.h"

//----------------------------------------------------------
// Dps16 wrappers
//

namespace CSC {
	namespace Diag { 
		namespace Dps16 {
			
			class CSCDpsInitCalWrapper: public CTaskBase
			{
			public:
				CSCDpsInitCalWrapper();
				virtual ~CSCDpsInitCalWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			class CSCDpsCalADCWrapper: public CTaskBase
			{
			public:
				CSCDpsCalADCWrapper();
				virtual ~CSCDpsCalADCWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			class CSCDpsCalDacWrapper: public CTaskBase
			{
			public:
				CSCDpsCalDacWrapper();
				virtual ~CSCDpsCalDacWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			class CSCDpsCalIMeasureWrapper: public CTaskBase
			{
			public:
				CSCDpsCalIMeasureWrapper();
				virtual ~CSCDpsCalIMeasureWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			class CSCDpsCalILimitWrapper: public CTaskBase
			{
			public:
				CSCDpsCalILimitWrapper();
				virtual ~CSCDpsCalILimitWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			class CSCDpsCalNistWrapper: public CTaskBase
			{
			public:
				CSCDpsCalNistWrapper();
				virtual ~CSCDpsCalNistWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			class CSCDpsDiagPrintCalWrapper: public CTaskBase
			{
			public:
				CSCDpsDiagPrintCalWrapper();
				virtual ~CSCDpsDiagPrintCalWrapper();
				virtual void registerTask();
				virtual int runTask();
			};
			
			
			
	} // name space Dps
    } // name space Diag
} // namespace CSC


#endif   //   _TASK_DPS16_CAL_H


