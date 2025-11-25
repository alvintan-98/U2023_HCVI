
#if !defined(_TASK_DIBU_CAL_H)
#define      _TASK_DIBU_CAL_H

/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   taskDibuCal.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains wrapper class declarations for the Diamond dibu diags.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include "dcTaskBase.h"

//----------------------------------------------------------
// Dibu Cal wrappers
//

namespace CSC {
    namespace Diag { 
	namespace Dibu {

	    class CSCDibuDiagVerifyBackPlanePowerSupply: public CTaskBase
		{
		public:
		    CSCDibuDiagVerifyBackPlanePowerSupply();
		    virtual ~CSCDibuDiagVerifyBackPlanePowerSupply();
		    virtual void registerTask();
		    virtual int runTask();
		};


	    class CSCDibuDiagVerifyCalRelay: public CTaskBase
		{
		public:
		    CSCDibuDiagVerifyCalRelay ();
		    virtual ~CSCDibuDiagVerifyCalRelay ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDibuDiagVerifyPowerSupply: public CTaskBase
		{
		public:
		    CSCDibuDiagVerifyPowerSupply ();
		    virtual ~CSCDibuDiagVerifyPowerSupply  ();
		    virtual void registerTask();
		    virtual int runTask();
		};


	    class CSCDibuDiagVerifyCbits: public CTaskBase
		{
		public:
		    CSCDibuDiagVerifyCbits ();
		    virtual ~CSCDibuDiagVerifyCbits  ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDibuDiagBpmVerifyVersionInfo : public CTaskBase
		{
		public:
		    CSCDibuDiagBpmVerifyVersionInfo ();
		    virtual ~CSCDibuDiagBpmVerifyVersionInfo ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDibuDiagBpmVerifyFailMask: public CTaskBase
		{
		public:
		    CSCDibuDiagBpmVerifyFailMask ();
		    virtual ~CSCDibuDiagBpmVerifyFailMask ();
		    virtual void registerTask();
		    virtual int runTask();
		};


	    class CSCDibuDiagBpmVerifyFailGroup : public CTaskBase
		{
		public:
		    CSCDibuDiagBpmVerifyFailGroup ();
		    virtual ~CSCDibuDiagBpmVerifyFailGroup ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDibuDiagVerifyTrigger : public CTaskBase
		{
		public:
		    CSCDibuDiagVerifyTrigger ();
		    virtual ~CSCDibuDiagVerifyTrigger ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDibuDiagInterBucketTrigger : public CTaskBase
		{
		public:
		    CSCDibuDiagInterBucketTrigger ();
		    virtual ~CSCDibuDiagInterBucketTrigger ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	    class CSCDibuDiagCleanup : public CTaskBase
		{
		public:
		    CSCDibuDiagCleanup ();
		    virtual ~CSCDibuDiagCleanup ();
		    virtual void registerTask();
		    virtual int runTask();
		};

	} // name space Dps
    } // name space Diag
} // namespace CSC


#endif   //   _TASK_DIBU_CAL_H
