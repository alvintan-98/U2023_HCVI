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
// Purpose: Source file for HsioX ADC Checker.
//
// History:
//          2009/05/01 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_Adc_diag.hxx"

#include <stdio.h>

static void
myDiag()
{
		printf("\nExperiment - this diag is enabled so execute\n") ;
}
void HsioXAdcCheck::setup()
{
}
void HsioXAdcCheck::cleanup()
{
}
DcvStatus HsioXAdcCheck::Test()
{
	bool status = true ; //pass 
	myDiag();
	status &= tester->DLog (20000, "HSIO ADC Gain Diag", 3.0, 0.0, 2.0, U_V,"Range 1", 10, 0 );
	if ( status == true ) return DcvPass ;
	else return DcvFail ;

}


