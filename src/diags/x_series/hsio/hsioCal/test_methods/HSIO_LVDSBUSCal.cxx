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
// Module: HSIO_LVDSBUSCal.cxx
//
// Purpose: Contains HSIO LVDSBUS Cal definition.
//
// History:
//          2010/05/25 Adel Sawaya.  Rev. 1.0  Created
//
/////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_LVDSBUSCal.hxx"
#include "HsioDcvLibrary.hxx" // for getPinNumberOnCard()
#include "HsioDCVcalData.hxx"

#include "hsioRegistry_cal.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

void HSIO_LVDSBUSCal::updateCalData(LapisLvdsData dataTbl[], int slot, evPinIterator pinInfoByLapis){
	
	int lap;
	char  rStr[256];
	HsioDCVcalData cal;
	HsioBoardCalData::lapisLvds lvdsData;
	
	pinInfoByLapis.Start();
	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 lapis 
		int32 hsioChan = currPin.GetTCResource(1);
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.
		cal.GetXML(currPin, lvdsData);
		//lvdsData.SetHardware(currPin); // This should update the tpa cash??
		
		//	sprintf (rStr,"Dumping the cal file for Slot %d Lapis %d. 	lvdsData.m_in = %d	lvdsData.m_out = %d", slot, lap, lvdsData.m_in,lvdsData.m_out  );
		//	tester->DLogTestMessage(0, rStr); 
		
		if (dataTbl[lap].good){
			sprintf (rStr,"Passed for Slot %d Lapis %d. Cal = %d", slot, lap, dataTbl[lap].eyeCenter);
			if ( _isDrive){
        if (_is4Ghz)
          lvdsData.m_in=dataTbl[lap].eyeCenter;
        else
          lvdsData.m_in64G=dataTbl[lap].eyeCenter;
			}
			else{
        if (_is4Ghz)
          lvdsData.m_out=dataTbl[lap].eyeCenter;
        else
          lvdsData.m_out64G=dataTbl[lap].eyeCenter;
			}

			cal.SetXML(currPin, lvdsData);
		}
		else{
			sprintf (rStr,"***Not Updating LVDS Eye Center for Slot %d;  Lapis %d", slot, lap);	
			tester->DLogTestMessage(0, rStr); 
		}
	}
	
}

namespace 
{
	bool	LVDS_DriveEn		 = true;
	bool	LVDS_CompareEn 		 = true;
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

CCV_STATE HSIO_LVDSBusEyeCal_Test(int intPgid)
{
	LoadParam(LVDS_DriveEn,"LVDS_DriveEn", true);
	LoadParam(LVDS_CompareEn,"LVDS_CompareEn", true);
	LoadParam(LVDS_DebugFreqEn,"LVDS_DebugFreqEn", false);
	LoadParam(DataLogRaw,"DataLogRaw", false);
	LoadParam(LVDS_FreqStart,"LVDS_FreqStart", 100e+6);
	LoadParam(LVDS_FreqStop,"LVDS_FreqStop", 500e+6);
	LoadParam(LVDS_FreqStep,"LVDS_FreqStep", 100e+6);
    
	from_dcv_controller dcvData ;
	dcvData.type = DcvCalibrationType; 
	dcvData.registry = localHsioRegistry_cal ;
	EV_Pgid pg(intPgid); 
	dcvData.PinG = & pg ;
	
	dcvData.title="hsiox_cal:LVDSEye Cal";
	LvdsSetups LvdsParamDbg(LVDS_DriveEn, LVDS_CompareEn, LVDS_FreqStart, LVDS_FreqStop, LVDS_FreqStep, LVDS_DebugFreqEn);
    
	HSIO_LVDSBUSCal LVDSEyeCal(&dcvData, pg, DataLogRaw, LvdsParamDbg);
	return DcvTask::convertStatus( LVDSEyeCal.runDcvTask() ) ;
}
