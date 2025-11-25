////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HsioXCal.cxx
//
// Purpose: Source file for HsioXCal
//
// History:
//          2009/04/30 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "HsioXCal.hxx"
#include "HsioXCal.mid"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterface::
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_cal.hxx"
#include "HSIO_Adc_cal.hxx"
#include "AdcTransferCal.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioXCal::Execute( void )
{
    switch (SelectedTest)
    {
    case OviSample   :
        {
            from_dcv_controller dcvData;
            dcvData.type=DcvCalibrationType; dcvData.title= "hsiox_cal:ADC Gain"; dcvData.registry = localHsioRegistry_cal ;
            dcvData.special_breakPoint = HsioSpecialBreakPoint ;
            HsioXAdcCal adcCal(& dcvData );
            return DcvTask::convertStatus( adcCal.runDcvTask() ) ;
        }
    case AdcTransfer :
        {
            AdcTransferBase::TaskSetup setup(HsioPinGroup, localHsioRegistry_cal);
            AdcTransferCal task (setup);

            return DcvTask::convertStatus(task.runDcvTask());
        }
    }
} // HsioXCal::Execute */

//------------------------------------------------------------------------------
void HsioXCal::MakeReady( EVt_MethodStages  )
{
} // HsioXCal::MakeReady */

//------------------------------------------------------------------------------
void HsioXCal::StartUp( void )
{
} // HsioXCal::StartUp */

//------------------------------------------------------------------------------
boolean HsioXCal::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioXCal::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioXCal::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioXCal::RTParamCheck */

//------------------------------------------------------------------------------
void HsioXCal::Reset( void )
{
} // HsioXCal::Reset */

//------------------------------------------------------------------------------
void HsioXCal::Release( void )
{
} // HsioXCal::Release */

//------------------------------------------------------------------------------
void HsioXCal::Help( void )
{
} // HsioXCal::Help */

//------------------------------------------------------------------------------
void HsioXCal::ProgramLoad( void )
{
} // HsioXCal::ProgramLoad */

//------------------------------------------------------------------------------
void HsioXCal::ProgramUnLoad( void )
{
} // HsioXCal::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioXCal::ProcessStart( void )
{
} // HsioXCal::ProcessStart */

//------------------------------------------------------------------------------
void HsioXCal::ProcessEnd( void )
{
} // HsioXCal::ProcessEnd */

//------------------------------------------------------------------------------
void HsioXCal::ResetRecover( void )
{
} // HsioXCal::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioXCal::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioXCal::CompileDate */

