/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/


/*------------------------------------------------------------------------------
 *
 * FILE   
 *     taskDibuCal.cpp
 *
 *
 * ABSTRACT
 *
 *     This file contains the wrapper classes for the Diamond diags.
 *
 *
 *
 * NOTES:
 *   
 *
 * REVISION HISTORY
 *------------------------------------------------------------------------------
 * INCLUDES
 */
#include <iostream>
#include <string>
#include <sstream>

#include "taskDibuCal.h"
#include "TestIDRegistryDibu.h"

#include "CSCDibuDiagVerify.h"
#include <vector>
#include "CSCDibuDiagBpmVerify.h"

using namespace std;
using namespace CSC::Diag;
using namespace CSC::Diag::Dibu;

/******************************************************************************
 *    CSCDibuDiagVerifyBackPlanePowerSupply
 *****************************************************************************/

CSCDibuDiagVerifyBackPlanePowerSupply::CSCDibuDiagVerifyBackPlanePowerSupply() { }
CSCDibuDiagVerifyBackPlanePowerSupply::~CSCDibuDiagVerifyBackPlanePowerSupply() { }

void CSCDibuDiagVerifyBackPlanePowerSupply::registerTask()
{
#	if (0)
    Register("Verify Back Plane PowerSupplies",   // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify the operation of the dibu back plane power supplies.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagVerifyBackPlanePowerSupply::runTask()
{
    int taskResult = keTR_ABORTED;

   // Get Slot of the board being tested
   int iSlot;
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify Back Plane Power Supplies"); 

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagVerify *dibuVerify = 0;


   		try  {

       		dibuVerify = new CSC::Diag::Dibu::CSCDibuDiagVerify(iSlot, this);

       		dibuVerify->setTestToRun ( testBPPowerSupply ) ;

       		taskResult  = dibuVerify->runTest();

   		}  // try
   		catch (CSCErrorException  &e)  {
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
       		cerr << e.what() << endl;
   		}
   		if (dibuVerify != 0) delete dibuVerify;
	}


    return(taskResult);
}

/******************************************************************************
 *     CSCDibuDiagVerifyCalRelay
 *****************************************************************************/

CSCDibuDiagVerifyCalRelay::CSCDibuDiagVerifyCalRelay() { }
CSCDibuDiagVerifyCalRelay::~CSCDibuDiagVerifyCalRelay() { }

void CSCDibuDiagVerifyCalRelay::registerTask()
{
#	if (0)
    Register("Verify the Cal Relay",       // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify the DIBU cal bus relay is controllable. The test will open and close the relay and verify its status.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagVerifyCalRelay::runTask()
{
    int taskResult = keTR_ABORTED;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify the Cal Relay");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagVerify *dibuVerify = 0;

   		try  {

       		dibuVerify = new CSC::Diag::Dibu::CSCDibuDiagVerify(iSlot, this);

       		dibuVerify->setTestToRun ( testCalRelay ) ;

       		taskResult = dibuVerify->runTest();

   		}  // try
   		catch (CSCErrorException  &e)  {
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
       		cerr << e.what() << endl;
   		}

   		if (dibuVerify != 0) delete dibuVerify;
	}

   return(taskResult);
}

/******************************************************************************
 *   CSCDibuDiagVerifyPowerSupply
 *****************************************************************************/

CSCDibuDiagVerifyPowerSupply::CSCDibuDiagVerifyPowerSupply() { }
CSCDibuDiagVerifyPowerSupply::~CSCDibuDiagVerifyPowerSupply() { }

void CSCDibuDiagVerifyPowerSupply::registerTask()
{
#	if (0)
    Register("Verify the Power Supplies",       // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify the DIBU power supplies, +5V, -5V, +5VRly, +12V and +24V, can be truned on and off.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagVerifyPowerSupply::runTask()
{
    int taskResult = keTR_ABORTED;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify the Power Supplies");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagVerify *dibuVerify = 0;

   		try  {

       		dibuVerify = new CSC::Diag::Dibu::CSCDibuDiagVerify(iSlot, this);

       		dibuVerify->setTestToRun ( testUserPowerSupply ) ;

       		taskResult = dibuVerify->runTest();

   		}  // try
   		catch (CSCErrorException  &e)  {
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
       		cerr << e.what() << endl;
   		}

   		if (dibuVerify != 0) delete dibuVerify;
	}

    return(taskResult);
}

/******************************************************************************
 *  CSCDibuDiagVerifyCbits
 *****************************************************************************/
CSCDibuDiagVerifyCbits::CSCDibuDiagVerifyCbits() { }
CSCDibuDiagVerifyCbits::~CSCDibuDiagVerifyCbits() { }

void CSCDibuDiagVerifyCbits::registerTask()
{
#	if (0)
    Register("Verify the Cbits",       // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Exercise 64 DIBU Cbits to verify they are controllable.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagVerifyCbits::runTask()
{
    int taskResult = keTR_ABORTED;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify the Cbits");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagVerify *dibuVerify = 0;

   		try  {

       		dibuVerify = new CSC::Diag::Dibu::CSCDibuDiagVerify(iSlot, this);

       		dibuVerify->setTestToRun ( testCbits ) ;

       		taskResult = dibuVerify->runTest();

   		}  // try
   		catch (CSCErrorException  &e)  {
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
      	 	cerr << e.what() << endl;
   		}

   		if (dibuVerify != 0) delete dibuVerify;
	}

    return(taskResult);
}

/******************************************************************************
 *  CSCDibuDiagBpmVersionInfo
 *****************************************************************************/
CSCDibuDiagBpmVerifyVersionInfo::CSCDibuDiagBpmVerifyVersionInfo() { }
CSCDibuDiagBpmVerifyVersionInfo::~CSCDibuDiagBpmVerifyVersionInfo() { }

void CSCDibuDiagBpmVerifyVersionInfo::registerTask()
{
#	if (0)
    Register("Display BPM Version",   // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Display the Back Plane Mezzaine Version.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagBpmVerifyVersionInfo::runTask()
{
    int taskResult = keTR_ABORTED;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Display BPM Version");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagBpmVerify *dibuBpmVerify = 0;

   		try  {

       		dibuBpmVerify = new CSC::Diag::Dibu::CSCDibuDiagBpmVerify(iSlot, this);

       		dibuBpmVerify->setTestToRun ( testVersionInfo ) ;

       		taskResult = dibuBpmVerify->runTest();

   		}  // try
   		catch (CSCErrorException  &e)  {
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
       		cerr << e.what() << endl;
   		}

   		delete dibuBpmVerify;
	}

   return(taskResult);
}

/******************************************************************************
 *  CSCDibuDiagBpmVerifyFailMask
 *****************************************************************************/
CSCDibuDiagBpmVerifyFailMask::CSCDibuDiagBpmVerifyFailMask() { }
CSCDibuDiagBpmVerifyFailMask::~CSCDibuDiagBpmVerifyFailMask() { }

void CSCDibuDiagBpmVerifyFailMask::registerTask()
{
#	if (0)
    Register("Verify BPM Fail Mask",  // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify the back plane mezzanine fail mask setup.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagBpmVerifyFailMask::runTask()
{
    int taskResult = keTR_NONE;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify BPM Fail Mask");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagBpmVerify *dibuBpmVerify = 0;

   		try  {

       		dibuBpmVerify = new CSC::Diag::Dibu::CSCDibuDiagBpmVerify(iSlot, this);

       		dibuBpmVerify->setTestToRun ( testFailMask ) ;

       		taskResult = dibuBpmVerify->runTest();
       
   		}  // try
   		catch (CSCErrorException  &e)  {
       		taskResult = keTR_ABORTED;
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
       		taskResult = keTR_ABORTED;
       		cerr << e.what() << endl;
   		}

   		delete dibuBpmVerify;
	}

    return(taskResult);
}

/******************************************************************************
 *  CSCDibuDiagBpmVerifyFailGroup
 *****************************************************************************/
CSCDibuDiagBpmVerifyFailGroup::CSCDibuDiagBpmVerifyFailGroup() { }
CSCDibuDiagBpmVerifyFailGroup::~CSCDibuDiagBpmVerifyFailGroup() { }

void CSCDibuDiagBpmVerifyFailGroup::registerTask()
{
#if (0)
    Register("Verify BPM Fail Group",  // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify the back plane mezzanine fail group setup.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagBpmVerifyFailGroup::runTask()
{
    int taskResult = keTR_NONE;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify BPM Fail Group");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

   		CSCDibuDiagBpmVerify *dibuBpmVerify = 0;

   		try  {

       		dibuBpmVerify = new CSC::Diag::Dibu::CSCDibuDiagBpmVerify(iSlot, this);

       		dibuBpmVerify->setTestToRun ( testFailGroup ) ;

       		taskResult = dibuBpmVerify->runTest();

   		}  // try
   		catch (CSCErrorException  &e)  {
       		taskResult = keTR_ABORTED;
       		cerr << e.getMessage().c_str();
       		cerr << e.getInternalMessage().c_str();
   		}
   		catch (exception  &e)  {
       		taskResult = keTR_ABORTED;
       		cerr << e.what() << endl;
   		}

   		delete dibuBpmVerify;
	}

    return(taskResult);
}

/******************************************************************************
 *  CSCDibuDiagVerifyTrigger
 *****************************************************************************/
CSCDibuDiagVerifyTrigger::CSCDibuDiagVerifyTrigger() { }
CSCDibuDiagVerifyTrigger::~CSCDibuDiagVerifyTrigger() { }

void CSCDibuDiagVerifyTrigger::registerTask()
{
#	if (0)
    Register("Verify Event Triggering",    // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify all the event Trigger lines among all the DIBU cards within the current bucket. If there is only one DIBU card within the bucket, the test will test the event lines out of the DIBU and loop back to itself.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagVerifyTrigger::runTask()
{
    int taskResult = keTR_NONE;

   // Get Slot of the board being tested
   int iSlot;

   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistryDibu);
   m_dlog->DLogTestTitle("Verify Event Triggering");

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

    	CSCDibuDiagVerify *dibuVerify = 0;

   		try  {

			dibuVerify = new CSC::Diag::Dibu::CSCDibuDiagVerify(iSlot, this);

			if ( dibuVerify->canRunTriggerTest ( iSlot ) ) {

	    		dibuVerify->setTestToRun ( testTriggering ) ;

	    		taskResult = dibuVerify->runTest();
			}

    	}  // try
    	catch (CSCErrorException  &e)  {
			taskResult = keTR_ABORTED;
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
    	}
    	catch (exception  &e)  {
			taskResult = keTR_ABORTED;
			cerr << e.what() << endl;
    	}

    	if (dibuVerify != 0) delete dibuVerify;
	}

    return(taskResult);
}


/******************************************************************************
 *  CSCDibuDiagInterBucketTrigger
 *****************************************************************************/
CSCDibuDiagInterBucketTrigger::CSCDibuDiagInterBucketTrigger() { }
CSCDibuDiagInterBucketTrigger::~CSCDibuDiagInterBucketTrigger() { }

void CSCDibuDiagInterBucketTrigger::registerTask()
{
#	if (0)
    Register("Verify THMB-BPM Trigger Lines", // task name
	     keTSKTYPE_VERIFICATION,            // task type
	     "SN0000",                          // task serial #
	     "REV001",                          // task revision # 
	     // description:
	     "The first half of the test is used to test event line cables between THMB and BPM. If the fail happens, check the event cable is connected properly. The second half of the test is used to test the circuitries related to event lines between THMB and each BPM."); 

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif
}

int CSCDibuDiagInterBucketTrigger::runTask()
{
    int taskResult = keTR_NONE;

   // Get Slot of the board being tested
   int iSlot(0);


    CSCDibuDiagVerify *dibuVerify = 0;

    if(!GetTargetLocation(&iSlot) ) {
       // React on missing slot information (theoretically, this cannot happen)
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }

   try  {

	dibuVerify = new CSC::Diag::Dibu::CSCDibuDiagVerify(iSlot, this);

	if ( dibuVerify->canRunTriggerTest ( iSlot ) ) {

	    dibuVerify->setTestToRun ( testInterBucketEvents ) ;

	    taskResult = dibuVerify->runTest();
	}

    }  // try
    catch (CSCErrorException  &e)  {
	taskResult = keTR_ABORTED;
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    }
    catch (exception  &e)  {
	taskResult = keTR_ABORTED;
	cerr << e.what() << endl;
    }

    delete dibuVerify;

    return(taskResult);
}

CSCDibuDiagCleanup::CSCDibuDiagCleanup() { }
CSCDibuDiagCleanup::~CSCDibuDiagCleanup() { }

void CSCDibuDiagCleanup::registerTask()
{
}

int CSCDibuDiagCleanup::runTask()
{
  int taskResult = keTR_NONE;

  // Get Slot of the board being tested
  int iSlot=0;
  m_dlog->useRegistry(localRegistryDibu);
  m_dlog->DLogTestTitle("Cleanup");
  int testID = 0;

  std::vector<int> vSlot;
  DiagSupportLib::GetTargetLocation(vSlot);
  for(unsigned int i=0; i<vSlot.size(); i++) {
    iSlot = vSlot[i];
    m_dlog->DLogPassMessage(iSlot, 0, testID, "Cleanup", "");
  }

  return(taskResult);
}

