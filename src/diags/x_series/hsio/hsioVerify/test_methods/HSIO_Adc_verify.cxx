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
// Module: HSIO_Adc_verify.cxx
//
// Purpose: Source file for HsioX ADC Verify
//
// History:
//          2009/05/15 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_Adc_verify.hxx"

#include "diagCriteria.hxx"

#include <stdio.h>

static const char* bp_messages[] = {
	"Set Special BreakPoint TestTool Parameter to 1 to stop here, scope TP3, HSIO schematic pg 3",
	"Message 2",
	"Message 3",
	"Message 4",
	"Message 5",
	"Message 6"
};
// static int from_optool = -2 ; //-1 all, >-1 noting, 0 display messge, match to argument by diag
static void
cVerify()
{
}
DcvStatus HsioXAdcVerify::Test()
{
	char tmp[80];
	bool status = true ; // pass
	cVerify();
	//datalog doubles
	status &= tester->DLog (10000, testTitle.c_str(), 3.0, 0.0, 2.0, U_V,"Range 1", 0, 0 );
	//datalog ints
	status &= tester->DLog (15000, testTitle.c_str(), 3, 0, 2, U_V,"Range 1", 0, 0 );

	for ( int i = 0 ; i < 10 ; i++ ){
		sprintf(tmp,"%s %d", testTitle.c_str(), i+1 );
	    status &= tester->DLog (10000+i+1, tmp, 0.5*i, 0.0, 2.0, U_V,"Range 1", 0, 0 );
		//see /vobs/src/diags/reporting/diagCriteria.cxx for details of use.
		DiagCriteria::bp_special(special_break_point, i+1, bp_messages[i%(sizeof(bp_messages)/sizeof(char*))]);
	}
	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

void HsioXAdcVerify::setup()
{
}
void HsioXAdcVerify::cleanup()
{
}

void HsioXAdcPinGroupVerify::setup(	EV_Pgid* pg)			//setup common to all pin group
{
}
void HsioXAdcPinGroupVerify::iterSetup(EV_Pgid chan)		//sets up the chan current iter.
{
}
void HsioXAdcPinGroupVerify::iterCleanup(EV_Pgid chan)		//cleans up state resulting from current iteration
{
}
DcvStatus HsioXAdcPinGroupVerify::iterTest(EV_Pgid chan)	//tests the current channel, SMC+ will iterate on this only
{
	bool status = true ; 	// pass
	if (chan.IsGroup() ) return DcvFail ;
	status &= tester->DLog (16000+chan.GetTCNum(), "HSIO ADC Gain Verify", 3.0, 0.0, 2.0, U_V,"Range 1", 0, 0 );
	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

