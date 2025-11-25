#if !defined(_TASK_DPS16_DIAG_H)
#define      _TASK_DPS16_DIAG_H


#include "dcTaskBase.h"

//----------------------------------------------------------
// Dps16 Cal Diag wrappers
//

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    class CSCDpsDiagReadFPGAWrapper : public CTaskBase{
	    public:
		CSCDpsDiagReadFPGAWrapper();
		virtual ~CSCDpsDiagReadFPGAWrapper();
		virtual void registerTask();
		virtual int runTask();
	    };

	    class CSCDpsDiagVerifyADCWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagVerifyADCWrapper();
		    virtual ~CSCDpsDiagVerifyADCWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
			
	    class CSCDpsDiagForceVoltageWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagForceVoltageWrapper();
		    virtual ~CSCDpsDiagForceVoltageWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
			
	    class CSCDpsDiagCurrentMeasureWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagCurrentMeasureWrapper();
		    virtual ~CSCDpsDiagCurrentMeasureWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsDiagCurrentLimitWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagCurrentLimitWrapper();
		    virtual ~CSCDpsDiagCurrentLimitWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsDiagGangMode_4AWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagGangMode_4AWrapper();
		    virtual ~CSCDpsDiagGangMode_4AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsDiagGangMode_8AWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagGangMode_8AWrapper();
		    virtual ~CSCDpsDiagGangMode_8AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsDiagGangMode_16AWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagGangMode_16AWrapper();
		    virtual ~CSCDpsDiagGangMode_16AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsDiagSiteCtrlWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagSiteCtrlWrapper();
		    virtual ~CSCDpsDiagSiteCtrlWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsDiagMemTestWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagMemTestWrapper();
		    virtual ~CSCDpsDiagMemTestWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiagContinuityWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiagContinuityWrapper();
		    virtual ~CSCDpsCpDiagContinuityWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiagIddqWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiagIddqWrapper();
		    virtual ~CSCDpsCpDiagIddqWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiag2AWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiag2AWrapper();
		    virtual ~CSCDpsCpDiag2AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
        #if 0 // SPR 128327
	    class CSCDpsCpDiag2ALoopWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiag2ALoopWrapper();
		    virtual ~CSCDpsCpDiag2ALoopWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiag2ALoopHiWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiag2ALoopHiWrapper();
		    virtual ~CSCDpsCpDiag2ALoopHiWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
        #endif
	    class CSCDpsCpDiagGangMode4AWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiagGangMode4AWrapper();
		    virtual ~CSCDpsCpDiagGangMode4AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiagGangMode8AWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiagGangMode8AWrapper();
		    virtual ~CSCDpsCpDiagGangMode8AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiagGangMode16AWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiagGangMode16AWrapper();
		    virtual ~CSCDpsCpDiagGangMode16AWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
        #if 0 // SPR 128327
	    class CSCDpsCpDiag32ALoopMaxWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiag32ALoopMaxWrapper();
		    virtual ~CSCDpsCpDiag32ALoopMaxWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiag32ALoopWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiag32ALoopWrapper();
		    virtual ~CSCDpsCpDiag32ALoopWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
			
	    class CSCDpsCpDiagTrWrapper: public CTaskBase
		{
		public:
		    CSCDpsCpDiagTrWrapper();
		    virtual ~CSCDpsCpDiagTrWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};

        #endif
           class CSCDpsDutIoTestWrapper: public CTaskBase
		{
		public:
		    CSCDpsDutIoTestWrapper();
		    virtual ~CSCDpsDutIoTestWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDpsDiagCleanUpWrapper: public CTaskBase
		{
		public:
		    CSCDpsDiagCleanUpWrapper();
		    virtual ~CSCDpsDiagCleanUpWrapper();
		    virtual void registerTask();
		    virtual int runTask();
		};
	
	// SPR#142798,added June 10, 2012:
	// Store calibration data to a file 	
	  class	CSCCalEEPRomStoreWrapper: public CTaskBase
		{
		public:
				CSCCalEEPRomStoreWrapper();
				virtual ~CSCCalEEPRomStoreWrapper();
				virtual void registerTask();
				virtual int  runTask();
		};

		//SPR#142798 added June 10, 2012: 
		//Restore calibration data from a file
	   class CSCCalEEPRomRestoreWrapper: public CTaskBase
		{
		public:
				CSCCalEEPRomRestoreWrapper();
				virtual ~CSCCalEEPRomRestoreWrapper();
				virtual void registerTask();
				virtual int  runTask();
		};
		
	} // namespace Dps16
    } // namespace Diag
} // namespace CSC

#endif   //   _TASK_DPS16_DIAG_H
