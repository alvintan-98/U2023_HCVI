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
// Module: HSIO_Adc_cal.cxx
//
// Purpose: Source file for HsioX ADC Cal
//
// History:
//          2009/05/01 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>

#include "HSIO_Adc_cal.hxx"

static void
myCal()
{
		printf("\nExperiment - this cal is enabled so execute\n") ;
}
DcvStatus HsioXAdcCal::Test()
{
	bool status = true ; //pass
	myCal();
	switch ( dcvType ) {
		default:
		case DcvCalibrationType :
			status &= tester->DLog (5000, "HSIO ADC Gain Cal", 3.0, 0.0, 2.0, U_V,"Range 1", 16, 0 );
		break;
		case DcvVerifyType :
			status &= tester->DLog (10000, "HSIO ADC Gain Verify", 1.0, 0.0, 2.0, U_V,"Range 1", 16, 0 );
		break;
	}
	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}
void HsioXAdcCal::setup()
{
}
void HsioXAdcCal::cleanup()
{
}


