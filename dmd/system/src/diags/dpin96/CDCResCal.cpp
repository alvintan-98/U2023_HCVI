//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCResCal.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describe Vref calibration for DPIN128 board
//             
//
// 12/29/03 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include "dcTaskBase.h"
#include "CDCResCal.h"
#include "CDCCalUtil.h"
#include "UtilImpl.h"

using namespace std;

static const char *ResNames[] = { "R0", "R1", "R2", "R3", "R4", "R5", "R6", "R7" };

//---------------------------------------------------------------------------
// class CDCVrefCal
//---------------------------------------------------------------------------
//##ModelId=4011B7EF019C

CSCDCResCal::CSCDCResCal(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM, 
      CTaskBase *task)
{
   dpin   = _dpin;
   extDMM = _extDMM;
   m_DCInterface = task;
   m_calUtil = new CSCDCCalUtil();
   m_calUtil->set_name("DCResCal");
   m_calUtil->set_desc("Measure and store to NVM values of eight Cal Resistors.");
//   extDMM->dmdFResConfig();
}

// dtor
CSCDCResCal::~CSCDCResCal()
{
   delete m_calUtil;
}

//---------------------------------------------------------------------------
int CSCDCResCal::calibrate(int&testID)
{
   const int resRanges[8] = {1200000, 300000, 75000, 19000, 4700, 1172, 293, 74}; // +20% 
   // The following array contains the appropriate eRng enum value (from
   // DMDMeterInterface.h) corresponding to each of the values in the above
   // "resRanges" array.  It will choose a DMM resistance range greater than
   // or equal to the expected resistor value.  Note: the resRanges array
   // already has a +20% tolerance built-in, and that is subtracted out when
   // choosing the rangeSelect value, because the DMM has a 10% over-range
   // capability.
   const eRrng rangeSelect[8] = {
     //  1Meg,    249K,       62K,       16K,      3.9K,    1K,      255,     64   (Nominal values)
     oneMOhm, oneMOhm, hundredKOhm, hundredKOhm, tenKOhm, oneKOhm, oneKOhm, hundredOhm};
   char ss[100];
   teTaskResult overallResult = keTR_PASSED;
   int i, ret;


   m_calUtil->set_test_mode(CAL);
   if (previewOnly())
       return keTR_PASSED;

   //AddLine("Res: calibrate...");
   adcDisconnect();
   dpin->setCalBusFS(VP_ALL_CH, false);    // disconnect all ch
   dpin->setPPmuBankRelays(false, 0xFF);
   dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
   dpin->setBPCalBusRelay(true);     // connect CalBus to DmdCalBus (i.e. to ext DMM)
   for (i=0; i<8; i++) 
   {
      m_calUtil->set_details(ResNames[i]);
      dpin->setCalResRelays(true, 1<<i/*resID*/);   // connect resistor i
      if (i<2)
      {
			CSCUtilImpl::DMD_wait( ( 20.0e-06 ) * ( 2.0 - double(i) ) );
      }
      double NPLCycles[5] = {0.02, 0.2, 1, 10, 100};
      // Set resolution / accuracy to "n" power line cycles.  BJW, 2005-JUL-08.
      // This configures the meter for 4-wire ohms, and sets the requested
      // range.  # samples==1
      extDMM->confResRng(rangeSelect[i], 1);

		CSCUtilImpl::DMD_wait(10.0e-06);
      if (i == 0)
      {
         // Use extra precision to measure the 1M resistor.
         extDMM->setNPLC(FRes, NPLCycles[4]);
      }
      else
      {
         // Use 10 Power Line cycles per measurement.
         extDMM->setNPLC(FRes, NPLCycles[3]);
      }
		CSCUtilImpl::DMD_wait(10.0e-06);
      double r = extDMM->measRes();
//      bool pass;
      stringstream comment;
      comment << "Measure and store CalRes[] values, resRange["<< i <<"] ";
      bool pass_resRange = m_DCInterface->m_dlog->DLog(testID++, comment.str().c_str(), r, 0.666*resRanges[i] , resRanges[i], U_Ohms, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT) ;
      if (!pass_resRange /*r > resRanges[i] || r < 0.666*resRanges[i]*/)
      {
          R[i] = dpin->getNvm()->getCalRes(static_cast<pate::IRangeSelect>(i));
          sout << "RES_CAL_ERROR: The Value for R[" << i << "] is out of limit and WILL NOT BE stored!" << endl;

          ret = keTR_FAILED;

//          pass = false;
          overallResult = keTR_FAILED;
      }
      else
      {

          R[i] = r;
          ret = keTR_PASSED;
//          pass = true;
      }

//      sout << setprecision(7);
//      sout << "R[" << i << "]= " << R[i] << endl;
//      m_DCInterface->LogMessage(sout, (overallResult == keTR_PASSED) ? keDCLOG_PASS : keDCLOG_FAIL);
      
      // Report Measurement Result to SMC
      ret = m_DCInterface->ReportMsrmntResult((teTaskResult)ret);

      if(ret == keCMD_REPEAT_MEASUREMENT)
      {
          i--;
      }
      else if(ret == keCMD_STOP  ||  ret == keCMD_MAX_FAIL)
      {
          break;
      }

      dpin->setCalResRelays(false, 1<<i/*resID*/);  // disconnect resistor i
   }

   dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
   dpin->setBPCalBusRelay(false);       // disconnect CalBus from DmdCalBus

   if(ret == keCMD_STOP  ||  keCMD_STOP == m_DCInterface->CheckState())
   {
       return keTR_ABORTED;
   }
   else if(ret == keCMD_MAX_FAIL)
   {
       return keTR_FAILED;
   }

    // For Resistor cal, we will automatically commit cal values in the
    // event that it passed.  We only query the user if cal failed.
   // we dont want to prompt the user; cal resistor values always commited as per Ted mk
    int commit;
    //    if (overallResult == keTR_PASSED)
    //    {
       commit = keCommit_COMMIT;
//     }
//     else
//     {
//        commit = m_DCInterface->AskCommit("Commit Resistor Cal Values to EEPROM?");
//     }

    switch (commit) 
    {
        case keCommit_CANCEL:
                // We're at the end of cal anyway, so cancel behavior is
                // just the same as "do not commit".
        case keCommit_NOTCOMMIT:    
             m_DCInterface->m_dlog->DLogTestMessage(1, "Resistor cal data NOT committed\n");
             break;
        case keCommit_COMMIT_ON_PASS:
             if (overallResult != keTR_PASSED)
             {
                m_DCInterface->LogMessage("Resistor cal data NOT committed\n", keDCLOG_ALL);
                break;
             }
             // else drop through to COMMIT
        case keCommit_COMMIT:
             dpin->storeCalResValues(R);
             dpin->getNvm()->setResCalibrated(overallResult == keTR_PASSED);
             dpin->getNvm()->set_eeprom();
//             m_DCInterface->m_dlog->DLogTestMessage(1, "Resistor cal data committed\n");
             break;
        default:
                // Theoretically impossible:
            m_DCInterface->LogMessage("Unknown commit command received\n", keDCLOG_ALL);
            break;
    }

   return overallResult;
}

