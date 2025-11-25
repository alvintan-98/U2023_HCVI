/*******************************************************************************
 *             Copyright(C) 2006 Credence Systems Corporation                  *
 *******************************************************************************/


/*------------------------------------------------------------------------------
 *
 * FILE   
 *     taskMvnaCal.cpp
 *
 *
 * ABSTRACT
 *
 *     This file contains the wrapper classes for the Diamond diags.
 *
 *
 *
 *
 * NOTES:
 *   
 *
 * REVISION HISTORY
 *------------------------------------------------------------------------------
 * 
 *------------------------------------------------------------------------------
 * INCLUDES
 */
#include <iostream>
#include <string>
#include <sstream>
#include "CErrorException.h"

#include "CSCInstrumentTypes.h"

#include "taskMvnaCal.h"

using namespace std;

void CSCDpin96RFMultiCalWrapper::registerTask()
{
    Register("RF Multical",
          keTSKTYPE_CALIBRATION,
          // serial number:
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "Launch the GUI control panel for RF Multical.  You must look there for pass/fail results; the SMC will always report pass.");
    DeclareTargetType(csc::keInstrumentType_RFI);  //"MVNA");

    // This task does not call ReportMsrmntResult().
    DisableFlowControl();

}
int CSCDpin96RFMultiCalWrapper::runTask()
{
   int result1 = -1;

   // Get Slot of the board being tested
   int iSlot;
   if(!GetTargetLocation(&iSlot))
   {
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }

   try {

      string pathname;
      string filename = "multical.csh";
      char command[256];
      if (getenv("DMD") == 0)  {
         pathname = "/usr/dmd/system";
      }
      else  {
         pathname = getenv("DMD");
      }
      pathname = pathname + "/sys/RFCalDiag/" + filename;
      sprintf(command, "%s %d \n", pathname.c_str(), iSlot);
 
      Trace("Launching RF Multical system task.  Please stand by... \n",
            keDCTRACE_TERSE);
      Trace("*** RF Cal load board is required for this test *** \n",
            keDCTRACE_MODERATE);
      result1 = (int)CallExternalAPI(command, 0);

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

   return result1;

}

