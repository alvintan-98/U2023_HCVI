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
// Module: HsioXChar.cxx
//
// Purpose: Source file for HsioXChar
//
// History:
//          2009/04/30 Ovi C.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "HsioXChar.hxx"
#include "HsioXChar.mid"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterface::
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_char.hxx"
#include "HSIO_Adc_verify.hxx"

static void
load_data_from_controller ( from_dcv_controller* data, DcvRoutineTypes type, string title, DiagRegistry* reg)
{
	data->title = title ;
	data->registry = reg ;
	data->type = type ;
}
//------------------------------------------------------------------------------
tm_rslt HsioXChar::Execute( void )
{
	// Could be in the initialize flow ...
	// DcvLoadboardInterface::AskForLoadboard(LB_NONE); // Remove Loadboard

	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	iterList list;
	EV_Pgid pg ;
	from_dcv_controller dcvData ;

	dcvData.type = DcvVerifyType;
        dcvData.title = "hsiox_vrf:ADC Gain";
        dcvData.registry = localHsioRegistry_vrf;
	dcvData.special_breakPoint = HsioSpecialBreakPoint ; //from_tool argument to bp_special

	if ( HsioXAdcVerifyEn == TRUE ) {
		HsioXAdcVerify adcVerify (&dcvData);
		result = DcvTask::convertStatus( adcVerify.runDcvTask() ) ;
	}
	if ( result == FAIL ) failCount += 1 ;
	if ( result == NO_TEST ) noTestCount += 1 ;

//2009/08/14  -mpb
//I believe that this was just an example of how to use functions
//that are external to this TM.  The fact that it was a 'cal' function made
//it very confusion IMHO.
	//example to verify using cal code
	///dcvData.title= "hsiox_cal:ADC Gain"; //I don't think it should be Cal.it should be vrf
//	dcvData.title= "hsiox_vrf:ADC Gain"; 
//	if ( HsioXAdcCalEn == TRUE ) {
//		HsioXAdcCal adcCal(&dcvData);
//		result = DcvTask::convertStatus ( adcCal.runDcvTask() ) ;
//	}
//	if ( result == FAIL ) failCount += 1 ;
//	if ( result == NO_TEST ) noTestCount += 1 ;

	//example to using a channel iterator
	if ( HsioXAdcPinIterEn == TRUE ) {
		EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); //this pin group has yet to be defined...OC 5/28/09
		dcvData.PinG = & pg ;
		dcvData.title="hsiox_vrf:ADC Gain";
		HsioXAdcPinGroupVerify adcVerifyPinG(&dcvData );
		result = DcvTask::convertStatus ( adcVerifyPinG.runDcvTask() ) ;
	}
	if ( result == FAIL ) failCount += 1 ;
	if ( result == NO_TEST ) noTestCount += 1 ;

	if ( failCount ) return FAIL ;
	return( PASS );
} // HsioXChar::Execute */

//------------------------------------------------------------------------------
void HsioXChar::MakeReady( EVt_MethodStages  )
{
} // HsioXChar::MakeReady */

//------------------------------------------------------------------------------
void HsioXChar::StartUp( void )
{
} // HsioXChar::StartUp */

//------------------------------------------------------------------------------
boolean HsioXChar::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioXChar::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioXChar::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioXChar::RTParamCheck */

//------------------------------------------------------------------------------
void HsioXChar::Reset( void )
{
} // HsioXChar::Reset */

//------------------------------------------------------------------------------
void HsioXChar::Release( void )
{
} // HsioXChar::Release */

//------------------------------------------------------------------------------
void HsioXChar::Help( void )
{
} // HsioXChar::Help */

//------------------------------------------------------------------------------
void HsioXChar::ProgramLoad( void )
{
} // HsioXChar::ProgramLoad */

//------------------------------------------------------------------------------
void HsioXChar::ProgramUnLoad( void )
{
} // HsioXChar::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioXChar::ProcessStart( void )
{
} // HsioXChar::ProcessStart */

//------------------------------------------------------------------------------
void HsioXChar::ProcessEnd( void )
{
} // HsioXChar::ProcessEnd */

//------------------------------------------------------------------------------
void HsioXChar::ResetRecover( void )
{
} // HsioXChar::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioXChar::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioXChar::CompileDate */

