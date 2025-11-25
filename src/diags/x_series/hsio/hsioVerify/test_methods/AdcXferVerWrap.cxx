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
// Module: AdcXferVerWrap.cxx
//
// Purpose: Source file for AdcXferVerWrap
//
// History:
//          2009/04/30 Ovi C.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "AdcXferVerWrap.hxx"
#include "AdcXferVerWrap.mid"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterface::
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_vrf.hxx"
#include "HSIO_Adc_verify.hxx"
#include "AdcTransferVerify.hxx"

static void
load_data_from_controller ( from_dcv_controller* data, DcvRoutineTypes type, string title, DiagRegistry* reg)
{
	data->title = title ;
	data->registry = reg ;
	data->type = type ;
}
//------------------------------------------------------------------------------
tm_rslt AdcXferVerWrap::Execute( void )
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

    switch (SelectedTask)
    {
     case OviSample :
         {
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
             HsioXAdcVerify adcVerify (&dcvData);
             return DcvTask::convertStatus( adcVerify.runDcvTask() ) ;
         }
    case OviPinIter:
        {
            //example to using a channel iterator
            EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); //this pin group has yet to be defined...OC 5/28/09
            dcvData.PinG = & pg ;
            dcvData.title="hsiox_vrf:ADC Gain";
            HsioXAdcPinGroupVerify adcVerifyPinG(&dcvData );
            return DcvTask::convertStatus ( adcVerifyPinG.runDcvTask() ) ;
        }
    case AdcXfer   :
        try
        {
            AdcTransferBase::TaskSetup setup (HsioPinGroup, localHsioRegistry_vrf, DcvVerifyType);
            AdcTransferVerify task(setup);
            return DcvTask::convertStatus(task.runDcvTask());

        } catch (std::exception &e )
        {
            std::cout << e.what() << std::endl;
            return NO_TEST;
        }
    }
} // AdcXferVerWrap::Execute */

//------------------------------------------------------------------------------
void AdcXferVerWrap::MakeReady( EVt_MethodStages  )
{
} // AdcXferVerWrap::MakeReady */

//------------------------------------------------------------------------------
void AdcXferVerWrap::StartUp( void )
{
} // AdcXferVerWrap::StartUp */

//------------------------------------------------------------------------------
boolean AdcXferVerWrap::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // AdcXferVerWrap::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue AdcXferVerWrap::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // AdcXferVerWrap::RTParamCheck */

//------------------------------------------------------------------------------
void AdcXferVerWrap::Reset( void )
{
} // AdcXferVerWrap::Reset */

//------------------------------------------------------------------------------
void AdcXferVerWrap::Release( void )
{
} // AdcXferVerWrap::Release */

//------------------------------------------------------------------------------
void AdcXferVerWrap::Help( void )
{
} // AdcXferVerWrap::Help */

//------------------------------------------------------------------------------
void AdcXferVerWrap::ProgramLoad( void )
{
} // AdcXferVerWrap::ProgramLoad */

//------------------------------------------------------------------------------
void AdcXferVerWrap::ProgramUnLoad( void )
{
} // AdcXferVerWrap::ProgramUnLoad */

//------------------------------------------------------------------------------
void AdcXferVerWrap::ProcessStart( void )
{
} // AdcXferVerWrap::ProcessStart */

//------------------------------------------------------------------------------
void AdcXferVerWrap::ProcessEnd( void )
{
} // AdcXferVerWrap::ProcessEnd */

//------------------------------------------------------------------------------
void AdcXferVerWrap::ResetRecover( void )
{
} // AdcXferVerWrap::ResetRecover */

//------------------------------------------------------------------------------
const char* AdcXferVerWrap::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // AdcXferVerWrap::CompileDate */

