/*******************************************************************************
*             Copyright(C) 2005 Credence Systems Corporation                  *
*******************************************************************************/


/*------------------------------------------------------------------------------
*
* FILE
*     taskDpin96Diag.cpp
*
*
* ABSTRACT
*
*     This file contains the wrapper classes for the Diamond diags.
*
*
* TABLE OF CONTENTS
*
*     CSCDumpDP96BoardVersionsWrapper()
*
*
* NOTES:
*
*
* REVISION HISTORY
*------------------------------------------------------------------------------
* Jun 27, 2005 B. White       -  Created
*------------------------------------------------------------------------------
* INCLUDES
*/
#include <iostream>
#include <string>
#include <sstream>

#include "taskDpin96Diag.h"

// For DumpBoardVersions
#include <vector>
#include "CSCCaldiagInit.h"
#include "CDumpDP96BoardVersions.h"

#include "CSCCheckBI.h"
#include "CDriverDisableDiag.h"
#include "CPmuClampDiag.h"
#include "CHiSpeedCmpSwitchDiag.h"
#include "manager/TesterBusIf.h"
#include "manager/InstrumentTable.h"
#include "CSCDpsDiagReadFPGA.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include "CSCRegWriteStress.h"
#include "CSCMCDramDiag.h"
#include "CSCDmaLoadingDiag.h"
#include "CSCACDiag.h"
#include "CSCACChar.h"
#include "CDMMChecker.h"
#include "CDCDrvLevelCal.h"
#include "CDCDrvLevelCalParallel.h"
#include "CDCDriverLeakageTest.h"
#include "CSCScanDiag.h"
#include "smc_chk_pg_brac.h"
#include "CICVPRAMexMemDataDiag.h"
#include "smc_chk_trg.h"
#include "CSCDacCal.h"
#include "CDcRefDriverDiag.h"
#include "CDcRefCompareDiag.h"
#include "CAdcMeasureDiag.h"
#include "CBaseRegistersDataDiag.h"
#include "CPateRegDataDiag.h"
#include "CPmuForceMeasureCurrentDiag.h"
#include "CPeTemperatureDiag.h"
#include "CPmuForceMeasureVoltageDiag.h"
#include "CPmuVForceMeasureDiag.h"
#include "CPmuHVLeakageTest.h"

#if 1
#endif

///****
#include "CDCDacCmpLevelCalParallel.h"
#include "CDCLevelFV16Cal.h"
#include "CDCPpmuCalMV.h"
#include "CDCPpmuCalFI.h"
#include "CDCPpmuCalMI.h"
#include "CDCPpmuCalMI_Comp.h"


#include "CSCVmcVecInsertDelete.h"
#include "CSCDcmFpgaMemTest.h"
#include "CSCMCDramDiagNew.h"
#include "CSCVerifyTriggerFromDibu.h"
#include "CACWideSkew.h"
#include "CSCCompareSideWideSkew.h"
#include "CSCSlot2SlotTimingCal.h"

#include "CSCScramblerFuncTest.h"
#include "CSCCreateDeskewFile.h"
#include "CSCDcmDeserDiag.h"
#include "CSCDutIoTest.h"
#include "CSCScanReflectedWave.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
#undef H
#endif

#include "TestIDRegistry_chk.h"

using namespace std;
using namespace CSC::Diag::Dpin96;
using namespace CSC::Diag::Dibu;

static 
CSCDPIN96CardImp *newDpin96CardImp(unsigned int uiSlot)
{
	CSCDPIN96CardImp *dpin96 = 0;
	CSCTHConfigMap::SlotConfigMap slotConfigMap(CSCTHConfigMap::getInstance()->getConfigMapBySlot(uiSlot));
	if (slotConfigMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
		dpin96 = new CSCDPIN96CardImp(slotConfigMap.get_m_instInfoPtr(), uiSlot, "");
	}

	// Caller must delete the CSCDPIN96CardImp when finished.
	return dpin96;
}


/******************************************************************************
*    Utility functions
*****************************************************************************/

static void invalidateCache(unsigned int iSlot)
{
	// Clear / invalidate the page register cache after running another DMD
	// process.
	CSCMessageDriverInterface  *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
	//Core::InstrumentInfo const * instInfo = pMsgDrvIF->getInstInfoObj(iSlot);
	//instInfo->invalidateCache();
}

/******************************************************************************
*    Public wrapper functions
*****************************************************************************/
void CSCDcComparatorPretestWrapper::registerTask()
{
    // Register("DC Comparator Pre-test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Check the ability of the VOL, VOH, VOLP, and VOHP comparators to toggle their output.");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
	
    // This task does not call ReportMsrmntResult().
    //DisableFlowControl();
}

int CSCDcComparatorPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;

	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Comparator Pre-test";
	m_dlog->DLogTestTitle(taskName);
	
	for(unsigned int i = 0; i< vSlot.size(); ++i )
	{
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCDacCmpLevelCalParallel *myCal =
				new CSCDCDacCmpLevelCalParallel(myDpin96, this, DIAG);
			
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
        result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
        result = keTR_ABORTED;
	}
	else
	{
        result = keTR_FAILED;
	}
	return(result);
	
}


void CSCDcDriverPretestWrapper::registerTask()
{
    // Register("DC Driver Pre-test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Check the ability of the driver to output different levels from VIL, VIH.  Currently, this test is a No-op!");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
	
    // This task does not call ReportMsrmntResult().
    //DisableFlowControl();
	
}
int CSCDcDriverPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Driver Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i < vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCDrvLevelCal *myCal = new CSCDCDrvLevelCal(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}

	return(result);
}


void CSCDcFV16PretestWrapper::registerTask()
{
    // Register("DC FV16 Pre-test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Check the ability of the PMU to force voltage through the driver path.  Currently, this test is a No-op!");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCDcFV16PretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC FV16 Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i < vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCLevelFV16Cal *myCal = new CSCDCLevelFV16Cal(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}
	return(result);
	
}


void CSCDcClampPretestWrapper::registerTask()
{
    // Register("DC Clamp Pre-test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Check the gross functionality of CLL, CLH clamp levels. ");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
	
    // This task does not call ReportMsrmntResult().
    //DisableFlowControl();
	
}
int CSCDcClampPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Clamp Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i< vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCDrvLevelCalParallel *myCal = new CSCDCDrvLevelCalParallel(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}
	return(result);
	
}


void CSCDcMVPretestWrapper::registerTask()
{
    // Register("DC Measure Voltage Pre-test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Check the gross functionality of PATE PMU Vmeas feature.  This test is currently a no-op.");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCDcMVPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Measure Voltage Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i<vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCPpmuCalMV *myCal = new CSCDCPpmuCalMV(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}
	return(result);
	
}


void CSCDcFIPretestWrapper::registerTask()
{
    // Register("DC Force Current Pre-test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Check the gross functionality of PATE PMU Force Current feature.  This test is currently a no-op.");
    // DeclareTargetType(csc::keInstrumentType_DPin96);
	
    // This task does not call ReportMsrmntResult().
	//  DisableFlowControl();
	
}
int CSCDcFIPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Force Current Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i< vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCPpmuCalFI *myCal = new CSCDCPpmuCalFI(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}
	return(result);
	
}


void CSCDcMIPretestWrapper::registerTask()
{
	//    Register("DC Measure Current Pre-test",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Check the gross functionality of PATE PMU Measure Current feature.  This test is currently a no-op.");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCDcMIPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Measure Current Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i< vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCPpmuCalMI *myCal = new CSCDCPpmuCalMI(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}
	return(result);
	
}

void CSCDcCompMIPretestWrapper::registerTask()
{
	//    Register("DC Comparator Measure Current Pre-test",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Check the gross functionality of PATE Measure Current feature via the PMU comparators.  This test is currently a no-op.");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCDcCompMIPretestWrapper::runTask()
{
	teTaskResult result;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	
	if (vSlot.empty())
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Comparator Measure Current Pre-test";
	m_dlog->DLogTestTitle(taskName);

	for(unsigned int i = 0; i< vSlot.size(); ++i)
	{
		int iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true ){
				++resultFail;
				if (myDpin96 != 0)  {
					delete myDpin96;
					myDpin96 = 0;
				}
				continue ;
			}
			
			CSCDCPpmuCalMI_Comp *myCal = new CSCDCPpmuCalMI_Comp(myDpin96, this);
			
			myCal->setTestMode(DIAG);
			bool ret = myCal->Run();
			if (ret)
			{
				++resultPass;
			}
			else
			{
				++resultFail;
			}
			
			if (myCal != 0)  {
				delete myCal;
				myCal = 0;
			}
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if (resultPass == vSlot.size())
	{
		result = keTR_PASSED;
	}
	else if (resultPass + resultFail != vSlot.size() )
	{
		result = keTR_ABORTED;
	}
	else
	{
		result = keTR_FAILED;
	}
	return(result);
	
}

void CSCDispCorValWrapper::registerTask()
{
	//    Register("DC Correction Value Statistics",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Display DC Correction Value Statistics per cal item.  Formerly known as dumpcal 's'. ");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	//    DisableFlowControl();
	
}
int CSCDispCorValWrapper::runTask()
{
	teTaskResult result1;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Correction Value Statistics";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << myNvm->disp_cor_val_statistic();
			LogMessage(1,sout);
			
			bool ret = m_dlog->DLog(
				0,
				"DC Correction Value Statistics",
				1,
				1,
				1,
				U_INT,
				" Passed",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCDispErrorsWrapper::registerTask()
{
	//    Register("DC Error Statistics",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Display DC Error / Accuracy Statistics per cal item.  Formerly known as dumpcal 'r'. ");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	//    DisableFlowControl();
	
}
int CSCDispErrorsWrapper::runTask()
{
	teTaskResult result1;
	int resultPass = 0;
	int resultFail = 0;
	
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Error Statistics";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << myNvm->disp_errors_statistic();
			LogMessage(1,sout);
			
			bool ret = m_dlog->DLog(
				0,
				"DC Error Statistics",
				1,
				1,
				1,
				U_INT,
				" Passed",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCDispOverallWrapper::registerTask()
{
	//    Register("DC Cal Overall Results",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Display DC pass/fail status per channel and per cal item for DC pre-test, calibration, and verification.  Formerly known as dumpcal 'o'. ");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	//    DisableFlowControl();
	
}
int CSCDispOverallWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	teTaskResult result1 = keTR_PASSED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Cal Overall Results";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size();++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << myNvm->disp_overal_statistic();
			LogMessage(1,sout);
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			if (result1 == keTR_PASSED)
				++resultPass;
			if (result1 == keTR_FAILED)
				++resultFail;
			
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
		m_dlog->DLog(0, "", result1,keTR_PASSED,keTR_PASSED, U_NULL, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);			   
	}
	result1 = keTR_PASSED;
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCDumpCalConstWrapper::registerTask()
{
	//    Register("Dump Cal Constants",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Display DC Cal constants in raw hex format.  Formerly known as dumpcal 'p'.");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	//    DisableFlowControl();
	
}
int CSCDumpCalConstWrapper::runTask()
{
	teTaskResult result1;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Dump Cal Constants";
	m_dlog->DLogTestTitle(taskName);
	
   	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << myNvm->dump();
			LogMessage(1,sout);
			
			bool ret = m_dlog->DLog(
				0,
				"Dump Cal Constants",
				1,
				1,
				1,
				U_INT,
				" Passed",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCDispErrorsPerChanWrapper::registerTask()
{
	//    Register("DC Cal Errors per Channel",
	//          keTSKTYPE_DIAGNOSTICS,
	//          // serial number:
	//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//          "REV000",
	//          // description:
	//          "Plot DC verify errors (residuals) for the specified channel(s).  Formerly known as dumpcal 'l' 'mod slot ch' .");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	//    DisableFlowControl();
	
}
int CSCDispErrorsPerChanWrapper::runTask()
{
	teTaskResult result1;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Cal Errors per Channel";
	m_dlog->DLogTestTitle(taskName);

  	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			UpdateCharParams();
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << myNvm->disp_errorsPerCh(m_iChan);
			LogMessage(1,sout);
			
			bool ret = m_dlog->DLog(
				0,
				"DC Cal Errors per Channel",
				1,
				1,
				1,
				U_INT,
				" Passed",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCDispErrorsPerChanWrapper::UpdateCharParams()
{
	if( !DiagSupportLib::GetCharParameter( "CHANNEL_UNDER_TEST", m_iChan ) )
		m_iChan = 0;
}

void CSCDispErrorsPerCalWrapper::registerTask()
{
    //Register("DC Cal Errors per Cal Item",
    //      keTSKTYPE_DIAGNOSTICS,
    //      // serial number:
    //      ((std::string(__FILE__) + std::string(__func__)).c_str()),
    //      "REV000",
    //      // description:
    //      "Plot DC verify errors (residuals) for a single specified cal item (e.g. Vih or Vil), showing detailed data per channel.  Cal item must be specified as an integer; see enum TCalItem in DPIN96CalDefs.h.  Formerly known as dumpcal 'k' 'mod slot item' .");
    //DeclareTargetType(csc::keInstrumentType_DPin96);
    //DisableFlowControl();
	
}
int CSCDispErrorsPerCalWrapper::runTask()
{
	teTaskResult result1;
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Cal Errors per Cal Item";
	m_dlog->DLogTestTitle(taskName);

  	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			UpdateCharParams();
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << 	
				myNvm->disp_errorsPerCal(static_cast<TCalItem>((int)m_iCalItem));
			LogMessage(1,sout);
			
			bool ret =  m_dlog->DLog(
				0,
				"DC Cal Errors per Cal Item",
				1,
				1,
				1,
				U_INT,
				" Passed",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCDispErrorsPerCalWrapper::UpdateCharParams()
{
	if( !DiagSupportLib::GetCharParameter( "DUMP_CAL_ITEM", m_iCalItem ) )
		m_iCalItem = 0;
}

void CSCDispLimitsWrapper::registerTask()
{
    //Register("DC Cal Errors Summary",
    //      keTSKTYPE_DIAGNOSTICS,
    //      // serial number:
    //      ((std::string(__FILE__) + std::string(__func__)).c_str()),
    //      "REV000",
    //      // description:
    //      "Plot DC verify errors (residuals) for each cal item, showing min/max spread for all channels.  Formerly known as dumpcal 'l' 'mod slot' .");
    //DeclareTargetType(csc::keInstrumentType_DPin96);
    //DisableFlowControl();
	
}
int CSCDispLimitsWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	teTaskResult result1 =keTR_PASSED ;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Cal Errors Summary";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size();++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(iSlot);
			CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
			
			stringstream sout; sout << myNvm->disp_limits();
			LogMessage(1,sout);
			
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			
			if (result1 == keTR_PASSED)
				++resultPass;
			if (result1 == keTR_FAILED)
				++resultFail;
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
		m_dlog->DLog(0, "", result1,keTR_PASSED,keTR_PASSED, U_NULL, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);			   
		
	}
	result1 = keTR_PASSED;
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCDacCalWrapper::registerTask()
{
    Register("DC Gain/Offset DAC Cal",
			 keTSKTYPE_DIAGNOSTICS,
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "Gain/Offset DAC Calibration.");
    DeclareTargetType(csc::keInstrumentType_DPin96);
    DisableFlowControl();
	
}

int CSCDacCalWrapper::runTask()
{
	
	int          ret = false;
	teTaskResult result1;
	int resultPass = 0;
	int resultFail = 0;
	
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Gain/Offset DAC Cal";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			CSCDacCal   *myDiag =
				new CSCDacCal( iSlot, this );
			
			ret = myDiag->DacCalRunCalibration();
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}



//
// Task Class:CSCDumpDP96BoardVersionsWrapper
//
CSCDumpDP96BoardVersionsWrapper::CSCDumpDP96BoardVersionsWrapper() {}

CSCDumpDP96BoardVersionsWrapper::~CSCDumpDP96BoardVersionsWrapper() {}

void CSCDumpDP96BoardVersionsWrapper ::registerTask()
{
	// Register("Dump Board Versions",    // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00003",
	// "REV012",                   // task revision #
	// // description:
	// "Display version info for selected DPIN96 boards.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCDumpDP96BoardVersionsWrapper::runTask()
{
    int result = keTR_FAILED;    
	int resultPass = 0;
	int resultFail = 0;
	
	
    string config = "DUMMY" ;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Dump Board Versions";
	m_dlog->DLogTestTitle(taskName);

  	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];	
		DiagSupportLib::SetSlotNumber(iSlot);

		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try  {
			CSCDumpDP96BoardVersions *p_Info =
				new CSCDumpDP96BoardVersions(config, sSlot, this);
			
			bool ret = m_dlog->DLog(
				0,
				"Dump Board Versions",
				p_Info->runTest(),
				CSC::Diag::keCalDiagPass,
				CSC::Diag::keCalDiagPass,
				U_INT,
				"",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);
			if (ret)
				++resultPass;
			else
				++resultFail;
			
			
			delete p_Info;
			
			
			
		}  // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}





CSCCaldiagInitWrapper::CSCCaldiagInitWrapper() {}

CSCCaldiagInitWrapper::~CSCCaldiagInitWrapper() {}

void CSCCaldiagInitWrapper::registerTask()
{
	// Register("Caldiag Init",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00002",
	// "REV012",                 // task revision #
	// // description:
	// "Init / reset the DPIN96 board for cal & diags.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCCaldiagInitWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Caldiag Init";
	m_dlog->DLogTestTitle(taskName);

   	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try  {
			int r = 0  ;
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			if ( myDpin96->getNvm()->isAcCalTypeLegacyCommonNode() == true )
				r = 1 ;
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			CSCCaldiagInit   *myDiag = new CSCCaldiagInit( );
			//m_dlog->DLogTestMessage(1,"Init board");
			
			r |= myDiag->init_one_board(iSlot);
			bool ret = m_dlog->DLog(
				0,
				"Caldiag Init",
				r,
				0,
				0,
				U_INT,
				"",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT
					);
			//m_dlog->DLogTestMessage(1,"Board init.-ed");
			delete myDiag;
			if (ret)
				++resultPass;
			else
				++resultFail;
			
		}  // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


CSCDriverRefDiagWrapper::CSCDriverRefDiagWrapper() {}
CSCDriverRefDiagWrapper::~CSCDriverRefDiagWrapper() {}

void CSCDriverRefDiagWrapper::registerTask()
{
	// Register("Driver Reference Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00004",
	// "REV000",                 // task revision #
	// // description:
	// "This Diag walks voltages thru the Driver reference DACs while measuring the results with the ADC.  The Driver and Comparators reference has been separated because the setups are different.  The point of measuement is the monitor bus which is internal to the PATE.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCDriverRefDiagWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result = keTR_FAILED;
	string sConfig = "DUMMY_CONFIG";
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Driver Reference Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try  {
			CSCDcRefDriverDiag *myDiag = new CSCDcRefDriverDiag(sSlot, this);
			
			int r = myDiag->runTest();
			delete myDiag;
			
			if (r == CSC::Diag::keCalDiagPass)  {
				++resultPass;
			}
			else  {
				++resultFail;
			}
			
		}  // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
    if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


CSCCompareRefDiagWrapper::CSCCompareRefDiagWrapper() {}
CSCCompareRefDiagWrapper::~CSCCompareRefDiagWrapper() {}

void CSCCompareRefDiagWrapper::registerTask()
{
	// Register("Comparator Reference Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00005",
	// "REV000",                 // task revision #
	// // description:
	// "This Diag walks voltages thu the Comparator reference DACs while measuring the results with the ADC. The Driver and Comparators reference has been separated because the setups are different. The point of measuement is the monitor bus which is internal to the PATE.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCCompareRefDiagWrapper::runTask()
{
	int result = keTR_FAILED;
	int resultPass = 0;
	int resultFail = 0;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Comparator Reference Test";
	m_dlog->DLogTestTitle(taskName);

   	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCDcRefCompareDiag *myDiag = new CSCDcRefCompareDiag(sSlot, this);
			
			int r = myDiag->runTest();
			delete myDiag;
			if (r == CSC::Diag::keCalDiagPass)  {
				++resultPass;
			}
			else  {
				++resultFail;
			}
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCAdcDiagWrapper::registerTask()
{
	// Register("ADC Test Unabridged",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "This Diag takes an ADC measurement for each of the central DPIN96 power supplies, thus testing the health of the supplies, and the ADC itself.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCAdcDiagWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "ADC Test Unabridged";
	m_dlog->DLogTestTitle(taskName);

   	for (int i = 0; i < vSlot.size(); ++ i) {

		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			CSCAdcMeasureDiag   *myDiag = new CSCAdcMeasureDiag(
				iSlot, this );
			
			int r = myDiag->runTest();
			delete myDiag;
			
			if (r == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCAdcDiagAbridgedWrapper::registerTask()
{
	// Register("ADC Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "This Diag takes an ADC measurement for each of the central DPIN96 power supplies, thus testing the health of the supplies, and the ADC itself.  This version of the diag does not include the 10.5V supply.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}
int CSCAdcDiagAbridgedWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "ADC Test";
	m_dlog->DLogTestTitle(taskName);

   	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCAdcMeasureDiag   *myDiag = new CSCAdcMeasureDiag(
				iSlot, this );
			
			int r = myDiag->runAbridgedTest();
			delete myDiag;
			
      		if (r == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCBaseRegTestWrapper::registerTask()
{
	// Register("Base Register Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00007",
	// "REV000",                 // task revision #
	// // description:
	// "This test writes diagnostic patterns out to selected DPIN96 central registers, and reads them back to verify data and address integrity.  All registers are written before readback commences.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCBaseRegTestWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Base Register Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCBaseRegistersDataDiag   *myDiag = new CSCBaseRegistersDataDiag(
				iSlot, this );
			
			int r = myDiag->runTest();
			delete myDiag;
			
			
			if (r == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCRegWriteStressWrapper::registerTask()
{
}

int CSCRegWriteStressWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Register Write Stress Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCRegWriteStress   *myDiag = new CSCRegWriteStress(
				iSlot, this );
			
			int r = myDiag->runTest();
			delete myDiag;
			
			
			if (r == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCPateRegTestWrapper::registerTask()
{
	// Register("PATE Register Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00008",
	// "REV000",                 // task revision #
	// // description:
	// "This diag contains specific register device testing for the PlanetATE Pin Electronics chip.  All registers are written before readback commences.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCPateRegTestWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "PATE Register Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCPateRegDataDiag   *myDiag = new CSCPateRegDataDiag(
				iSlot, this );
			
			int r = myDiag->runTest();
			delete myDiag;
			
			if (r == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCPmuFIMIWrapper::registerTask()
{
	// Register("PMU FI/MI Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00009",
	// "REV000",                 // task revision #
	// // description:
	// "Each PATE PPMU is checked for it ability to  FORCE CURRENT, and MEASURE CURRENT.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCPmuFIMIWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "PMU FI-MI Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCPmuForceMeasureCurrentDiag   *myDiag =
				new CSCPmuForceMeasureCurrentDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
#if 0
			// The diagnostic implementation has been updated to return
			// the "proper" return codes for SPE controller rev 2, so no
			// re-mapping is required.
			if (r == CSC::Diag::keCalDiagPass)  {
				result = keTR_PASSED;
			}
			else  {
				result = keTR_FAILED;
			}
#endif
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCPmuFVMVWrapper::registerTask()
{
	// Register("PMU FV/MV Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// // serial #
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "This diagnostic forces several voltages from the Venus PMU, and measures the voltage using the central ADC.  Voltages are connected to the ADC using the Venus Ext-Force switch and the DPIN96 PMUF bus.  The diagnostic loops through all 96 channels, connecting one channel at a time to the ADC.\n\n The diagnostic also conducts a 'measure voltage' test, where it connects each Venus' internal MV sense voltage to the central ADC via the MON output buffer and the DPIN96 PMUM bus.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCPmuFVMVWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "PMU FV-MV Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCPmuForceMeasureVoltageDiag   *myDiag =
				new CSCPmuForceMeasureVoltageDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
#if 0
			// The diagnostic implementation has been updated to return
			// the "proper" return codes for SPE controller rev 2, so no
			// re-mapping is required.
			if (r == CSC::Diag::keCalDiagPass)  {
				result = keTR_PASSED;
			}
			else  {
				result = keTR_FAILED;
			}
#endif
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCCheckBIWrapper::registerTask()
{
	// Register("BI Health Check",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00011",
	// "REV000",                 // task revision #
	// // description:
	// "Do BI Register read/write, and display temp/power alarm flags.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCCheckBIWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "BI Health Check";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			// Obtain the device driver ptr for this instrument.
			CSCTHConfigMap::SlotConfigMap slotConfigMap(CSCTHConfigMap::getInstance()->getConfigMapBySlot(iSlot));
			if (slotConfigMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
			CSCCheckBI myDiag(this);
			int r = myDiag.runTask(iSlot, slotConfigMap.get_m_instInfoPtr());
			if (r == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			}
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCPeTempWrapper::registerTask()
{
	// Register("PATE PE Temperature Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// "SN00012",
	// "REV000",                 // task revision #
	// // description:
	// "Display the junction temperature from each PATE Pin Electronics device.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCPeTempWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	int iSlot;
	// SPR 129711:  Slot iteration has changed for Unison, and that forces core
	// SW to change the API for GetTargetLocation().  Therefore, code changes
	// are necessary for each wrapper function.  TODO:  Is there a way to hide
	// all of this in the DMD diags dispatcher?
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation (vSlot);
	if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "PATE PE Temperature Test";
	m_dlog->DLogTestTitle(taskName);
	
	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCPeTemperatureDiag   *myDiag =
				new CSCPeTemperatureDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}
void CSCDriverDisableWrapper::registerTask()
{
	// Register("Driver Disable Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00013",
	// "REV000",
	// // description:
	// "Connect PMU bus FH to ADC input\nFor each selected channel {\n Set IRange=32mA\n Disable VClamp\n Disable PMU force\n set \"tight\" loop (but this has no effect)\n Close appropriate PMU bank relay\n Set driver to use CPU-specified data (not vector data)\n Close \"SV\" and PMU Ext-Force switches\n Connect 4K res to cal bus\n Enable driver (via CPU) and force Hi\n Set driver VIH level to 5.0V\n Take ADC reading, expect value=5.0V\n Datalog result\n Disable driver (via CPU)\n Wait 200 usec\n Take ADC reading, expect value=0.0V\n Datalog result\n Open PMU ext Force & Sense switches\n}\nIssue reset command to hardware.\n");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCDriverDisableWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Driver Disable Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCDriverDisableDiag   *myDiag =
				new CSCDriverDisableDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCPmuClampWrapper::registerTask()
{
	// Register("PMU Clamp Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00014",
	// "REV000",
	// // description:
	// "This diagnostic will verify the functionality of the PMU Clamps.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCPmuClampWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "PMU Clamp Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCPmuClampDiag   *myDiag =
				new CSCPmuClampDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCHiSpeedCmpWrapper::registerTask()
{
	// Register("Hi Speed Comparator Switch Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00015",
	// "REV000",
	// // description:
	// "This diaglet will verify the high speed comparators are able to toggle from one state to another.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCHiSpeedCmpWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Hi Speed Comparator Switch Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCHiSpeedCmpSwitchDiag   *myDiag =
				new CSCHiSpeedCmpSwitchDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCMcDramWrapper::registerTask()
{
	// Register("MC DRAM R/W Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Write test patterns to DRAM at all locations (up to NUM_VECTORS_STATIC), then read them back.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDramWrapper::runTask()
{
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	CSC::Diag::teDiagResult result2 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	int resultPass = 0;
	int resultFail = 0;
	
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC DRAM R-W Test";
	m_dlog->DLogTestTitle(taskName);
	
	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			
			result1 = myDiag->dram_low_level_test(MCFPGA0, 0);
			result2 = myDiag->dram_low_level_test(MCFPGA1, 1);
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			if ((result1 == CSC::Diag::keCalDiagPass) &&
				(result2 == CSC::Diag::keCalDiagPass))
				++resultPass;
			else
				++resultFail;
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCMcDramWalk1Wrapper::registerTask()
{
	// Register("MC DRAM Walk-1 Addr Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Write test patterns to DRAM at 2**n address boundaries, then read them back.  Tests the first 16M vector depth of DRAM source data.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDramWalk1Wrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	CSC::Diag::teDiagResult result2 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC DRAM Walk-1 Addr Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			
			result1 = myDiag->dram_walk1_test(MCFPGA0, 0);
			result2 = myDiag->dram_walk1_test(MCFPGA1, 1);
			if ((result1 == CSC::Diag::keCalDiagPass) &&
				(result2 == CSC::Diag::keCalDiagPass))
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcDramCaptureWalk1Wrapper::registerTask()
{
	// Register("MC Capture RAM Walk-1 Addr Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Write test patterns to Capture RAM at 2**n address boundaries, then read them back.  Tests the first 16M vector depth of capture memory.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDramCaptureWalk1Wrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	CSC::Diag::teDiagResult result2 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Capture RAM Walk-1 Addr Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			
			result1 = myDiag->dram_walk1_test_capture(MCFPGA0, 0);
			result2 = myDiag->dram_walk1_test_capture(MCFPGA1, 1);
			if ((result1 == CSC::Diag::keCalDiagPass) &&
				(result2 == CSC::Diag::keCalDiagPass))
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcDramStressWrapper::registerTask()
{
	// Register("MC DRAM Stress Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00017",
	// "REV000",
	// // description:
	// "Similar to the DRAM R/W test, but this test writes patterns that cause as much voltage fluctuation on the data bus as possible.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDramStressWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	CSC::Diag::teDiagResult result2 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC DRAM Stress Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			
			result1 = myDiag->dram_stress_test(MCFPGA0, 0);
			result2 = myDiag->dram_stress_test(MCFPGA1, 1);
			if ((result1 == CSC::Diag::keCalDiagPass) &&
				(result2 == CSC::Diag::keCalDiagPass))
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcDramStressCaptureWrapper::registerTask()
{
	// Register("MC Capture Mem Stress Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Similar to the DRAM Stress test, but this test does writes and reads to the data capture DRAM (96 bits wide).");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDramStressCaptureWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	CSC::Diag::teDiagResult result2 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Capture Mem Stress Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			
			result1 = myDiag->dram_stress_test_capture(MCFPGA0, 0);
			result2 = myDiag->dram_stress_test_capture(MCFPGA1, 1);
			if ((result1 == CSC::Diag::keCalDiagPass) &&
				(result2 == CSC::Diag::keCalDiagPass))
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCMcDMALoadWrapper::registerTask()
{
	// Register("MC DMA Stream Loading Verify",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00018",
	// "REV000",
	// // description:
	// "This test is used to test parallel loading firmware. The way to verify the loading result is to inject faults to the patterns and compare the results of the vector run and the expectations. This test does not cover DMA mode");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDMALoadWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC DMA Stream Loading Verify";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCDmaLoadingDiag *myDiag = new CSCDmaLoadingDiag(iSlot, this);
			myDiag->dmaLoadingDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_basic_dma_load(MCFPGA0, brdOffset);
			
			
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			myDiag->dmaLoadingDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcDMALoadStressWrapper::registerTask()
{
	//    Register("MC DMA Stream Loading Stress Test",
	//          keTSKTYPE_DIAGNOSTICS,
	//          "SN00018",
	//          "REV000",
	//          // description:
	//          "This test is used to test parallel loading firmware in stress mode. The way to verify the loading result is to inject faults to the patterns and compare the results of the vector run and the expectations. This test does not cover DMA mode");
	//    DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcDMALoadStressWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC DMA Stream Loading Stress Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCDmaLoadingDiag *myDiag = new CSCDmaLoadingDiag(iSlot, this);
			myDiag->dmaLoadingDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_stress_dma_load(MCFPGA0, brdOffset);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->dmaLoadingDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

#if (STREAM_LOADING_TEST_ENABLE)
void CSCMcParallelLoadWrapper::registerTask()
{
	/*Register("MC Parallel Stream Loading Verify",
	keTSKTYPE_DIAGNOSTICS,
	"SN00018",
	"REV000",
	// description:
	"This test is used to test parallel loading firmware. The way to verify the loading result is to inject faults to the patterns and compare the results of the vector run and the expectations. This test does not cover DMA mode");
	DeclareTargetType(csc::keInstrumentType_DPin96);*/
	
}
int CSCMcParallelLoadWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Parallel Stream Loading Verify";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
            int testID = 0;
			result1 = myDiag->mc_basic_pattern_burst(MCFPGA0, brdOffset, true, testID, 1);
			
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCMcScanLoadWrapper::registerTask()
{
	/*Register("MC Scan Stream Loading Verify",
	keTSKTYPE_DIAGNOSTICS,
	"SN00018",
	"REV000",
	// description:
	"This test is used to test scan loading firmware that supports scan chain 16 feature. The way to verify the loading result is to inject faults to the patterns and compare the results of the vector run and the expectations. This test does not cover DMA mode");
	DeclareTargetType(csc::keInstrumentType_DPin96);*/
	
}
int CSCMcScanLoadWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Scan Stream Loading Verify";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCScanDiag   *myDiag =
				new CSCScanDiag( iSlot, this );
			myDiag->ScanDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_scan_streaming_verify(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			myDiag->ScanDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

#endif // STREAM_LOADING_TEST_ENABLE

void CSCMcPatternBurstWrapper::registerTask()
{
	// Register("MC Basic Pattern Burst",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00018",
	// "REV000",
	// // description:
	// "Runs a 'flat' vector pattern with no loops/rpts, at a user-specified period and vector depth.  Fail vectors are planted at algorithmic intervals.  Checks History RAM, omni fail counter, and LFSR for correct execution.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcPatternBurstWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Basic Pattern Burst";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			std::shared_ptr<CSCMCDramDiag>   myDiag (new CSCMCDramDiag( iSlot, this ));
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
            int testID = 0;
			result1 = myDiag->mc_basic_pattern_burst(MCFPGA0, brdOffset, true, testID, 1);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}



void CSCCeTestWrapper::registerTask()
{
	Register("CE Long Pattern Test",
			 keTSKTYPE_DIAGNOSTICS,
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "Similar to MC Basic Pattern burst, but includes many repeats to make the pattern burst run longer.");
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCCeTestWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "CE Long Pattern Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_ce(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCMcBitWalkWrapper::registerTask()
{
	// Register("MC MNO bit walk test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Similar to MC Basic Pattern burst, but uses vector data (not fset) to drive, compare, and mask, on one channel at a time.  This test puts a '1' on a single bit of vector data, while holding all other channels at '0' for that vector, then walks the one across all channels.  Every vector has a single failing channel.  Checks History RAM, omni fail counter, and LFSR for correct execution.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcBitWalkWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC MNO bit walk test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_bit_walk_test(MCFPGA0, brdOffset, true);
			
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCMcRepeatWrapper::registerTask()
{
	// Register("MC Repeat Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00019",
	// "REV000",
	// // description:
	// "Runs a vector pattern with repeat-3 vectors planted at algorithmic intervals.  Repeat vectors are also fail vectors.  Checks History RAM, omni fail counter, and LFSR for correct execution.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcRepeatWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Repeat Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_repeat_test(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCMcMultRepeatWrapper::registerTask()
{
	Register("MC Multiple Repeat Test",
			 keTSKTYPE_DIAGNOSTICS,
			 "SN00020",
			 "REV000",
			 // description:
			 "Runs a vector pattern with repeat vectors planted at strategic intervals, including back-to-back repeats, various repeat counts, and repeat on the first vector.  Repeat vectors are also fail vectors.  Checks History RAM, omni fail counter, and LFSR for correct execution.");
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcMultRepeatWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Multiple Repeat Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_mult_repeat_test(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCMcProgressiveRepeatWrapper::registerTask()
{
	// Register("MC Progressive Repeat Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00021",
	// "REV000",
	// // description:
	// "Runs a vector pattern with repeats on every vector.  The repeat count starts at 0, and is incremented by 1 on each vector.  Odd-numbered vectors are also fail vectors.  Checks History RAM, omni fail counter, and LFSR for correct execution.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcProgressiveRepeatWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Progressive Repeat Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_progressive_repeat(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
		
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCMcLoopWrapper::registerTask()
{
	// Register("MC Loop Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00022",
	// "REV000",
	// // description:
	// "Loads user-specified # of vectors into DRAM, and inserts a short loop at the beginning and end of the pattern.  Fails are planted on the loop start end loop end vectors.  After the pattern burst, the diag verifies history RAM and LFSR.  No Pin Electronics involved, no external capture RAM.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcLoopWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Loop Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			std::shared_ptr<CSCMCDramDiag> myDiag(new CSCMCDramDiag( iSlot, this ));
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_loop_test(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCMcLoopBoundaryWrapper::registerTask()
{
	// Register("MC Loop Boundary Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00023",
	// "REV000",
	// // description:
	// "Loads user-specified # of vectors into DRAM, and inserts a loop of about 120 vectors at the beginning and end of the pattern.  Fails are planted on the loop start end loop end vectors.  After the pattern burst, the diag verifies history RAM and LFSR.  No Pin Electronics involved, no external capture RAM.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcLoopBoundaryWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Loop Boundary Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_loop_boundary_test(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCMcMultiPeriodWrapper::registerTask()
{
	// Register("MC / Omni Multi-Period Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00024",
	// "REV000",
	// // description:
	// "Runs the MC Basic Pattern Burst diagnostic at several stragetically selected tester period values.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcMultiPeriodWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC - Omni Multi-Period Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			result1 = myDiag->mc_period_test(MCFPGA0, brdOffset);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcExpandedPeriodBitsTestWrapper::registerTask()
{
	// Register("MC / Omni Expanded Period Bits Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Runs the MC Basic Pattern Burst diagnostic at several stragetically selected tester period values.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcExpandedPeriodBitsTestWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC - Omni Expanded Period Bits Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			result1 = myDiag->mc_period_exp_test(MCFPGA0, brdOffset);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcFailLastVecWrapper::registerTask()
{
	// Register("MC Fail on Last Vector Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Loads user-specified # of vectors into DRAM, and places force-fails on vectors at (2**n)+1 addresses, and also a fail on the last DRAM vector. No loops or repeats.  After the pattern burst, the diag verifies history RAM and LFSR.  No Pin Electronics involved, no external capture RAM.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcFailLastVecWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Fail on Last Vector Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_fail_last_vec(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcFailPerChannelWrapper::registerTask()
{
	// Register("MC Fail per Channel Diag",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Loads ~~291 vectors into DRAM with 1 or 2 fails in each vector.  The fail 'walks' across all channels as the pattern progresses.  No loops or repeats.  After the pattern burst, the diag verifies history RAM and LFSR.  No Pin Electronics involved, no external capture RAM.  The idea is to test that a fail on any single channel can be detected, and that simultaneous fails in two slices (two Omni's) can be detected.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcFailPerChannelWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Fail per Channel Diag";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_fail_per_channel(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}


void CSCMcCaptureFailWrapper::registerTask()
{
	/*Register("MC Capture Mem Functional Test",
	keTSKTYPE_DIAGNOSTICS,
	((std::string(__FILE__) + std::string(__func__)).c_str()),
	"REV000",
	// description:
	"Loads the specified # of vectors into DRAM, and runs a pattern burst.  Similar to MC Basic functional test, no loops or repeats.  However, data capture in MC deep capture RAM is enabled for failing vectors only.  Cycles stored in capture mem should match cycles stored in Omni history RAM." );
	DeclareTargetType(csc::keInstrumentType_DPin96);*/
	
}
int CSCMcCaptureFailWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Capture Mem Functional Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_fail_capture_test(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCDMMcheckWrapper::registerTask()
{
	// Register("DMM Checker",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00025",
	// "REV000",
	// // description:
	// "Checks functionality of RS-232 serial connection to DMM, and also the 4-wire cal bus.  Requires an Agilent 34401A meter and a working DPIN96 board. ");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCDMMcheckWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult  result1 = CSC::Diag::keCalDiagPass;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = DiagSupportLib::GetExternalName();
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		CSCDMMChecker    *myDiag(0);
		
		try  {
			//
			// Create diag class instance here.
           CSCTesterMode  *tmode = CSCTesterMode::getInstance();

           if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
              m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "", "Simulation mode");
              resultFail++;
              break;
           }

			CSCDPIN96CardImp *dpin96 = NULL;
			CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
			CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
			for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
				if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
					if (static_cast<unsigned int>(iSlot) == itr->second.get_m_slot()) {
						dpin96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), iSlot, "");
						myDiag = new CSCDMMChecker( dpin96, this );
					}
				}
			}
			
			if ( dpin96->getFeature()->getisGoodADC() == 0 ){
				m_dlog->DLogTestMessage(1,  "\n Invalid Part Number or FPGA Revision\n");
			}
			
			// Run the test (task) here.
			result1 = myDiag->CheckCalBus();
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			// Delete the diag class instance here.
			delete myDiag;
			delete dpin96;
			
		}
		catch (CSCErrorException  &e)  {
			myDiag->OpenCalBusFromBP();
			myDiag->resetDMM();
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			myDiag->OpenCalBusFromBP();
			myDiag->resetDMM();
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCACDiagWrapper::registerTask()
{
	// Register("AC Basic Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00026",
	// "REV000",
	// // description:
	// "Similar to MC Basic Functional test, but the PATE Pin Electronics are included in the loop, and the timing has been loosened accordingly.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCACDiagWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "AC Basic Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCACDiag   *myDiag =
				new CSCACDiag( iSlot, this );
			myDiag->ACDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->ac_pattern_burst_8K(MCFPGA0, brdOffset, true);
			
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ACDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCACCharWrapper::registerTask()
{
	// Register("AC Char Basic",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00027",
	// "REV000",
	// // description:
	// "Loads user-specified # of vectors into DRAM with fails on all vectors except 0 and the last vector.  Sets up loose timing & formats, runs pattern burst, then verifies history RAM and LFSR.  Pin Electronics ARE in the loop.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCACCharWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "AC Char Basic";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCACChar   *myDiag =
				new CSCACChar( iSlot, this );
			myDiag->ACChar_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->ac_pattern_burst_basic(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ACChar_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCVMCSequencerWrapper::registerTask()
{
	Register("VMC Sequencer Test",
			 keTSKTYPE_DIAGNOSTICS,
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "Runs a functional pattern where VMC (not URAM) controls the number of cycles run.  Tests the VMC exit opcode, and the URAM branch on DRAM not busy flag.");
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCVMCSequencerWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC Sequencer Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->vmc_sequencer_basic(MCFPGA0, brdOffset, true);
			
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCChkRegmOmniWrapper::registerTask()
{
	// Register("Omni Register/Memory Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),    //"SN00028",
	// "REV000",
	// // description:
	// "Test read/write of all Omni memories, both channel and central.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

#include "smc_chk_regm_test.h"



int CSCChkRegmOmniWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Omni Register-Memory Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		//    setDCInterface(this);
		//    setSMCInterface(this);
		
		SMCChkRegmOmni task(this);
		
		
		try {
		if ( task.Run((unsigned int)(unsigned int)iSlot) == keTR_PASSED)
			++resultPass;
		else
			++resultFail;
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	//    OmniRegmemRun((unsigned int)(unsigned int)iSlot);
	
	//    setSMCInterface(NULL);
	
	//    return keTR_FAILED;
}


void CSCChkRegmMcWrapper::registerTask()
{
	// Register("Memory Controller Register/Memory Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),    //"SN00028",
	// "REV000",
	// // description:
	// "Memory Controller Register/Memory Diagnostics.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}


int CSCChkRegmMcWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Memory Controller Register-Memory Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
		SMCChkRegmMC task(this);
		if (task.Run((unsigned int)(unsigned int)iSlot)== keTR_PASSED)
			++resultPass;
		else
			++resultFail;
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCACDoublePulseWrapper::registerTask()
{
	Register("AC Double pulse functional test",
			 keTSKTYPE_DIAGNOSTICS,
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "Double pulse functional test.");
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCACDoublePulseWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "AC Double pulse functional test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCACDiag   *myDiag =
				new CSCACDiag( iSlot, this );
			myDiag->ACDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->ac_double_pulse(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ACDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCDcDriverLeakageWrapper::registerTask()
{
	// Register("DC Driver Leakage Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Measure the Driver Current Leakage after Forcing 5V with the PPMU and with PPMU disconnected.The Test uses calibrated facors and assumes that the PPMU FV and MI calibration and verify have passed");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCDcDriverLeakageWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	int result1 = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Driver Leakage Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCDCDriverLeakageTest   *myDiag =
				new CSCDCDriverLeakageTest( iSlot, this );
			
			//result = myDiag->runTest();
			// This is the external (customer)  version of the diag.  Use pass/fail
			// limits of +/- 60 nA, and don't run the differential test.
			result1 = myDiag->runTest2(50.0E-09, false);
			delete myDiag;
			if (result1 == keTR_PASSED)
				++resultPass;
			if (result1 == keTR_FAILED)
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}
void CSCDcDriverLeakageInternalWrapper::registerTask()
{
	/*Register("DC Driver Leakage Tight Test",
	keTSKTYPE_DIAGNOSTICS,
	((std::string(__FILE__) + std::string(__func__)).c_str()),
	"REV000",
	// description:
	"Similar to the DC Driver Leakage Test, but with tighter pass/fail limits.  DC Calibration is a pre-requisite.");
	DeclareTargetType(csc::keInstrumentType_DPin96);*/
	
}
int CSCDcDriverLeakageInternalWrapper::runTask()
{
	int result = keTR_FAILED;
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Driver Leakage Tight Test";
	m_dlog->DLogTestTitle(taskName);
	
	for (int i = 0; i < vSlot.size();++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		try {
			CSCDCDriverLeakageTest   *myDiag =
				new CSCDCDriverLeakageTest( iSlot, this );
			
			// This is the internal (tight)  version of the diag.  Use pass/fail
			// limits of +/- 30 nA.
			result = myDiag->runTest2(30.0E-09, true);
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			if (result == keTR_FAILED)
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCDcDriverLeakageLooseWrapper::registerTask()
{
	/*Register("Driver Leakage Loose Test",
	keTSKTYPE_DIAGNOSTICS,
	((std::string(__FILE__) + std::string(__func__)).c_str()),
	"REV000",
	// description:
	"Similar to the DC Driver Leakage Test, but with wider pass/fail limits.  DC Calibration is not required.");
	DeclareTargetType(csc::keInstrumentType_DPin96);*/
	
}
int CSCDcDriverLeakageLooseWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DC Driver Leakage Loose Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCDCDriverLeakageTest   *myDiag =
				new CSCDCDriverLeakageTest( iSlot, this );
			
			// This is the uncal'ed (loose)  version of the diag.  Use pass/fail
			// limits of +/- 120 nA as per Ted Clinton.  Don't run the differential test.
			result = myDiag->runTest2(500.0E-09, false);
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCPmuHVLeakageWrapper::registerTask()
{	
}

int CSCPmuHVLeakageWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "PMU High Voltage Leakage Chk";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			CSCPmuHVLeakageTest   *myDiag = new CSCPmuHVLeakageTest( iSlot, this );
			
			result = myDiag->runTest();

			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			if (result == keTR_FAILED)
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}

void CSCScanPatternWrapper::registerTask()
{
	// Register("Basic Scan Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "The channels for scan chain can be specified in file sys/dcParams.xml. If you leave the channel selection open, the system will randomly select the channels for you.\nNote: The random channel selections will keep the same within the same day. If you run SCAN diagnostics at the different day, you have to be aware you are testing the different set of channels.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCScanPatternWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Basic Scan Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCScanDiag   *myDiag =
				new CSCScanDiag( iSlot, this );
			myDiag->ScanDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->mc_basic_pattern_burst(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			myDiag->ScanDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCScanStressWrapper::registerTask()
{
	// Register("Stress Scan Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "The test runs vector between parallel vectors and scan vectors as many times as you specified, the typical case uses 2520 times. The numbers of cycle of parallele vector and scan vector have been pushed to the minimum in order to find the possible failur points. The rest of environment settings are all the same as the basic scan test, you may read the description from there.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCScanStressWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Stress Scan Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCScanDiag   *myDiag =
				new CSCScanDiag( iSlot, this );
			myDiag->ScanDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->scan_stress_burst(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ScanDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCChkPgBracSfWrapper::registerTask()
{
	Register("Conditional Branch on Synchronized Fail",
			 keTSKTYPE_DIAGNOSTICS,
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "This test verifies the conditional branch on SF (Synchronized Fail), conditional branch on no SF and branch on hold based on SF for each user enabaled channel.  It also verifies that all four edges of each channel can generate fails and the ignore fail bit works.  For each channel, generate six consecutive fails, first four fails are generated at edge T1, T2, T3 and T4, sixth fail is generated with ignore fail enabled. Loop until the fails get to next cycle logic circuitry. Do four branch on SF with TRUE condition to make sure each edge can generate fails. Do one branch on no SF with FALSE conditon (when the fifth fail arrives), do branch on SF (when the sixth ignored fail arrives) with FALSE condition, do branch on no SF with TRUE condition, branch on hold, and branch on SF with FALSE condtion to test the branch logic.  For further details, see the 'Kalos II Diagnostics Design Pattern Generator' document, PatGenDiag.pdf."
				 );
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
}


int CSCChkPgBracSfWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Conditional Branch on Synchronized Fail";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		CSCChkPgBracSf diag(this);
		
		try
		{
		if (diag.branch_sf_Run(iSlot, NULL, NULL) == keSR_PASSED)
			++resultPass;
		else
			++resultFail;
	}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCChkPgBracScfWrapper::registerTask()
{
	// Register("Conditional Branch on Present Fail",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "This test verifies for all channels the conditional branch based on present fail, branch on not present fail and branch on hold (channel 0 - 47 for Omni0).  The test involves Omni and the backplane fail signal, but not MCFGPA.  For further details, see the 'Kalos II Diagnostics Design Pattern Generator' document, PatGenDiag.pdf."
	// );
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}


int CSCChkPgBracScfWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	// extern int branch_scf_Run(unsigned int idSlot);
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Conditional Branch on Present Fail";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		CSCChkPgBracScf diag(this);
		
		try
		{
		if (diag.branch_scf_Cfg_Run(iSlot) == keSR_PASSED)
			++resultPass;
		else
			++resultFail;
	}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCICVPRAMexMemTestWrapper::registerTask()
{
	// Register("IC VPRAM exhaustive memory test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "IC VPRAM exhaustive memory test for DPIN96.  Pass 1 writes a unique pattern out to each IC VPRAM location.  Pass 2 reads back from each location, and verifies the data integrity.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCICVPRAMexMemTestWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "IC VPRAM exhaustive memory test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCICVPRAMexMemDataDiag   *myDiag = new CSCICVPRAMexMemDataDiag(
				iSlot, this );
			
			result = myDiag->runTest();
			
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCPmuVForceMeasureWrapper::registerTask()
{
	// Register("VForce on PMUF/PMUS/MON",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "PMU Vforce voltage measuring discrepancy is checked on PMUF/PMUS/MON.  Each channel's PMU is programmed to force a voltage, and the central ADC is used to measure this voltage through the Ext-Force, the Ext-Sense, and then the MON port.  The diagnostic will report a failure if any of the three measured voltages are more than TBD millivolts different than the other two.  DC calibration is not required.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCPmuVForceMeasureWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VForce on PMUF-PMUS-MON";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCPmuVForceMeasureDiag   *myDiag =
				new CSCPmuVForceMeasureDiag( iSlot, this );
			
			result = myDiag->runTest();
			delete myDiag;
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
#if 0
			// The diagnostic implementation has been updated to return
			// the "proper" return codes for SPE controller rev 2, so no
			// re-mapping is required.
			if (r == CSC::Diag::keCalDiagPass)  {
				result = keTR_PASSED;
			}
			else  {
				result = keTR_FAILED;
			}
#endif
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}}
		
		if ((resultFail + resultPass) != vSlot.size())
			return keTR_ABORTED;
		if (resultFail)
			return keTR_FAILED;
		else
			return keTR_PASSED;
		
}


void CSCSlewRateWrapper::registerTask()
{
	// Register("Slew rate test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Drives a fixed width pulse on each channel, and uses a comparator edge sweep to find the 10% and 45% points on the rising edge of this pulse.  Using simple algebra, the diag computes the rise time of the incident wave, and compares it to the specified limits.  This diag sends the driver signal out to the DUT pin and back.  The most likely cause of a failure is that the diag could not find one or more edges.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCSlewRateWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Slew rate test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCACDiag   *myDiag =
				new CSCACDiag( iSlot, this );
			myDiag->ACDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->ac_slew_rate(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ACDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCEnableDriversWrapper::registerTask()
{
	// Register("Enable Drivers",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Enable Venus Pin Electronics driver outputs, and driver 0 volts.  This is a 'safe' idle state for the device.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCEnableDriversWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	int  result1 = keTR_PASSED;
	// copied from PateDiag.h
	static const csc::UINT32  PATE_DR_MODE_0_1                    = 0xC0;
	//   static const csc::UINT32  PATE_SEL_RT_EN_1_CPU_MODE           = 0x8;
	//   static const csc::UINT32  PATE_CPU_EN_0_ENABLE                = 0xC;
	static const csc::UINT32  PATE_CPU_EN_0_DISABLE                = 0x8;
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Enable Drivers";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size();++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		try  {
			//
			// Create diag class instance here.
			//
			CSCDPIN96CardImp *dpin96 = NULL;
			CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
			CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
			for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
				if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
					if (static_cast<unsigned int>(iSlot) == itr->second.get_m_slot()) {
						dpin96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), iSlot, "" );
					}
				}
			}
			
			// Run the test (task) here.
			
			// Enable Venus driver outputs, and drive 0.0V via VTT.  We need to leave
			// the drivers in this state when diags & cal exit, to help protect against
			// ESD.
			// DVH and DVL should be 0 and CPU Enable = 0 for Driver to be disabled and
			// instead use the Termination Voltage (VTT = 0.0 as per Harold --mk
			
			///1.  Set Driver mode to 1 (3-level driver with no HiZ).
			dpin96->loadPateDataByBrdAll(A_PE_DRV_CNTL, PATE_DR_MODE_0_1);
			
			// 2.  Select CPU control of driver enable / disable.
			//      dpin96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_SEL_RT_EN_1_CPU_MODE);
			// 3.  Set CPU control value to "enable".
			//      dpin96->loadPateDataByBrdAll( A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);
			
			// 3.  Set CPU control value to "disable".
			dpin96->loadPateDataByBrdAll( A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE);
			// 0x2000 = 0V on the VR1 range.  -1.0 <= V <= +8.0
			dpin96->loadPateDataByBrdAll( A_PE_LVL_VTT, 0x2000);
			
			// Enable Fast HiZ mode.
			dpin96->loadPateDataByBrdAll( A_PE_DRV_CFG, 0xC0);
			
			for( csc::UINT32 testPin =0; testPin < DP96_MAX_PINS; testPin++){
				CSCDP96DiagUtil::dp96SetDAC( 0,   // select level VIL
											testPin,
											0,
											8.0,//use lower V range
											dpin96 );
				
				CSCDP96DiagUtil::dp96SetDAC( 1,   // select level VIH
											testPin,
											0,
											8.0,//use lower V range
											dpin96 );
			}
			
			// Delete the diag class instance here.
			delete dpin96;
			if (result1 == keTR_PASSED)
				++resultPass;
			if (result1 == keTR_FAILED)
				++resultFail;
			
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
		m_dlog->DLog(0, "", result1,keTR_PASSED,keTR_PASSED, U_NULL, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);			   
		
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}


void CSCCheckTriggerWrapper::registerTask()
{
	// Register("Trigger Reflection Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "This test writes programme into BI_TRG_ADD and BI_TRG_DAT registers, fires output trigger and reads the result.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCCheckTriggerWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Trigger Reflection Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			// Obtain the device driver ptr for this instrument.
			CSCTHConfigMap::SlotConfigMap slotConfigMap(CSCTHConfigMap::getInstance()->getConfigMapBySlot(iSlot));
			if (slotConfigMap.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
			CSCChkTrigger myDiag(iSlot, slotConfigMap.get_m_instInfoPtr(), this);
			unsigned int testID = 10;
			if (myDiag.chk_uncond_arm(testID) == keTR_PASSED && myDiag.chk_sf_pf(testID) == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			}
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCCheckTriggerFromDibuWrapper::registerTask()
{
	// Register("System Trigger Test",        // task name
	// keTSKTYPE_DIAGNOSTICS,    // task type
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",                 // task revision #
	// // description:
	// "This test sends triggers from the DIBU and checks if the DPIN triggers.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCCheckTriggerFromDibuWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "System Trigger Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			
			CSCVerifyTriggerFromDibu *myDiag = new CSCVerifyTriggerFromDibu(iSlot, this);
			
			result = myDiag->runTest ( );
			if (result == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
		
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

//*********************************


void CSCDpinTestWrapper::registerTask()
{
	// Register("Dpin96 Functional Test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "This test runs as a user program (job).  It runs a short parallel vector pattern that drives high, drives low, and also has a tri-state (inhibit) condition.  In each case, the pattern uses the comparators to look for the expected (driven) condition.  There are also some force-fail vectors (e.g.  drive high, compare low).  Therefore, the script that invokes this job compares the output with a golden file to determine pass/fail status.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
	// This task does not call ReportMsrmntResult().
	// DisableFlowControl();
	
}
int CSCDpinTestWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result1 = -1;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Dpin96 Functional Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		{
                   m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "", "This test is not implemented yet");;
            ++resultFail;
            break;
        }
		try {
            
			
			string pathname;
			string filename = "dpin96Test.csh";
			char command[256];
			if (getenv("DMD") == 0)  {
				pathname = "/usr/dmd/system";
			}
			else  {
				pathname = getenv("DMD");
			}
			pathname = pathname + "/sys/dpin96Test/" + filename;
			sprintf(command, "%s %d \n", pathname.c_str(), iSlot);
			
			m_dlog->DLogTestMessage(1, "Launching dpin96 func test system task.  Please stand by... \n");
			m_dlog->DLogTestMessage(1, "*** No load board is allowed during this test *** \n");
			// The 2nd argument specifies what return value will indicate PASS.
			// In our case, 0 (zero) is interpreted by this wrapper func as PASS.
			result1 = (int)CallExternalAPI(command, 0);
			
			if (result1 == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			
			m_dlog->DLogTestMessage(1, e.getMessage().c_str());
			m_dlog->DLogTestMessage(1, e.getInternalMessage().c_str());
			
			// result1 = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			
			m_dlog->DLogTestMessage(1, e.what());
			m_dlog->DLogTestMessage(1, "\n");
			
			// result1 = keTR_ABORTED;
			throw;
		}
	}
	invalidateCache(iSlot);
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCAcContinuityWrapper::registerTask()
{
	// Register("AC Cal Load Board Continuity Test",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "This test makes sure that the cal load board is installed correctly, and all pins have continuity to the common node.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
	// This task does not call ReportMsrmntResult().
	//DisableFlowControl();
	
}

int CSCAcContinuityWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result1 = -1;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "AC Cal Load Board Continuity Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			
			string pathname;
			string filename = "continuityTest.csh";
			char command[256];
			double guardBandHigh = 100.0;
			double guardBandLow  = 100.0;
			if (getenv("DMD") == 0)  {
				pathname = "/usr/dmd/system";
			}
			else  {
				pathname = getenv("DMD");
			}
			pathname = pathname + "/sys/syscal/" + filename;
			sprintf(command, "%s %d %f %f\n", pathname.c_str(), iSlot, guardBandLow, guardBandHigh ); //SPR 161389
			
			m_dlog->DLogTestMessage(1, "Launching load board continuity system task.  Please stand by... \n");
			m_dlog->DLogTestMessage(1, "*** AC Cal load board is required for this test *** \n");
			// The 2nd argument specifies what return value will indicate PASS.
			// In our case, 0 (zero) is interpreted by this wrapper func as PASS.
			result1 = (int)CallExternalAPI(command, 0);
			
			if (result1 == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			cout << "Result = " << result1 << endl;
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			
			m_dlog->DLogTestMessage(1, e.getMessage().c_str());
			m_dlog->DLogTestMessage(1, e.getInternalMessage().c_str());
			
			//result1 = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			
			m_dlog->DLogTestMessage(1, e.what());
			m_dlog->DLogTestMessage(1, "\n");
			
			//result1 = keTR_ABORTED;
			throw;
		}
	}
	invalidateCache(iSlot);
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCDumpAcCalWrapper::registerTask()
{
	// Register("Display Timing Edges Calibration Values",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Display the timing edges Cal constants.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	// DisableFlowControl();
	
}

int CSCDumpAcCalWrapper::runTask()
{
   int resultPass = 0;
   int resultFail = 0;
   const char* taskName = "Display Timing Edges Calibration Values";

	// Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	if(vSlot.size() < 1) {
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size();++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(vSlot[i]);
		if (myDpin96 == 0) {
			char buffer[128];
			snprintf(buffer, sizeof(buffer), "slot %d does not have DPIN96 installed.", iSlot);
			m_dlog->DLogFailMessage(iSlot, 0, 0, buffer, "");
			return keTR_FAILED;
		}

   //Get NVM object pointer from cardImp
   CSCSDPIN96Nvm *myNvm = myDpin96->getNvm();

   //Create cal container and fill it
		Dpin96AcCalNvmContainer dpin96AcCalNvmContainer ( vSlot[i] );
   myNvm->getAcCalibrationData ( dpin96AcCalNvmContainer );

   using namespace CSC::DMD::CalManager;
   // create the ac cal file reader
   AutoDpin96AcCalReader
      calReader(
				 Dpin96AcCalReader::getFileReader ( vSlot[i],
                                            dpin96AcCalNvmContainer,
                                            dpin96AcCalNvmContainer.m_venusType));

   cout << "NVM AC Cal Container Misc. info " << endl;
   cout << "  Venus Type = " << dpin96AcCalNvmContainer.m_venusType << endl;
   cout << "  Time Scale = " << dpin96AcCalNvmContainer.m_timeScale << endl;
   cout << "  Major Rev = " << dpin96AcCalNvmContainer.m_majorRev << endl;
   cout << "  Minor Rev = " << dpin96AcCalNvmContainer.m_minorRev << endl;
   cout << "  Slot   = " << dpin96AcCalNvmContainer.m_slot << endl;
   cout << "  Slot2Slot set   = " << dpin96AcCalNvmContainer.m_slot2SlotCalSet << endl;
   cout << "  Slot2Slot value = " << dpin96AcCalNvmContainer.m_slot2SlotCalValue << endl;

   vector<float> tdrVals;
   myNvm->getPerChnlTdr(tdrVals);
   vector<float>::iterator itr;
   int chanCnt = 0;
   for (itr = tdrVals.begin(); itr != tdrVals.end(); itr++)
		{
      cout <<  "TDR value for channel " << chanCnt++ << " = " << *itr << endl;
		}

   vector<float> pathVals;
   myNvm->getPerChnlPathResistance(pathVals);
   chanCnt = 0;
   for (itr = pathVals.begin(); itr != pathVals.end(); itr++)
		{
      cout <<  "Path resistance value for channel " << chanCnt++ << " = " << *itr << endl;
		}

   TempBaselineCalStruct incidentDat;
   myNvm->getTempBaselineCalData(incidentDat);
   float* incidentPtr = incidentDat.getIncident();
   for (chanCnt = 0; chanCnt < NUM_CH_D96; chanCnt++)
   {
      cout << "Cal time incident edge value for channel " << chanCnt << " = " << incidentPtr[chanCnt] << endl;
   }

   Slot2SlotCalStruct cal;
   myNvm->getSlot2SlotCalData(cal);  //stuff data structure

   cout << "Slot2SlotCalData" << endl;
   cout << "  System ID =  " << cal.getSystemID() << endl;
   cout << "  Time Valid = " << cal.isTimeValid() << endl;
   cout << "  CRC Valid =  " << cal.isCRCValid() << endl;
   cout << "  Slot Valid = " << cal.isSlotValid() << endl;
   cout << "  Temp Valid = " << cal.isTempValid() << endl;
   cout << "  Temp       = " << cal.getTemp() << endl;
   cout << "  Cal Slot   = " << cal.getCalSlot() << endl;
   cout << "  Default Data = " << cal.isDefaultData() << endl;
   cout << "  Signature    = " << cal.getSignature() << endl;

   float *datPtr = cal.getSlotCalIncident();
   for (chanCnt = 0; chanCnt < NUM_CH_D96; chanCnt++)
   {
      cout << "Remeasure incident edge value for channel " << chanCnt << " = " << datPtr[chanCnt] << " and is ";
      cout << endl;
   }
   
   calReader->readCalFile ( );
   stringstream sout;
   calReader->display ( sout, true );
		LogMessage(1,sout);
		m_dlog->DLogPassMessage(iSlot, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "Dump completed.");
			
   if (myDpin96 != 0)
   {
      delete myDpin96;
      myDpin96 = 0;
   }
	}  // for i

   return(keTR_PASSED);
}

void CSCVernierCalWrapper::registerTask()
{
	// Register("DPIN96 Vernier Cal",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Calibrate Omni per-channel verniers using Wavecrest DTS.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
	// This task does not call ReportMsrmntResult().
	// DisableFlowControl();
	
}
int CSCVernierCalWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	int result1 = -1;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DPIN96 Vernier Cal";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			
			string pathname;
			string filename = "vernierCal.csh";
			char command[256];
			
			if (getenv("DMD") == 0)  {
				pathname = "/usr/dmd/system";
			}
			else  {
				pathname = getenv("DMD");
			}
			pathname = pathname + "/sys/syscal/" + filename;
			sprintf(command, "%s %d \n", pathname.c_str(), iSlot);
			
			m_dlog->DLogTestMessage(1, "Launching vernier cal system task.  Please stand by... \n");
			m_dlog->DLogTestMessage(1, "*** AC Cal load board and Wavecrest TMU are required for this task *** \n");
			// The 2nd argument specifies what return value will indicate PASS.
			// In our case, 0 (zero) is interpreted by this wrapper func as PASS.
			result1 = (int)CallExternalAPI(command, 0);
			
			if (result1 == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			
			m_dlog->DLogTestMessage(1, e.getMessage().c_str());
			m_dlog->DLogTestMessage(1, e.getInternalMessage().c_str());
			
			//  result1 = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			
			m_dlog->DLogTestMessage(1, e.what());
			m_dlog->DLogTestMessage(1, "\n");
			
			//    result1 = keTR_ABORTED;
			throw;
		}
	}
	invalidateCache(iSlot);
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCMultiBoardAcWrapper::registerTask()
{
	Register("Multi-board AC Cal",
			 keTSKTYPE_DIAGNOSTICS,
			 // serial number:
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "Calibrate skew between all selected Dpin96 boards.  Must run single-board cal first.");
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
	// This task does not call ReportMsrmntResult().
	DisableFlowControl();
	
}
int CSCMultiBoardAcWrapper::runTask()
{
	teTaskResult result1 = keTR_ABORTED;
	int numTargets(0);
	STargetLocation* parrTargets(0);
	char   buf[64];
	
	// Get Slot of the board(s) being tested.
	// No cleanup of parrTargets is required of the caller.
	if(!GetAllTargetsLocation(&numTargets, &parrTargets))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Multi-board AC Cal";
	m_dlog->DLogTestTitle(taskName);
	
	try {
		
		string pathname;
		string filename = "multiBoardAcCal.ksh";
		char command[256];
		if (getenv("DMD") == 0)  {
			pathname = "/usr/dmd/system";
		}
		else  {
			pathname = getenv("DMD");
		}
		pathname = pathname + "/sys/syscal/" + filename;
		sprintf(command, "%s ", pathname.c_str() );
		
		// Add slot numbers to the command string.
		for (int i=0; i<numTargets; i++)  {
			sprintf(buf, " %d ", parrTargets[i].slotID);
			strcat(command, buf);
		}
		
		Trace("Launching Multi-Board AC cal system task.  Please stand by... \n",
			  keDCTRACE_TERSE);
		Trace("*** AC Cal load board and Agilent 34401A DMM are required for this task *** \n",
			  keDCTRACE_MODERATE);
		// The 2nd argument specifies what return value will indicate PASS.
		// In our case, 0 (zero) is interpreted by this wrapper func as PASS.
		result1 = CallExternalAPI(command, 0);
		
		
	}   // try
	catch (CSCErrorException  &e)  {
		cerr << e.getMessage().c_str();
		cerr << e.getInternalMessage().c_str();
		
		Trace(e.getMessage().c_str(), keDCTRACE_TERSE);
		Trace(e.getInternalMessage().c_str(), keDCTRACE_TERSE);
		
		result1 = keTR_ABORTED;
		throw;
	}
	catch (exception  &e)  {
		cerr << e.what() << endl;
		
		Trace(e.what(), keDCTRACE_TERSE);
		Trace("\n", keDCTRACE_TERSE);
		
		result1 = keTR_ABORTED;
		throw;
	}
	
	// Now, the tricky part:  assigning pass/fail results on a per-board
	// basis.  For now, we'll just say that one board failing means that
	// all have failed.  The user must examine the log to find out what
	// really failed.
	for (int i=0; i<numTargets; i++)  {
		
		parrTargets[i].result = result1;
	}
	
	for (int i=0; i<numTargets; i++)  {
		invalidateCache(parrTargets[i].slotID);
	}
	// Return a single (scalar) test result, as with ordinary single-board
	// diags.
	
	return result1;
}


void CSCACMimiCalWrapper::registerTask()
{
	// Register("AC mini-cal functional test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Calibrate (measure) the one-way delay from Omni driver to comparator input.  This diag measures all channels in parallel, using a pattern burst with sweeping comparator edge times.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCACMimiCalWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "AC mini-cal functional test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCACDiag   *myDiag =
				new CSCACDiag( iSlot, this );
			myDiag->ACDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->ac_mini_cal(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ACDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCMcTightPatternBurstWrapper::registerTask()
{
	// Register("MC Tight Pattern Burst",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Runs a 'flat' vector pattern with no loops/rpts, with pulse width = 156.25 psec, compare edge = pulse midpoint + mini-cal value .  Fail vectors are planted at algorithmic intervals.  Checks History RAM, omni fail counter, and LFSR for correct execution.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCMcTightPatternBurstWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Tight Pattern Burst";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		try {
			
			int brdOffset;
			CSCACDiag   MinicalDiag( iSlot, this );
			MinicalDiag.ACDiag_init(iSlot, 0);   // 0 = slice
			brdOffset = MinicalDiag.getBoardOffset();
			m_dlog->setTestID(0);
			result1 = MinicalDiag.ac_mini_cal(MCFPGA0, brdOffset, true);
			
			const int numChannels = n_board_chnl;
			unsigned int MiniCalVal[numChannels];
			memset(MiniCalVal, 0, sizeof(MiniCalVal));

			MinicalDiag.getMiniCalValues(&MiniCalVal[0]);

			MinicalDiag.ACDiag_cleanup();

			if ((result1 != CSC::Diag::keCalDiagPass))  {
				++resultFail;
				continue;
			}

			CSCMCDramDiag   *myDiag =
				new CSCMCDramDiag( iSlot, this );
			myDiag->MCDramDiag_init(iSlot, 0);   // 0 = slice
			brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
#     if (STREAM_LOADING_TEST_ENABLE)
            int testID = 0;
			result1 = myDiag->mc_basic_pattern_burst(MCFPGA0, brdOffset, true, testID, 0, MiniCalVal);
#     else
			result1 = myDiag->mc_basic_pattern_burst(MCFPGA0, brdOffset, true, MiniCalVal);
#     endif
			
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}



void CSCACVernierFuncWrapper::registerTask()
{
	// Register("AC Vernier functionality verify",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests each vernier tap / tick in the Omni, on each channel, to verify that it is functional.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}
int CSCACVernierFuncWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "AC Vernier functionality verify";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCACDiag   *myDiag =
				new CSCACDiag( iSlot, this );
			myDiag->ACDiag_init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->ac_vernier_func_verify(MCFPGA0, brdOffset, true);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			myDiag->ACDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCVmcVecMemoryFillWrapper::registerTask ( )
{
	// Register("VMC Vector Memory Fill Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA vector memory fill command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCVmcVecMemoryFillWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);	
	const char* taskName = "VMC Vector Memory Fill Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCVmcVecInsertDelete   *myDiag =
				new CSCVmcVecInsertDelete( iSlot, this );
			
			myDiag->setTestFlag ( CSCVmcVecInsertDelete::eTestFill );
			
			taskResult = myDiag->runTest();
			
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCVmcVecMemoryShiftAndFillWrapper::registerTask ( )
{
	// Register("VMC Vector Memory Shift And Fill",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA vector memory shift and fill command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCVmcVecMemoryShiftAndFillWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
    
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC Vector Memory Shift And Fill";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCVmcVecInsertDelete   *myDiag =
				new CSCVmcVecInsertDelete( iSlot, this );
			
			myDiag->setTestFlag ( CSCVmcVecInsertDelete::eTestShiftAdnFill );
			
			taskResult = myDiag->runTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCVmcVecMemoryFpgaMemoryTestWrapper::registerTask ( )
{
	// Register("VMC Vector Memory Test Using Fpga",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA vector memory test command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCVmcVecMemoryFpgaMemoryTestWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC Vector Memory Test Using Fpga";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCVmcVecInsertDelete   *myDiag =
				new CSCVmcVecInsertDelete( iSlot, this );
			
			myDiag->setTestFlag ( CSCVmcVecInsertDelete::eTestUsingFpga );
			
			taskResult = myDiag->runTest();
			
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCVmcVecMemoryInsertWrapper::registerTask ( )
{
	// Register("VMC Vector Memory Insert Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA vector memory insert command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCVmcVecMemoryInsertWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
    
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC Vector Memory Insert Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCVmcVecInsertDelete   *myDiag =
				new CSCVmcVecInsertDelete( iSlot, this );
			
			myDiag->setTestFlag ( CSCVmcVecInsertDelete::eTestInsert );
			
			taskResult = myDiag->runTest();
			
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCVmcVecMemoryDeleteWrapper::registerTask ( )
{
	// Register("VMC Vector Memory Delete Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA vector memory delete command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCVmcVecMemoryDeleteWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
    
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC Vector Memory Delete Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCVmcVecInsertDelete   *myDiag =
				new CSCVmcVecInsertDelete( iSlot, this );
			
			myDiag->setTestFlag ( CSCVmcVecInsertDelete::eTestDelete );
			
			taskResult = myDiag->runTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}}
		
		if ((resultFail + resultPass) != vSlot.size())
			return keTR_ABORTED;
		if (resultFail)
			return keTR_FAILED;
		else
			return keTR_PASSED;
		
		
}


void CSCDramCheckUpWrapper::registerTask ( )
{
	// Register("MC Vector DRAM Integrity Test(32M only)",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the integrity of DPIN96 VMC vector DRAM. This test is only support 32M DPIN96 board.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCDramCheckUpWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
    
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Vector DRAM Integrity Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCMCDramDiagNew  *myDiag =
				new CSCMCDramDiagNew( iSlot, this );
			
			taskResult = myDiag->dramReadWriteTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}

void CSCDcmCheckUpWrapper::registerTask ( )
{
	// Register("MC Capture RAM Integrity Test(32M only)",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the integrity of DPIN96 VMC capture RAM. This test is only support 32M DPIN96 board.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCDcmCheckUpWrapper::runTask ( )
{
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (16 meg board case)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Capture RAM Integrity Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			CSCMCDcmDiagNew  *myDiag =
				new CSCMCDcmDiagNew( iSlot, this );
			
			taskResult = myDiag->dramReadWriteTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCDcmMemoryFillWrapper::registerTask ( )
{
	// Register("VMC DCM Memory Fill Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA capture memory fill command.");
	
	//   DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCDcmMemoryFillWrapper::runTask ( )
{
    
    // Get Slot of the board being tested
	int iSlot;
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC DCM Memory Fill Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCDcmFpgaMemTest  *myDiag =
				new CSCDcmFpgaMemTest( iSlot, this );
			
			myDiag->setTestFlag ( CSCDcmFpgaMemTest::eTestFill );
			
			taskResult = myDiag->runTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCDcmMemoryShiftAndFillWrapper::registerTask ( )
{
	// Register("VMC DCM Memory Shift And Fill Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA capture memory shift and fill command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCDcmMemoryShiftAndFillWrapper::runTask ( )
{
    
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
   
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC DCM Memory Shift And Fill Test";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		stringstream ssSlot;
		ssSlot   << iSlot  ;
		string sSlot   = ssSlot.str();
		
		try {
			CSCDcmFpgaMemTest *myDiag =
				new CSCDcmFpgaMemTest( iSlot, this );
			
			myDiag->setTestFlag ( CSCDcmFpgaMemTest::eTestShiftAdnFill );
			
			taskResult = myDiag->runTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCDcmFpgaMemoryTestWrapper::registerTask ( )
{
	// Register("VMC DCM Memory Test Using Fpga",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 VMC FPGA capture memory test command.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCDcmFpgaMemoryTestWrapper::runTask ( )
{
    
    // Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
    
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "VMC DCM Memory Test Using Fpga";
	m_dlog->DLogTestTitle(taskName);
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		stringstream ssSlot;
		ssSlot   << iSlot;
		string sSlot   = ssSlot.str();
		
		try {
			CSCDcmFpgaMemTest *myDiag =
				new CSCDcmFpgaMemTest( iSlot, this );
			
			myDiag->setTestFlag ( CSCDcmFpgaMemTest::eTestUsingFpga );
			
			taskResult = myDiag->runTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			//taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			//taskResult = keTR_ABORTED;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
	
}


void CSCDcmScramblerTestWrapper::registerTask ( )     //  hle 1/17/2008
{
	// Register("Bitmap Scrambler Functional Test",
	// keTSKTYPE_DIAGNOSTICS,
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Tests the DPIN96 DCM Memory data transfer to host using bus master mode.");
	
	// DeclareTargetType(csc::keInstrumentType_DPin96);
};

int CSCDcmScramblerTestWrapper::runTask ( )      //  hle 1/17/2008
{
	int resultPass = 0;
	int resultFail = 0;
	
	teTaskResult taskResult = keTR_NONE;
	
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Bitmap Scrambler Functional Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		stringstream ssSlot;
		ssSlot   << iSlot;
		string sSlot   = ssSlot.str();
		
		try {
			
			CSCScramblerFuncTest *myDiag = new CSCScramblerFuncTest(iSlot, this);
			
			myDiag->init ( );
			
			taskResult = myDiag->runTest();
			if (taskResult== keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			//taskResult = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			//	taskResult = keTR_ABORTED;
			throw;
		}
		
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCC2CWideWrapper::registerTask()
{
	
}

void CSCC2CWideWrapper::UpdateCharParams() { }

int CSCC2CWideWrapper::runTask()
{
	int result = keTR_FAILED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Wide Skew";
	m_dlog->DLogTestTitle(taskName);

	iSlot = vSlot[0];
		DiagSupportLib::SetSlotNumber(iSlot);
	
	try {
		UpdateCharParams();
		CSCACWideSkew myDiag(this );
		
		result = myDiag.c2C_wide_validate();
		
	}   // try
	catch (teTaskResult tr) // User aborts
	{
		return tr;
	}
	catch (CSCErrorException  &e)  {
		cerr << e.getMessage().c_str();
		cerr << e.getInternalMessage().c_str();
		throw;
	}
	catch (exception  &e)  {
		cerr << e.what() << endl;
		throw;
	}
	
	return(result);
}

void CSCC2CWideCompareWrapper::registerTask()
{
	
}

int CSCC2CWideCompareWrapper::runTask()
{
	int result = keTR_PASSED;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Wide Skew Compare Side";
	m_dlog->DLogTestTitle(taskName);
	
	iSlot = vSlot[0];
        DiagSupportLib::SetSlotNumber(iSlot);
	
	try {
		
		CSCCompareSideWideSkew myDiag( iSlot, this );
		
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalTerm1      ))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalHiZ1       ))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalTerm2      ))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalHiZ2       ))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalNarrowTerm1))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalNarrowHiZ1 ))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalNarrowTerm2))
			result = keTR_FAILED;
		if (keTR_PASSED != myDiag.c2C_wide_validate(CSCDpin96CompCalNarrowHiZ2 ))
			result = keTR_FAILED;
		
	}   // try
	catch (teTaskResult tr) // User aborts
	{
		return tr;
	}
	catch (CSCErrorException  &e)  {
		cerr << e.getMessage().c_str();
		cerr << e.getInternalMessage().c_str();
		throw;
	}
	catch (exception  &e)  {
		cerr << e.what() << endl;
		throw;
	}
	
	return(result);
}

void CSCNvmMirror::registerTask()
{
	Register("Backup Nvm",
			 keTSKTYPE_CALIBRATION,
			 ((std::string(__FILE__) + std::string(__func__)).c_str()),
			 "REV000",
			 // description:
			 "Copies eeporm cal data from 0x3D0000 to 0x3A0000");
	DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCNvmMirror::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result = keTR_PASSED ;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Backup Nvm";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			
			CSCDPIN96CardImp * dpin = newDpin96CardImp(iSlot);
			if ( false == dpin->getNvm()->mirror() ) {
				cerr << __FILE__ << ":" << __LINE__ << " failed to backup Nvm" << endl ;
				++resultFail;
			} else
				++resultPass;
			if (dpin != 0)  {
					delete dpin;
					dpin = 0;
			}
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}

void CSCNvmGetMirror::registerTask()
{
	//  Register("Get Nvm copy from Nvm mirror",
	//           keTSKTYPE_CALIBRATION,
	//           ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//           "REV000",
	//           // description:
	//       "Copies eeporm cal data from 0x3A0000 to 0x3D0000");
	//  DeclareTargetType(csc::keInstrumentType_DPin96);
}

int CSCNvmGetMirror::runTask()
{
	int result = keTR_PASSED ;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	if(vSlot.size() < 1) {
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Get Nvm copy from Nvm mirror";
	m_dlog->DLogTestTitle(taskName);
	
	try {
		for (int i = 0; i < vSlot.size(); ++ i) {
			iSlot = vSlot[i];
			DiagSupportLib::SetSlotNumber(iSlot);
			CSCDPIN96CardImp * dpin = newDpin96CardImp(vSlot[i]);
		if ( dpin == NULL || dpin->getNvm() == NULL ) {
			cerr << __FILE__ << ":" << __LINE__ << 
				" Could not find dpin96 in Slot " << vSlot[i] << endl ;
			result = keTR_FAILED ;
		}
		else {
			if ( false == dpin->getNvm()->getMirror() ) {
				cerr << __FILE__ << ":" << __LINE__ << 
					" failed to restore Nvm from backup in Slot " << vSlot[i] << endl ;
				result = keTR_FAILED ;
			}
		}
		m_dlog->DLog(0, "", result,keTR_PASSED,keTR_PASSED, 
					U_NULL, "", iSlot, TR_NO_INT);			   
			if ( dpin && dpin->getNvm() ) {
				delete dpin;
				dpin = 0 ;
			}
		}   // for i
	}   // try
	catch (CSCErrorException  &e)  {
		cerr << e.getMessage().c_str();
		cerr << e.getInternalMessage().c_str();
		throw;
	}
	catch (exception  &e)  {
		cerr << e.what() << endl;
		throw;
	}
	return result ;
}

void CSCSlot2SlotCalWrapper::registerTask()
{
	//   Register("Slot to Slot Timing",
	//        keTSKTYPE_CALIBRATION,
	//        ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//        "REV000",
	//        // description:
	//        "Uses phase detector on ACCAL4 LoadBoard");
	//   DeclareTargetType(csc::keInstrumentType_DPin96);
	//
}

int CSCSlot2SlotCalWrapper::runTask()
{
	
	// Get Slot of the board being tested
	typedef std::vector<int> SlotList;
	SlotList vSlot;
	
	// Get Slot of the board being tested
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Slot to Slot Timing";
	m_dlog->DLogTestTitle(taskName);
	
	// iSlot = vSlot[0];
		// DiagSupportLib::SetSlotNumber(iSlot);
	
    int result = keTR_PASSED;
	try {
		CSCSlot2SlotTimingCal myDiag(this);
		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
		int module(-1);
		// loop throw first slot of all modules
		for (SlotList::iterator itr(vSlot.begin()), iEnd(vSlot.end()); itr != iEnd; ++itr) {
			int mod, slot(*itr);
			translator.systemSlot2physicalCageSlot(slot, mod);
			if (mod != module) {
				module = mod;
				if (myDiag.slot2SlotCal(slot))
					result = keTR_FAILED;
			}
		}
	}   // try
	catch (teTaskResult tr) // User aborts
	{
		return tr;
	}
	catch (CSCErrorException  &e)  {
		cerr << e.getMessage().c_str();
		cerr << e.getInternalMessage().c_str();
		throw;
	}
	catch (exception  &e)  {
		cerr << e.what() << endl;
		throw;
	}
	
	return(result);
}


void CSCMultiPinVernierCalWrapper::registerTask()
{
	// Register("DPIN96 Multi-Channel Vernier Cal",
	// keTSKTYPE_DIAGNOSTICS,
	// // serial number:
	// ((std::string(__FILE__) + std::string(__func__)).c_str()),
	// "REV000",
	// // description:
	// "Calibrate Multiple channel verniers using Wavecrest DTS.");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
	// This task does not call ReportMsrmntResult().
	// DisableFlowControl();
	
}
void CSCMultiPinVernierCalWrapper::UpdateCharParams()
{
	const char *chTemp = 0;
	if(DiagSupportLib::GetCharParameter("chnlList", chTemp )){
		m_chnlList = chTemp;
	}else{
		m_chnlList = "";
	}
}
int CSCMultiPinVernierCalWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	int result1 = -1;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "DPIN96 Multi-Channel Vernier Cal";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		
		try {
			UpdateCharParams();
			string pathname;
			string filename = "vernierCal_multi.csh";
			char command[256];
			
			if (getenv("DMD") == 0)  {
				pathname = "/usr/dmd/system";
			}
			else  {
				pathname = getenv("DMD");
			}
			pathname = pathname + "/sys/syscal/" + filename;
			sprintf(command, "%s %d  %s \n", pathname.c_str(), iSlot, m_chnlList.c_str() ); 
			
			m_dlog->DLogTestMessage(1, "Launching vernier cal system task.  Please stand by... \n");
			m_dlog->DLogTestMessage(1, "*** AC Cal load board and Wavecrest TMU are required for this task *** \n");
			// The 2nd argument specifies what return value will indicate PASS.
			// In our case, 0 (zero) is interpreted by this wrapper func as PASS.
			result1 = (int)CallExternalAPI(command, 0);
			if (result1 == keTR_PASSED)
				++resultPass;
			else
				++resultFail;
			
			invalidateCache(iSlot);
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			
			m_dlog->DLogTestMessage(1, e.getMessage().c_str());
			m_dlog->DLogTestMessage(1, e.getInternalMessage().c_str());
			
			//result1 = keTR_ABORTED;
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			
			m_dlog->DLogTestMessage(1, e.what());
			m_dlog->DLogTestMessage(1, "\n");
			
			//result1 = keTR_ABORTED;
			throw;
		}}
		if ((resultFail + resultPass) != vSlot.size())
			return keTR_ABORTED;
		if (resultFail)
			return keTR_FAILED;
		else
			return keTR_PASSED;
		
		
}


void CSCCreateDeskewFileWrapper::registerTask()
{
	//   Register("Create AC Cal File With Data From EEPROM",
	//        keTSKTYPE_CALIBRATION,
	//         ((std::string(__FILE__) + std::string(__func__)).c_str()),
	//         "REV000",
	//         // description:
	//        "Create AC Cal File From Cal Values in EEPROM.");
	//   DeclareTargetType(csc::keInstrumentType_DPin96);
	//
}
int CSCCreateDeskewFileWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	int result = keTR_FAILED;
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "Create AC Cal File With Data From EEPROM";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size();++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		try {
			CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
			CSCCreateDeskewFile* myDiag = new CSCCreateDeskewFile(myDpin96, iSlot );
			result = myDiag->write_cal_file( );
			if (result == keTR_PASSED)
				++resultPass;
			if (result == keTR_FAILED)
				++resultFail;
			if (myDpin96 != 0)  {
				delete myDpin96;
				myDpin96 = 0;
			}
			delete myDiag;
		}
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
		m_dlog->DLog(0, "", result,1,1, U_NULL, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);			   
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
}



void CSCDcmDeserWrapper::registerTask()
{
	// Register("MC Capture RAM Deserializer Test",
	// keTSKTYPE_DIAGNOSTICS,
	// "SN00018",
	// "REV000",
	// // description:
	// "");
	// DeclareTargetType(csc::keInstrumentType_DPin96);
	
}

int CSCDcmDeserWrapper::runTask()
{
	int resultPass = 0;
	int resultFail = 0;
	
	CSC::Diag::teDiagResult result1 = CSC::Diag::keCalDiagFail;
	
	// Get Slot of the board being tested
	std::vector<int> vSlot;
	
	// Get Slot of the board being tested
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	if(vSlot.size() < 1)
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	const char* taskName = "MC Capture RAM Deserializer Test";
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		
		
		try {
			CSCDcmDeserializeDiag   *myDiag =
				new CSCDcmDeserializeDiag( iSlot, this );
			myDiag->init(iSlot, 0);   // 0 = slice
			int brdOffset = myDiag->getBoardOffset();
			
			// At this time, we must test both slices (both Omnis) in parallel.
			// arg 1 must be MCFPGA0,
			// arg 2 = which DPIN96 board (zero-based ordinal)
			// arg 3 = load (or re-load) DRAM if == true.
			result1 = myDiag->runTest(MCFPGA0, brdOffset);
			if (result1 == CSC::Diag::keCalDiagPass)
				++resultPass;
			else
				++resultFail;
			
			
			// myDiag->MCDramDiag_cleanup();
			delete myDiag;
			
		}   // try
		catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
			throw;
		}
		catch (exception  &e)  {
			cerr << e.what() << endl;
			throw;
		}
	}
	if ((resultFail + resultPass) != vSlot.size())
		return keTR_ABORTED;
	if (resultFail)
		return keTR_FAILED;
	else
		return keTR_PASSED;
	
}


void CSCDutIoWrapper::registerTask()
{
}

int CSCDutIoWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult 		result1;
   CSC::Diag::teDiagResult 	ret;

   // Get Slot of the board being tested
    // Get Slot of the board being tested
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "DUT IO Test";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size();++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

    	if(PhxUtils::isPhoenixSystem())
		{
					LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
					int module;
					translator.systemSlot2physicalCageSlot(iSlot, module);
					vector<std::string> fbNameList = {"LTXC_PHX_FINGER_DPIN96", "LTXC_FB_DPIN96"};
					if (LTXC::DCVAPI::DiagSupportAPI::rightFingerBoard(PhxUtils::getMainStreet(module),
						iSlot, fbNameList) == false)
			{
				m_dlog->DLogFailMessage(iSlot, 0, 0, "Finger board does not match what the test expects",
					" LTXC_PHX_FINGER_DPIN96 or LTXC_FB_DPIN96 PN 974-1393");
				continue;
			}
		}

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			  m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCDutIoTest *myDiag = new CSCDutIoTest(myDpin96, this);

		  myDiag->setTestMode(DIAG);
		  ret = myDiag->Run();

		  if (ret)
			  ++resultPass;
		  else
			++resultFail;


		  if (myDiag != 0)  {
			 delete myDiag;
			 myDiag = 0;
		  }
		  if (myDpin96 != 0)  {
			 delete myDpin96;
			 myDpin96 = 0;
		  }

	   }   // try
	   catch (CSCErrorException  &e)  {
		 cerr << e.getMessage().c_str();
		 cerr << e.getInternalMessage().c_str();
		 throw;
	   }
	   catch (exception  &e)  {
		 cerr << e.what() << endl;
		 throw;
	   }
   }
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;

}

//******************************************************************************************
//* Dump DPIN96 cal data from EEPROM to dataviewer in text format.
//*
//* User need to use char parameter user interface to make the slot selection for data dump.
//******************************************************************************************
void CSCCalDumpWrapper::registerTask()
{
}

int CSCCalDumpWrapper::runTask()
{
	int				resultPass	= 0;
	const char* 	taskName 	= "DPIN96 DC Cal EEPROM Dump";

	// Get Slot of the board being tested
	std::vector<int> vSlot;
	int iSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	if(vSlot.size() < 1) {
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle(taskName);

	for (int i = 0; i < vSlot.size();++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);
		CSCDPIN96CardImp *myDpin96 = newDpin96CardImp(vSlot[i]);
		if (myDpin96 == 0) {
			char buffer[128];
			sprintf(buffer, "Slot %d does not have DPIN96 installed.", vSlot[i]);
			m_dlog->DLogFailMessage(-1, 0, 0, buffer, "");
			return keTR_FAILED;
		}

		CSCSDPIN96Nvm    *myNvm    = myDpin96->getNvm();
		m_dlog->DLogTestMessage(1, "DC Cal data dump for slot %d", vSlot[i]);
	cout << myNvm->dump();
		m_dlog->DLogPassMessage(iSlot, 0, 10, "DC Cal data dump is done.", "");
		if (myDpin96 != 0)  {
			delete myDpin96;
		}
	}  // for i

			
	return keTR_PASSED;
}

//******************************************************************************************
//* This is the mandatory task for DPIN96, the test will clean up bad states
//* of the DPIN96 .
//******************************************************************************************
void CSCCleanUpWrapper::registerTask()
{
}

int CSCCleanUpWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult 		result1;
   CSC::Diag::teDiagResult 	ret;

   // Get Slot of the board being tested
    // Get Slot of the board being tested
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "DPIN96 Clean Up Test";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size();++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  myDpin96->eot();

		  m_dlog->DLogPassMessage(iSlot, 0, 0, "Clean up is done.", "");

		  if (myDpin96 != 0)  {
			 delete myDpin96;
			 myDpin96 = 0;
		  }

	   }   // try
	   catch (CSCErrorException  &e)  {
		 cerr << e.getMessage().c_str();
		 cerr << e.getInternalMessage().c_str();
		 throw;
	   }
	   catch (exception  &e)  {
		 cerr << e.what() << endl;
		 throw;
	   }
   }
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;

}


/****************************SPR#142794 added June 28,2012*******************************
 The following methods store Dpin96 cal data from EEPROM to a file and restore it from the file.
 It is a Save and Restore cal data utility
 Use char parameter user interface to make the slot selection for DPS16 
******************************************************************************************/

//CSCCalEEPRomStoreWrapper::CSCCalEEPRomStoreWrapper() { }

//CSCCalEEPRomStoreWrapper::~CSCCalEEPRomStoreWrapper() { }

void CSCCalEEPRomStoreWrapper::registerTask()
{
}
/*******************************SPR#142794 added June 30,2012***************************
Method: 		int CSCCalEEPRomStoreWrapper::runTask()
Description :	This method saves the cal data from EEPROM into a file
Input :       taskDpin96Diag.cpp
Output :      None
******************************************************************************************/	
int CSCCalEEPRomStoreWrapper::runTask()
{
	int				slot_dump	= 0;
	const char* 	taskName 	= "Store DPIN96 EEPROM CAL Data";
	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle(taskName);
	int result = keTR_PASSED ;
	char			 calfile[512];
	char			 txtcalfile[512];
	std::string		 serial_number;  // Serial number for the cardrmirakhu_UOP_142798

	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	if(vSlot.size() < 1) {
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	try
	{
		using namespace LTXC;
		using namespace LTXC::Core;
		using namespace Core;

		for (int i = 0; i < vSlot.size(); ++ i)
		{
		int global_slot = vSlot[i];
		int cage_relative_slot = vSlot[i];
		DiagSupportLib::SetSlotNumber(global_slot);

		LTXC::Core::TesterBusIf  tbus;
		LTXC::Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
		if (instr)
		serial_number = instr->getId().serialNum();
		int testerMode = CSCTesterMode::getInstance()->getTesterMode();
		if (testerMode == csc::keOffline || testerMode == csc::keSimulation)
		{
			char *tester_name;
			tester_name = getenv("LTX_TESTER");
			snprintf(calfile, 512, "/opt/ltx/testers/%s/calfiles/DPIN96_Cal_Slot_%d_SN_%s", tester_name, cage_relative_slot, serial_number.c_str());
			snprintf(txtcalfile, 512, "/opt/ltx/testers/%s/calfiles/DPIN96_Cal_Slot_%d_SN_%s.txt", tester_name, cage_relative_slot, serial_number.c_str());
    }
	  else  // dont execute the following portion in the simulator mode
	  {
		   sprintf(calfile, "/opt/ltx_nic/calfiles/DPIN96_Cal_Slot_%d_SN_%s", cage_relative_slot, serial_number.c_str());
       sprintf(txtcalfile, "/opt/ltx_nic/calfiles/DPIN96_Cal_Slot_%d_SN_%s.txt", cage_relative_slot, serial_number.c_str());

    	CSCDPIN96CardImp *pDpin96 = newDpin96CardImp(cage_relative_slot);
      if (pDpin96 == 0)
			{
					char buffer[128];
					sprintf(buffer, "Slot %d does not have DPIN96 installed.", cage_relative_slot);
					m_dlog->DLogFailMessage(-1, 0, 0, buffer, "");
					return keTR_FAILED;
			}
  				CSCSDPIN96Nvm *nvm = pDpin96->getNvm();
		 			//nvm->get_eeprom();
		 			nvm->saveToExternalFile(calfile);
					cout << nvm->dump();
	        m_dlog->DLogTestMessage(1, "nvm->dump - dump the cal values");
		stringstream sout; sout << nvm->dump();

			    LogMessage(1,sout);

					m_dlog->DLogTestMessage(1, "hex dump  - dump the cal values");


      		//nvm->saveToExternalFile(txtcalfile);

			m_dlog->DLogTestMessage(1, "Store EEPROM Cal data in file %s for slot %d", calfile, cage_relative_slot);

			if (pDpin96 != 0)  
			{
				delete pDpin96;
  		}

		}
		m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, "Store data from EEPROM Done", "");
		}  // for i
	}
	catch (CSCErrorException  &e)
	{
     cout << "  Error in Store data from EEPROM method"<<e.getMessage().c_str() << endl;
		 cout << "  Error in Store data from EEPROM method"<<e.getInternalMessage().c_str() << endl;
		 throw;

	}
	catch (exception  &e)
	{
     
		 cout << "Error in Store method " << e.what()<< endl;
		 throw;
	}
	
	return true;	
}


/************************SPR#142794 Added June 28,2012**********************
The following methods are related to restoring data from a file into EEPROM
****************************************************************************/

//CSCCalEEPRomRestoreWrapper::CSCCalEEPRomRestoreWrapper() { }

//CSCCalEEPRomRestoreWrapper::~CSCCalEEPRomRestoreWrapper() { }

void CSCCalEEPRomRestoreWrapper::registerTask()
{	

}
/*******************************SPR#142795 added June 28, 2012****************
Method: 		int CSCCalEEPRomRestoreWrapper::runTask()
Description :	This method restores the cal data from a file to EEPROMtaskDpin96Diag.cpp
Input :       None
Output :      None
*******************************************************************************/	
int CSCCalEEPRomRestoreWrapper::runTask()
{
	int				slot_dump	= 0;
	const char* 	taskName 	= "Restore DPIN96 EEPROM CAL Data";
	int result = keTR_PASSED ;
	char	calfile[512];
	std::string		 serial_number;

	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	if(vSlot.size() < 1) {
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		return keTR_ABORTED;
	}
	
	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle(taskName);
	using namespace LTXC;
	using namespace LTXC::Core;
	using namespace Core;

	for (int i = 0; i < vSlot.size(); ++ i)
	{
	int global_slot = vSlot[i];
	int cage_relative_slot = vSlot[i];
	DiagSupportLib::SetSlotNumber(global_slot);

  LTXC::Core::TesterBusIf  tbus;
	LTXC::Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
	if (instr)
	serial_number = instr->getId().serialNum();
  int testerMode = CSCTesterMode::getInstance()->getTesterMode();
  if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
		char *tester_name;
		tester_name = getenv("LTX_TESTER");
	  snprintf(calfile, 512, "/opt/ltx/testers/%s/calfiles/DPIN96_Cal_Slot_%d_SN_%s", tester_name, cage_relative_slot, serial_number.c_str());	
  }
  else
  {
		   sprintf(calfile, "/opt/ltx_nic/calfiles/DPIN96_Cal_Slot_%d_SN_%s", cage_relative_slot, serial_number.c_str());
 	}
	try
	{
 		CSCDPIN96CardImp *pDpin96 = newDpin96CardImp(cage_relative_slot);

      if (pDpin96 == 0)
			{
					char buffer[128];
					sprintf(buffer, "Slot %d does not have DPIN96 installed.", cage_relative_slot);
					m_dlog->DLogFailMessage(-1, 0, 0, buffer, "");
					return keTR_FAILED;
			}

    CSCSDPIN96Nvm *nvm = pDpin96->getNvm();
		nvm->RestoreEEPROMFromExternalFile(calfile);
		m_dlog->DLogTestMessage(1, "Restore EEPROM Cal data from file %s for slot %d", calfile, cage_relative_slot);

			if (pDpin96 != 0)  
			{
				delete pDpin96;
  		}

			m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, "Restore data to EEPROM Done", "");
	}	
	catch (CSCErrorException  &e)
	{
     cout << "  Error in Restore data to EEPROM method"<<e.getMessage().c_str() << endl;
		 cout << "  Error in Restore data to EEPROM method"<<e.getInternalMessage().c_str() << endl;
		 throw;
	}
	catch (exception  &e)
	{
     
		 cout << "Error in restore method " << e.what()<< endl;
		 throw;
	}
	}  // for i

	return true;	
}

void CSCScanRWaveWrapper::registerTask()
{
}

int CSCScanRWaveWrapper::runTask()
{
   int resultPass  = 0;

   const char* taskName = "DPIN96 Scan Reflected Wave";
   std::vector<int> vSlot;
   int iSlot;

   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
      // React on missing slot information (theoretically, this cannot happen)
      m_dlog->useRegistry(localRegistry);
      m_dlog->DLogTestTitle(taskName);
      return keTR_ABORTED;
   }

   m_dlog->DLogTestTitle(taskName);

   CSCScanReflectedWave myTask;

//      try
//      {
         myTask.Test();

//      catch (CSCErrorException  &e)  { // THROW_FORMAT 
//         cerr << e.getMessage().c_str();
//         cerr << e.getInternalMessage().c_str();
//         return keTR_ABORTED;
//      }
//      catch (exception  &e)  { // run-time library
//         cerr << e.what() << endl;
//         return keTR_ABORTED;
//      }
//      catch (teTaskResult tr) // User aborts
//      {
//         return tr;
//      }
//   }

   return keTR_PASSED;
}

