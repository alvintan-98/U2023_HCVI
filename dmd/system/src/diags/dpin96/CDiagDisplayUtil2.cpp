//*****************************************************************************
//
// Revision Information
//
//*****************************************************************************
//
// $Workfile: CDiagUtil2.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:    1.0
//
// Date:       Aug 24, 2005
//
// Author:        B. White
//
// Description:   This module contains reuseable utility functions which support
//             the various diagnostics.  It is intended for use with
//             SPE controller rev 2.
//
//
//_____________________________________________________________________________
//
// CSCDiagUtil.cpp


#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include "CDiagDisplayUtil2.h"


#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif

/********************************************************************
 */

using namespace std;

using namespace CSC::Diag;

////////////////////////////////////////////////////////////////////////////////
//
// CSCDcRefDiagController::CompareDcData2( )
//
// Description: This will display the result for DC Voltage measurements
//
//
//
// Arguments:
//    INPUT:   string regName - register offset name, slot num
//          string unit    - data value written
//          int expectData - data value expected (masking included)
//          int actualData - actual data read
//          double vHiLimit- HW specification hi limit
//          double vLoLimit- HW specification low
//          double highGB  - guardband hi limit
//          double lowGB   - guardband  low limit
//          CSCDiagControl* Control - datalog control...etc
//          int &hdrflag   - flag to keep track if header has already
//                         been displayed
//
//
//    OUTPUT:
//
//
// Return Value:  SUCCESS or FAIL status
//
// Comments: This func will be replaced by the diag controller.
//
////////////////////////////////////////////////////////////////////////////////

int CSCDiagDisplayUtil2::compareDcData2( int id,
		                                 int ch,
	                                     std::string regName,
                                         STI_UNITS unit,
                                         double expectData,
                                         double actualData,
                                         double highGB,
                                         double lowGB,
                                         double offsetAdj,
                                         double rngError,
                                         int    &hdrflag,
                                         int calVal,
                                         CTaskBase *DCInterface,
					 unsigned flag,
					 unsigned gbflag )
{

   int cResult = keCalDiagPass;
   //double difference  = 0;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;
   double noCalError      = 1; //1=no additional error
   stringstream sout;

   if( calVal ){// for calibrated values
     vHiLimit = expectData  + ( ( highGB/100.0 ) * offsetAdj );
     vLoLimit = expectData  - ( ( lowGB/100.0  ) * offsetAdj );
   }
   else{//no cal values

     noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values

   //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
   vHiLimit = ((expectData) + ((abs ((expectData) * rngError) + (noCalError * offsetAdj))) + (((highGB - 100.0)/100.0) * offsetAdj));
   vLoLimit = ((expectData) - ((abs ((expectData) * rngError) + (noCalError * offsetAdj))) - (((lowGB  - 100.0)/100.0) * offsetAdj));

   }

#  ifdef ADC_9_TO_10_5_CHANGE
   if (flag) {
      vLoLimit = 8.38;
   }
#  endif /* ADC_9_TO_10_5_CHANGE */


   //difference = actualData - expectData;
   //need to determinr pass/fail........failing bit etc
   cResult = DCInterface->m_dlog->DLog(id, regName.c_str(), actualData, vLoLimit, vHiLimit, unit, "", DiagSupportLib::GetSlotNumber(), ch)
		  ? keCalDiagPass : keCalDiagFail;


  return cResult;
}


int CSCDiagDisplayUtil2::compareDcData2( int id,
		                                    int ch,
	                                        std::string regName,
                                            STI_UNITS unit,
                                            double expectData,
                                            double actualData,
                                            double highGB,
                                            double lowGB,
                                            double offsetAdj,
                                            double rngError,
                                            int    &hdrflag,
                                            CSC::Diag::teUseCalValues calVal,
                                            CTaskBase *DCInterface)
{
   int cResult = keCalDiagPass;

   cResult = compareDcData2( id, ch, regName, unit, expectData,
      actualData, highGB, lowGB, offsetAdj, rngError,
      hdrflag,
      (calVal==CSC::Diag::keUseCalYes) ? 1 : 0,
      DCInterface);

  return cResult;
}


















////////////////////////////////////////////////////////////////////////////////
//
// CSCDiagDisplayUtil2::compareRegData2( )
//
// Description: This Functi| SDC_LPE_OFFSETon will compare actual data with expect data for
//             register testing.expectData
//             The exect, actual data will be displayed to output(if enabled).
//             A pass or fail will be determined & dislayed for set of data.
//
//
//
// Arguments:
//    INPUT:   CSCRegInfo   reg  - register offset value
//             string regName - register offset name, slot number
//             int write_data - data value written
//             int expect_data   - data value expected (masking included)
//             int actual_data   - actual data read
//             CSCDiagControl* Control - datalog control...etc
//             int &hdrflag   - flag to keep track if header has already
//                         been displayed
//
//
//    OUTPUT:
//
//
// Return Value:  SUCCESS or FAIL status
//
// Comments: This func will be replaced by the diag controller.
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=405B4634018C
int CSCDiagDisplayUtil2::compareDPRegData(int id,
	                                RegisterDescriptor   reg,
                                    string regName,
                                    csc::UINT32 write_data,
                                    csc::UINT32 expect_data,
                                    csc::UINT32 actual_data,
                                    int &hdrflag,
                                    CTaskBase *DCInterface,
									int ch)

{
   //need to get datalog control from outside func
   int cResult = keCalDiagPass;

   //need to determine pass/fail........failing bit etc

   cResult = DCInterface->m_dlog->DLog(id, regName.c_str(), (int)actual_data, (int)expect_data, (int)expect_data, U_HEX32, "", DiagSupportLib::GetSlotNumber(), ch)
		  ? keCalDiagPass : keCalDiagFail;

   return cResult;
}



////////////////////////////////////////////////////////////////////////////////
//
// CSCDiagDisplayUtil2::CompareTempData( )
//
// Description: This will display the result for PE TEMPERATURE measurements
//
//
//
// Arguments:
//    INPUT:   string regName - register offset name, slot num
//             string unit    - data value written
//             int expectData - data value expected (masking included)
//             int actualData - actual data read
//             CSCDiagControl* Control - datalog control...etc
//             int &hdrflag   - flag to keep track if header has already
//                            been displayed
//
//
//    OUTPUT:
//
//
// Return Value:  SUCCESS or FAIL status
//
// Comments: This func will be replaced by the diag controller.
//
////////////////////////////////////////////////////////////////////////////////

int CSCDiagDisplayUtil2::compareTempData(int id,
	                                      int ch,
                                          std::string regName,
                                          STI_UNITS unit,
                                          double expectData,
                                          double actualData,
					  double highGB,
					  double lowGB,
                                          double lowLimit,
                                          double hiLimit,
                                          CTaskBase *DCInterface,
					  unsigned gbflag )
{
   int cResult = keCalDiagPass;
   stringstream  sout;
   double vHiLimit        = 0.0;
   double vLowLimit        = 0.0;
   double  difference = actualData - expectData;

   vHiLimit  =  expectData  + ( ( highGB/100.0 ) * fabs ( hiLimit - expectData ) );
   vLowLimit =  expectData  - ( ( lowGB/100.0  ) * fabs ( lowLimit - expectData ) );

   if (::isnan( actualData )){
      cResult = keCalDiagFail;
   }

   cResult = DCInterface->m_dlog->DLog(id, regName.c_str(), actualData, vLowLimit, vHiLimit, unit, "", DiagSupportLib::GetSlotNumber(), ch)
		  ? keCalDiagPass : keCalDiagFail;

   return cResult;
}



