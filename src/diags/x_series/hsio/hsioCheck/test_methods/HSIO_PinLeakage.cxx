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
// Module: HSIO_PinLeakage.cxx
//
// Purpose: Source file for HsioX PinLeakage Checker.
//
// History:
//          2009/05/01 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_PinLeakage.hxx"

#include <stdio.h>

DcvStatus pinLeakageGross::iterTest(int pin)
{
	bool status = true ; //pass 
	//force v=0 measure current for pin 'pin'
	status &= tester->DLog (20000, testTitle.c_str(), (pin==1)?3.0:1.0, 0.0, 2.0, U_uV,"Gross Leak", 16, pin );
	if ( status == true ) return DcvPass ;
	else return DcvFail ;

}

void pinLeakageGross::iterSetup(int pin)
{
}
void pinLeakageGross::iterCleanup(int pin)
{
}
void pinLeakageGross::setup()
{
}
void pinLeakageGross::cleanup()
{
}

