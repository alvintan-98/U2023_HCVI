/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/


/*------------------------------------------------------------------------------
 *
 * FILE   
 *     taskDpin96Cal.cpp
 *
 *
 * ABSTRACT
 *
 *     This file constains the wrapper classes for the Diamond diags.
 *
 *
 * TABLE OF constENTS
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
#include <set>
#include <vector>
#include <map>
#include "CDPIN96PipelineCal.h"
#include "CDCExtCal.h"
#include "CDCGndLevelCal.h"
#include "CDCDacCmpLevelCalParallel.h"
#include "CDCLevelFV16Cal.h"
#include "CDCPpmuCalMV.h"
#include "CDCPpmuCalFI.h"
#include "CDCPpmuCalMI.h"
#include "CDCPpmuCalMI_Comp.h"
#include "CSCPathResistanceCal.h"
#include <unistd.h>                     // usleep()
#include <fstream>                      // ofstream, ifsream
#include "CDCDmmLevelChar.h"

#include "taskDpin96Cal.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
//</SPR_128261>

#include "TestIDRegistry_cal.h"

using namespace std;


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


static CSCDPIN96CardImp * newDpin96CardImp(unsigned int uiSlot)
{
   static CSCDPIN96CardImp *dpin96;
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
      if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
        if (uiSlot == itr->second.get_m_slot())  {
           dpin96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), uiSlot, "");
           return dpin96;
           }
      }
   }

   // Caller must delete the CSCDPIN96CardImp when finished.
   return dpin96;

}

void CSCPipeCalWrapper::registerTask()
{
}

int CSCPipeCalWrapper::runTask()
{
   teTaskResult result;
   int resultPass = 0;
   int resultFail = 0;

   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.empty())
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Pipeline Cal";
   m_dlog->DLogTestTitle(taskName); 
 
   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  // TODO:  this is just a placeholder at the moment...
		  //SPEconstroller *EGctrl = new SPEconstroller() ;

		  CSCDPIN96PipelineCal   *myCal =
		new CSCDPIN96PipelineCal(/*EGctrl,*/ myDpin96, this, iSlot) ;

		  // true == display the shmoo plot, false == don't display
		  bool ret = myCal->RunCal(true);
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

void CSCPipeVerWrapper::registerTask()
{
}

int CSCPipeVerWrapper::runTask()
{
   teTaskResult result;
   int resultPass = 0;
   int resultFail = 0;

   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.empty())
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Pipeline Verify";
   m_dlog->DLogTestTitle(taskName); 
 
   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  // TODO:  this is just a placeholder at the moment...
		  //SPEconstroller *EGctrl = new SPEconstroller() ;

		  CSCDPIN96PipelineCal   *myCal =
		new CSCDPIN96PipelineCal(/*EGctrl,*/ myDpin96, this, iSlot) ;

		  // true == display the shmoo plot, false == don't display
		  bool ret = myCal->RunVerify(true);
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

// This function is called from a mandatory task in Dpin96 Cal which will be executed at the begining of the Cal flow.
// This func delete the cal file for the specified slot. 
// The files are located in:  /opt/ltx_nic/calfiles/CalSetDPIN96_Mx_Sxx_SN1131111.dat. and CalSetDPIN96_Mir_Mx_Sxx_SN1131111.dat
// This will force the cal files to be regenrated (when the cal gets read again) from the eeprom and stay in sync with eeprom. 
void CSCInitCalFilesWrapper::registerTask()
{
}
int CSCInitCalFilesWrapper::runTask()
{
   teTaskResult result;
   int resultPass = 0;
   int resultFail = 0;

   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
 
   if(vSlot.empty())
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("Init Cal Files");
 
   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
     iSlot = vSlot[i];
     DiagSupportLib::SetSlotNumber(iSlot);
	   
     try {
       CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
       myDpin96->getNvm()->removeCalFile(); //this will remove the cal files.
       m_dlog->DLogPassMessage(iSlot, 0, 0, "Cal Files removed.", "");

       if (myDpin96 != 0)  {
         delete myDpin96;
         myDpin96 = 0;
       }
     }   // try
     catch (CSCErrorException  &e)  {
       cerr << e.getMessage().c_str();
       cerr << e.getInternalMessage().c_str();
     }
     catch (exception  &e)  {
       cerr << e.what() << endl;
     }
   }
   result = keTR_PASSED;
   return(result);
}

void CSCExtDcCalWrapper::registerTask()
{
}
int CSCExtDcCalWrapper::runTask()
{
   teTaskResult result;
   int resultPass = 0;
   int resultFail = 0;


   // Get Slot of the board being tested
   std::vector<int> vSlot;
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.empty())
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "External DC Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);
	   
	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			  m_dlog->DLogFailMessage(iSlot, 0, 0, "External DC Cal", "Invalid Part Number or FPGA Revision");
		  }

		  CSCDCExtCal *myCal = new CSCDCExtCal(myDpin96, this, iSlot);

		  teTaskResult current_result = myCal->RunExternalDCCal();
		  if (current_result == keTR_PASSED)
		  {
		      ++resultPass;
		  }
		  else if (current_result == keTR_FAILED)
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


void CSCExtDcVerifyWrapper::registerTask()
{
}

int CSCExtDcVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;
   teTaskResult result1;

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

   const char* taskName = "External DC Verify";
   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle(taskName); 
   
   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);


	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCExtCal *myVer = new CSCDCExtCal(myDpin96, this, iSlot);

		  result1 = myVer->RunExternalDCVerify();
			
		  if (result1 == keTR_PASSED)
			  ++resultPass;
		  if (result1 == keTR_FAILED)
			  ++resultFail;
		  if (myVer != 0)  {
			 delete myVer;
			 myVer = 0;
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



void CSCDcGndLevelCalWrapper::registerTask()
{
}

int CSCDcGndLevelCalWrapper::runTask()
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
   m_dlog->DLogTestTitle("DC Gnd Level Cal");

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			 m_dlog->DLogFailMessage(iSlot, 0, 0, 0, "Invalid Part Number or FPGA Revision");
		  }

		  double   DUT_GND[NUM_CH_D96];

		  CSCDCGndLevelCal *myCal = new CSCDCGndLevelCal(myDpin96, this);

		  // we ignore the values returned by Run(DUT_GND)
		  int ret = myCal->Run(DUT_GND);
		  if (!ret)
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



void CSCDcComparatorCalWrapper::registerTask()
{
}

int CSCDcComparatorCalWrapper::runTask()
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
   const char* taskName = "DC Comparator Cal";
   m_dlog->DLogTestTitle(taskName); 

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);
	   
	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		 if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		 }

		  CSCDCDacCmpLevelCalParallel *myCal =
			 new CSCDCDacCmpLevelCalParallel(myDpin96, this, CAL);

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


void CSCDcComparatorVerifyWrapper::registerTask()
{
}

int CSCDcComparatorVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;
   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Comparator Verify";
   m_dlog->DLogTestTitle(taskName); 

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCDacCmpLevelCalParallel *myCal =
			 new CSCDCDacCmpLevelCalParallel(myDpin96, this, VER);

		  ret = myCal->Run();
		  if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
  
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;

}


void CSCDcDriverCalWrapper::registerTask()
{
}
int CSCDcDriverCalWrapper::runTask()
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
   const char* taskName = "DC Driver Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCDCDrvLevelCal *myCal = new CSCDCDrvLevelCal(myDpin96, this);

		  myCal->setTestMode(CAL);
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


void CSCDcDriverVerifyWrapper::registerTask()
{
}
int CSCDcDriverVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Driver Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCDrvLevelCal *myCal = new CSCDCDrvLevelCal(myDpin96, this);

		  myCal->setTestMode(VER);
		  myCal->useCalValues(true);
		  ret = myCal->Run();
		  if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
    if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}



void CSCDcFV16CalWrapper::registerTask()
{
}

int CSCDcFV16CalWrapper::runTask()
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
   const char* taskName = "DC FV16 Cal";
   m_dlog->DLogTestTitle(taskName);
   
   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		 if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		 }

		  CSCDCLevelFV16Cal *myCal = new CSCDCLevelFV16Cal(myDpin96, this);

		  myCal->setTestMode(CAL);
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


void CSCDcFV16VerifyWrapper::registerTask()
{
}

int CSCDcFV16VerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC FV16 Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCLevelFV16Cal *myCal = new CSCDCLevelFV16Cal(myDpin96, this);
		  myCal->setTestMode(VER);
		  ret = myCal->Run();
		if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
   if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;

}



void CSCDcClampCalWrapper::registerTask()
{
}
int CSCDcClampCalWrapper::runTask()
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
   const char* taskName = "DC Clamp Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i<vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCDrvLevelCalParallel *myCal = new CSCDCDrvLevelCalParallel(myDpin96, this);

		  myCal->setTestMode(CAL);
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


void CSCDcClampVerifyWrapper::registerTask()
{
}
int CSCDcClampVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Clamp Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCDrvLevelCalParallel *myCal = new CSCDCDrvLevelCalParallel(myDpin96, this);

		  myCal->setTestMode(VER);
		  ret = myCal->Run();
		if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
   
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}



void CSCDcMVCalWrapper::registerTask()
{
}
int CSCDcMVCalWrapper::runTask()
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
   const char* taskName = "DC Measure Voltage Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);
	   
	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			  m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCDCPpmuCalMV *myCal = new CSCDCPpmuCalMV(myDpin96, this);

		  myCal->setTestMode(CAL);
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


void CSCDcMVVerifyWrapper::registerTask()
{
}
int CSCDcMVVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Measure Voltage Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {
	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCPpmuCalMV *myCal = new CSCDCPpmuCalMV(myDpin96, this);

		  myCal->setTestMode(VER);
		  ret = myCal->Run();
		if (ret)
			  ++resultPass;
		  else
			++resultFail;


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
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}

void CSCDcFICalWrapper::registerTask()
{
}
int CSCDcFICalWrapper::runTask()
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
   const char* taskName = "DC Force Current Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			 m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCDCPpmuCalFI *myCal = new CSCDCPpmuCalFI(myDpin96, this);

		  myCal->setTestMode(CAL);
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


void CSCDcFIVerifyWrapper::registerTask()
{
}
int CSCDcFIVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Force Current Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCPpmuCalFI *myCal = new CSCDCPpmuCalFI(myDpin96, this);

		  myCal->setTestMode(VER);
		  m_dlog->setTestID(0);
		  ret = myCal->Run();

		  if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}



void CSCDcMICalWrapper::registerTask()
{
}
int CSCDcMICalWrapper::runTask()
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
   const char* taskName = "DC Measure Current Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);
	   
	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			 m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCDCPpmuCalMI *myCal = new CSCDCPpmuCalMI(myDpin96, this);

		  myCal->setTestMode(CAL);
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

#if (MIP_TEST_ENABLE)

#if (CHARACTERIZATION_TOOL_ENABLE)
void CSCDcVenusResistorVerifyWrapper::registerTask()
{
}

int CSCDcVenusResistorVerifyWrapper::runTask()
{
   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Venus Resistor Verify";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);


   try {
      CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

      CSCDCPpmuCalMI *myCal = new CSCDCPpmuCalMI(myDpin96, this);

      myCal->setTestMode(CAL);
      ret = myCal->VenusResistorVerify();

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

   if (ret == true)  {
      result1 = keTR_PASSED;
   }
   else  {
      result1 = keTR_FAILED;
   }
   return(result1);

}


void CSCDcPpmuVForceVerifyWrapper::registerTask()
{
}

int CSCDcPpmuVForceVerifyWrapper::runTask()
{
   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC PMU Force Voltage Verify";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);


   try {
      CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

      CSCDCPpmuCalMI *myCal = new CSCDCPpmuCalMI(myDpin96, this);

      myCal->setTestMode(CAL);
      ret = myCal->PpmuVForceVerify();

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

   if (ret == true)  {
      result1 = keTR_PASSED;
   }
   else  {
      result1 = keTR_FAILED;
   }
   return(result1);

}
#endif  // CHARACTERIZATION_TOOL_ENABLE

void CSCDcMIPerformWrapper::registerTask()
{
}

int CSCDcMIPerformWrapper::runTask()
{
   teTaskResult result1;
   bool          ret;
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
   const char* taskName = "DC MI Performance Verify";
   m_dlog->DLogTestTitle(taskName);
 
   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
           CSCTesterMode  *tmode = CSCTesterMode::getInstance();

           if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
              m_dlog->DLogFailMessage(iSlot, 0, 0, "", "Simulation mode");
              resultFail++;
              break;
           }

		   CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		   CSCDCPpmuCalMI *myCal = new CSCDCPpmuCalMI(myDpin96, this);

		   myCal->setTestMode(CAL);
		   ret = myCal->MIPerformance();
           
           m_dlog->DLog(0, "", ret,true,true, U_NULL, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);			   

		   if (myCal != 0)  {
			   delete myCal;
			   myCal = 0;
		   }
		   if (myDpin96 != 0)  {
			   delete myDpin96;
			   myDpin96 = 0;
		   }
		   if (ret)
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
#endif  // MIP_TEST_ENABLE

void CSCDcMIVerifyWrapper::registerTask()
{
}
int CSCDcMIVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Measure Current Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCPpmuCalMI *myCal = new CSCDCPpmuCalMI(myDpin96, this);

		  myCal->setTestMode(VER);
		  ret = myCal->Run();
		  if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}


void CSCDcCompMICalWrapper::registerTask()
{
}

int CSCDcCompMICalWrapper::runTask()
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
   const char* taskName = "DC Comparator Measure Current Cal";
   m_dlog->DLogTestTitle(taskName);

   for(unsigned int i = 0; i< vSlot.size(); ++i)
   {
	   int iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);
	   
	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			  m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCDCPpmuCalMI_Comp *myCal = new CSCDCPpmuCalMI_Comp(myDpin96, this);

		  myCal->setTestMode(CAL);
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


void CSCDcCompMIVerifyWrapper::registerTask()
{
}
int CSCDcCompMIVerifyWrapper::runTask()
{
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;

   teTaskResult result1;
   bool          ret;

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
   const char* taskName = "DC Comparator Measure Current Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size();++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

		  CSCDCPpmuCalMI_Comp *myCal = new CSCDCPpmuCalMI_Comp(myDpin96, this);

		  myCal->setTestMode(VER);
		  ret = myCal->Run();
		  if (ret)
			  ++resultPass;
		  else
			++resultFail;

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
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}

void CSCDcResetEEPROMWrapper::registerTask()
{
}
int CSCDcResetEEPROMWrapper::runTask()
{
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
   const char* taskName = "Reset EEPROM constents";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);


   try {
      CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

      {
	if ( GetAnswer("You are about to erase all calibration data from eeprom, are you sure you want to do this?",
		keDlgType_YESNO, keDC_YES) == keDC_YES ) 
				myDpin96->getNvm()->storeDefaults();
      }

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

   return(keTR_PASSED);

}


void CSCFactoryDeskewCalToMainDeskewCal::registerTask()
{
}

int CSCFactoryDeskewCalToMainDeskewCal::runTask()
{
   // Get Slot of the board being tested
   int iSlot(0);
   int result = keTR_PASSED ;
   DeskewDriveStruct localDrvStruct;
   DeskewCompareStruct localExpStruct;
   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Recover Factory Deskew Cal";
   m_dlog->DLogTestTitle(taskName);

   try {
	CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
	myDpin96->getNvm()->getDeskewDriveCalData(localDrvStruct);
	myDpin96->getNvm()->setDeskewDriveCalData(localDrvStruct);
	myDpin96->getNvm()->getDeskewExpectCalData(localExpStruct);
	myDpin96->getNvm()->setDeskewExpectCalData(localExpStruct);
	myDpin96->getNvm()->set_eeprom();
	if (myDpin96 == 0)  {
		result = keTR_FAILED ;
	}else{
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
   return(result);
}

void CSCDcFileToEEPROMWrapper::registerTask()
{
}
int CSCDcFileToEEPROMWrapper::runTask()
{
   int result = keTR_PASSED ;
   int resultPass = 0;
   int resultFail = 0;
   // Get Slot of the board being tested
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   int iSlot(0);
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "File to EEPROM";
   m_dlog->DLogTestTitle(taskName);

   DiagSupportLib::SetSlotNumber(iSlot);
   for (int i = 0; i < vSlot.size(); ++ i) {

	iSlot = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

   try {
      CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);

      {
          {
              bool ret = m_dlog->DLog(
                  0,
                  "File to EEPROM",
                  myDpin96->getNvm()->loadFromFile(),
                  true,
                  true,
                  U_INT,
                  "",
                  DiagSupportLib::GetSlotNumber(),
                  TR_NO_INT);
              
		if (ret){
			++resultPass;
			myDpin96->getNvm()->set_eeprom();
		}
		else
			++resultFail;
         }
      }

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


void CSCDcEEPROMToFileWrapper::registerTask()
{
    /*Register("EEPROM to File",
          keTSKTYPE_CALIBRATION,
          // serial number:
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "Transfer cal data from EEPROM to disk file.  The file is selected based on hostname, slot number, encoded in the file name.");
    DeclareTargetType(csc::keInstrumentType_DPin96);*/
}

int CSCDcEEPROMToFileWrapper::runTask()
{
   int result = keTR_PASSED ;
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
   const char* taskName = "EEPROM to file";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	iSlot = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

	try {
      	CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
      
      	{
		bool ret = m_dlog->DLog(
	              0,
        	      "EEPROM to file",
	              myDpin96->getNvm()->saveToFile(),
        	      true,
	              true,
        	      U_INT,
	              "",
        	      DiagSupportLib::GetSlotNumber(),
	              TR_NO_INT);
          
		if (ret)
			++resultPass;
		else
			++resultFail;
	      }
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


void CSCDcDmmLevelCharWrapper::registerTask()
{
}
int CSCDcDmmLevelCharWrapper::runTask()
{
   int result1;
   bool ret;
   int resultPass = 0;
   int resultFail = 0;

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
   const char* taskName = "DMM Level Char";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size(); ++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);

	   try {
           CSCTesterMode  *tmode = CSCTesterMode::getInstance();

           if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
              m_dlog->DLogFailMessage(iSlot, 0, 0, "", "Simulation mode");
              resultFail++;
              break;
           }
		   CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		   CSCDCDmmLevelChar *myCal = new CSCDCDmmLevelChar(myDpin96, this);
#if 0
		   void *myCal = 0;
#endif

		   // TODO:  Finish migrating DMM Level char into SPE constroller rev 2.
		   //myCal->setTestMode(VER);
		   ret = myCal->Run();

		   if (myCal != 0)  {
			   delete myCal;
			   myCal = 0;
		   }
		   if (myDpin96 != 0)  {
			   delete myDpin96;
			   myDpin96 = 0;
		   }
		   if (ret)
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



#if 0
class CSCDispLimitsWrapper: public CTaskBase ;
#endif

//*************************************************

void CSCSysCalWrapper::registerTask()
{
}
int CSCSysCalWrapper::runTask()
{
   int result1 = -1;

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
   const char* taskName = "DPIN96 AC Cal";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);


   try {

      string pathname;
      string filename = "syscal.csh";
      char command[256];
      if (getenv("DMD") == 0)  {
         pathname = "/usr/dmd/system";
      }
      else  {
         pathname = getenv("DMD");
      }
      pathname = pathname + "/sys/syscal/" + filename;
      sprintf(command, "%s %d \n", pathname.c_str(), iSlot);

      m_dlog->DLogTestMessage(1, "Launching AC Cal system task.  Please stand by..." );
      m_dlog->DLogTestMessage(1, "*** AC Cal load board is required for this task *** " );
      // The 2nd argument specifies what return value will indicate PASS.
      // In our case, 0 (zero) is interpreted by this wrapper func as PASS.
      result1 = (int)CallExternalAPI(command, 0);


   }   // try
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();

   m_dlog->DLogFailMessage(iSlot, 0, 0, DiagSupportLib::GetExternalName(), e.getMessage().c_str());
   m_dlog->DLogFailMessage(iSlot, 0, 0, DiagSupportLib::GetExternalName(), e.getInternalMessage().c_str());

     result1 = keTR_ABORTED;
     throw;
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;

   m_dlog->DLogFailMessage(iSlot, 0, 0, DiagSupportLib::GetExternalName(), e.what());

     result1 = keTR_ABORTED;
     throw;
   }

   invalidateCache(iSlot);
   return result1;

}


void CSCAcVerifyWrapper::registerTask()
{
}
int CSCAcVerifyWrapper::runTask()
{
   int result1 = -1;

   // Get Slot of the board being tested
   int iSlot(0);
   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "DPIN96 AC Verify";
   m_dlog->DLogTestTitle(taskName);

   try {

      string pathname;
      string filename = "acVerify.csh";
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
      sprintf(command, "%s %d %f %f \n", pathname.c_str(), iSlot, guardBandLow, guardBandHigh );  //SPR 161389

      m_dlog->DLogTestMessage(1, "Launching AC Verify system task.  Please stand by..." );
      m_dlog->DLogTestMessage(1, "*** No load board is allowed during AC Verify *** " );
      // The 2nd argument specifies what return value will indicate keTR_PASSED.
      // In our case, 0 (zero) is interpreted by this wrapper func as keTR_PASSED.
      result1 = (int)CallExternalAPI(command, 0);


   }   // try
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();

     m_dlog->DLogFailMessage(iSlot, 0, 0, DiagSupportLib::GetExternalName(), e.getMessage().c_str());
     m_dlog->DLogFailMessage(iSlot, 0, 0, DiagSupportLib::GetExternalName(), e.getInternalMessage().c_str());

     result1 = keTR_ABORTED;
     throw;
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;

   m_dlog->DLogFailMessage(iSlot, 0, 0, DiagSupportLib::GetExternalName(), e.what());

     result1 = keTR_ABORTED;
     throw;
   }

   invalidateCache(iSlot);
   return result1;

}


void CSCDpin96TMS_Wrapper::registerTask()
{
}
int CSCDpin96TMS_Wrapper::runTask()
{
	teTaskResult result1 = keTR_PASSED;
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
	const char* taskName = "Dpin96 TMS Test";//There is no such name in local registry
	m_dlog->DLogTestTitle(taskName);
	
   for (int i = 0; i < vSlot.size(); ++ i) {

       iSlot = vSlot[i];
       DiagSupportLib::SetSlotNumber(iSlot);
       
       {
           m_dlog->DLogFailMessage(iSlot, 0, 0, "", "This test is not implemented yet");;
           ++resultFail;
           break;
       }
       
       try {

          string pathname;
          string filename = "tms_test.csh";
          char command[256];
          if (getenv("DMD") == 0)  {
             pathname = "/usr/dmd/system";
          }
          else  {
             pathname = getenv("DMD");
          }
          pathname = pathname + "/sys/TMS_Test/" + filename;
          sprintf(command, "%s %d \n", pathname.c_str(), iSlot);
     
          m_dlog->DLogTestMessage(1, "Launching dpin96 TMS test system task.  Please stand by... \n");
          m_dlog->DLogTestMessage(1, "*** No load board is allowed during this test *** \n");

          // The 2nd argument specifies what return value will indicate PASS.
          // In our case, 0 (zero) is interpreted by this wrapper func as PASS.
          result1 = CallExternalAPI(command, 0);
          
          if (result1 == keTR_PASSED)
              ++resultPass;
          else
              ++resultFail;

       }   // try
       catch (CSCErrorException  &e)  {
         cerr << e.getMessage().c_str();
         cerr << e.getInternalMessage().c_str();

         CTaskBase::Trace(e.getMessage().c_str(), keDCTRACE_TERSE);
         CTaskBase::Trace(e.getInternalMessage().c_str(), keDCTRACE_TERSE);
         throw;
       }
       catch (exception  &e)  {
         cerr << e.what() << endl;

         CTaskBase::Trace(e.what(), keDCTRACE_TERSE);
         CTaskBase::Trace("\n", keDCTRACE_TERSE);
         throw;
       }

       invalidateCache(iSlot);
    }
    
    if ((resultFail + resultPass) != vSlot.size())
        result1 = keTR_ABORTED;
    if (resultFail)
        result1 = keTR_FAILED;
    else
        result1 = keTR_PASSED;

   return (int)result1;
}

void CSCPathResistanceCalWrapper::registerTask()
{
}

int CSCPathResistanceCalWrapper::runTask()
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
   const char* taskName = "DC PPMU-DUT Path Resistance Cal";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size();++ i) {

	   iSlot = vSlot[i];
           DiagSupportLib::SetSlotNumber(iSlot);


	   try {
		  CSCDPIN96CardImp * myDpin96 = newDpin96CardImp(iSlot);
		  if ( myDpin96->getFeature()->getisGoodADC() == 0 ){
			  m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Invalid Part Number or FPGA Revision");
		  }

		  CSCPathResistanceCal *myCal = new CSCPathResistanceCal(myDpin96, this);

		  myCal->setTestMode(CAL);
		  ret = myCal->Run();

		  if (ret)
			  ++resultPass;
		  else
			++resultFail;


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
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;

}


