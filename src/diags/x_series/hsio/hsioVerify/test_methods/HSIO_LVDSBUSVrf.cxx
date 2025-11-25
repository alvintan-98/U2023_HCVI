////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HSIO_LVDSBUSVrf.cxx
//
// Purpose: Contains HSIO LVDSBUS Vrf definition.
//
// History:
//          2011/07/21 armkhach      SPR 136202 Added HSIO_LVDSBusEyeVerify_Test method
//                                              to use it in unison
//          2010/05/25 Adel Sawaya.  Rev. 1.0  Created
//
/////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_LVDSBUSVrf.hxx"
#include "HsioDcvLibrary.hxx" // for getPinNumberOnCard()

#include "hsioRegistry_vrf.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "DcvDlogControl.h"             // for DCV::DcvDlogControl::GetDlogLevel()
#include <sstream>

// The Eye centers are read from the HW (which should have been set by setFreq).
// The Eye centers are then verified to be passing with a minimum solid pass on both side of the eye.
// The minimum is defined in MIN_MARGIN_VRF.

boolean HSIO_LVDSBUSVrf::getEyeCenters(LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis){
	int lap;
	char  rStr[256];
	int slot = 0, rb = 0;;
	int SD_TX_PHASE_REQUEST=0;// bit0
	int SD_PHASE_REQUEST_Mask=0x1FF;
	int SD_RX_PHASE_REQUEST=12; //bit12 is the start of the phase

	pinInfoByLapis.Start();

	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 lapis 
		int32 hsioChan = currPin.GetTCResource(1);
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.

		//	snprintf (rStr,sizeof(rStr),"Dumping the cal file for Slot %d Lapis %d. 	lvdsData.m_in = %d	lvdsData.m_out = %d", slot, lap, lvdsData.m_in,lvdsData.m_out  );
		//	tester->DLogTestMessage(0, rStr); 

		if ( _isDrive){
			rb =tr_read_int (TPA_0, SDCMCSR, currPin, 0) ;  //fmt16
			dataTbl[lap].eyeCenter= (rb>> SD_TX_PHASE_REQUEST)& SD_PHASE_REQUEST_Mask;
			snprintf (rStr,sizeof(rStr)," Slot %d Drive Lapis %d. Cal = %d, rb = 0x%x", slot, lap, dataTbl[lap].eyeCenter, rb);
			//	dataTbl[lap].eyeCenter=120;  // experimental. Need to remove
		}
		else{
			rb =tr_read_int (TPA_0, SDCMCSR, currPin, 0) ;  //fmt16
			dataTbl[lap].eyeCenter= (rb>> SD_RX_PHASE_REQUEST) & SD_PHASE_REQUEST_Mask;
			snprintf (rStr,sizeof(rStr)," Slot %d Receive Lapis %d. Cal = %d, rb = 0x%x", slot, lap, dataTbl[lap].eyeCenter, rb);
			//	dataTbl[lap].eyeCenter=134;  // experimental. Need to remove
		}
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			dataTbl[lap].eyeCenter=120; 

		tester->DLogTestMessage(0, rStr);
	}

	return true;
}


boolean HSIO_LVDSBUSVrf::checkPerLapisEye_perFreq ( LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis,
													int slot, int testID, int yStep){
	boolean testStatus = true;
	int lapisAggEye[_num_x_steps];
	std::stringstream rStr;
	int lap,chan,xStep;
	boolean isRulerPrinted=false;
	int eyeCenterArr[NUM_LAPIS_CHAN];
	int solidPass_L=0, solidPass_R=0; // number of solid pass to the left and Right of the center of the eye

	//tester->DLogTestMessage(0, "  Start per Lapis Eye Shmoo Plots...\n");
	pinInfoByLapis.Start();
	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 lapis
		int32 hsioChan = currPin.GetTCResource(1);
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.

		for (int i = 0; i <_num_x_steps ; i++)
			lapisAggEye[i] = 0;

		rStr << "Slot " << slot << " Lapis " << lap << " aggEye";

		for ( chan = 0; chan < NUM_LAPIS_CHAN; chan++){
				for( xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc)
					lapisAggEye[xStep] |= (dataTbl[lap].lvdsArray[yStep][xStep][chan] << chan);
		}

		int firstEdge=0; // Start with a none zero number
		int width = 0;
		int minWidth = 4;
		boolean stopIncr_R=true; // starting with a fail
		solidPass_L=0, solidPass_R=0; // number of solid pass to the left and Right of the center of the eye
		int adjCenter = (dataTbl[lap].eyeCenter-(_num_x_steps/2));

		for(int xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
			if ((_num_x_steps/2) ==  xStep){
				if (lapisAggEye[xStep] == 0) {
					rStr << "@";
					width++ ;
					stopIncr_R=false; // when the eyeCenter is passing then allow the right increment to happen.
				}
				else{ // If it did not pass in the middle of the Eye then force a fail
					rStr << "X";
					testStatus =false;
				}
			}
			else{
				if (lapisAggEye[xStep] == 0){
					rStr << "_";
					width++;
					if ( xStep < (_num_x_steps/2) )
						solidPass_L++; // stop incrementing the left if we are on the right  side
					else
						if (!stopIncr_R) solidPass_R++; // Need to stop incrementing the right on the first right fail.

					if ((width > minWidth) && (firstEdge == 0))
						firstEdge = xStep - minWidth;
				}
				else{
					rStr << "X";
					if ( xStep <  (_num_x_steps/2)) solidPass_L=0; // if a fail detected before the eyeCenter is reached, then reset the solid pass Left.
					else stopIncr_R=true;
				}
			}
		}
		int eyeCenter = firstEdge + (int) ((width / 2)+0.5);
		eyeCenter += adjCenter;

		eyeCenter *=_num_x_Inc;
		width *=_num_x_Inc;
		firstEdge *=_num_x_Inc;

		eyeCenter%=256;
		width%=256;
		firstEdge%=256;

		eyeCenterArr[lap]=eyeCenter;
		if ((DCV::DcvDlogControl::GetDlogLevel() == DCV::DLOG_ON) || (testStatus==false)) { // if datalog "all" or failure
			if (width > 0)
				rStr << " Meas Center = " << eyeCenter << " : Width = " << width << ", FirstEdge=" << firstEdge << ", Expected center=" << dataTbl[lap].eyeCenter;
			else
				rStr << " <no eye>";

			if(!isRulerPrinted){
				isRulerPrinted= true;
				printRuler( 24 );
			}
			tester->DLogTestMessage(0, rStr.str().c_str());
		}
		rStr.str("");
		
		testStatus &= tester->DLog(testID, "Eye Center solid pass L margin Verify", solidPass_L, MIN_MARGIN_VRF, _num_x_steps/2, U_INT, "", slot, (lap*16)+1/*1 or 17*/);
		testStatus &= tester->DLog(testID, "Eye Center solid pass R margin Verify", solidPass_R, MIN_MARGIN_VRF, _num_x_steps/2, U_INT, "", slot, (lap*16)+1/*1 or 17*/);
	}// for(pgid
	
	//tester->DLogTestMessage(0, "\n  Done per Lapis Eye Shmoo Plots...\n");
	return testStatus;		
}

namespace 
{
	bool	LVDS_DriveEn		 = false;
	bool	LVDS_CompareEn 		=  false;
	bool	LVDS_DebugFreqEn	 = false;
	bool	DataLogRaw			 = false; 
	double	LVDS_FreqStart		 = 100e+6;
	double	LVDS_FreqStop		 = 500e+6;
	double	LVDS_FreqStep		 = 100e+6;

	template<typename T>
	void LoadParam(T &paramValue, const char * ParamName, T default_value)
	{
		if (!DiagSupportLib::GetCharParameter(ParamName, paramValue))
		{
			paramValue = default_value;
		}
	}
}

CCV_STATE HSIO_LVDSBusEyeVerify_Test(int intPgid)
{
	LoadParam(LVDS_DriveEn,"LVDS_DriveEn", true);
	LoadParam(LVDS_CompareEn,"LVDS_CompareEn", true);
	LoadParam(LVDS_DebugFreqEn,"LVDS_DebugFreqEn", false);
	LoadParam(DataLogRaw,"DataLogRaw", false);
	LoadParam(LVDS_FreqStart,"LVDS_FreqStart", 100e+6);
	LoadParam(LVDS_FreqStop,"LVDS_FreqStop", 500e+6);
	LoadParam(LVDS_FreqStep,"LVDS_FreqStep", 100e+6);

	from_dcv_controller dcvData ;
	dcvData.type = DcvVerifyType; 
	dcvData.registry = localHsioRegistry_vrf ;
	EV_Pgid pg(intPgid); 
	dcvData.PinG = & pg ;
	
	dcvData.title="hsiox_vrf:LVDSBus Vrf";
	LvdsSetups LvdsParamDbg(LVDS_DriveEn, LVDS_CompareEn, LVDS_FreqStart, LVDS_FreqStop, LVDS_FreqStep, LVDS_DebugFreqEn);

	HSIO_LVDSBUSVrf LVDSEyeVrf(&dcvData, pg, DataLogRaw, LvdsParamDbg);
	return DcvTask::convertStatus( LVDSEyeVrf.runDcvTask() ) ;

}
