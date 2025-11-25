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
// Module: AdcXferCalWrap2.cxx
//
// Purpose: Source file for AdcXferCalWrap2
//
// History:
//          2009/04/30 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "AdcXferCalWrap2.hxx"
#include "AdcXferCalWrap2.mid"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterface::
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_cal.hxx"
#include "HSIO_Adc_cal.hxx"
#include "AdcTransferCal.hxx"

//------------------------------------------------------------------------------
tm_rslt AdcXferCalWrap2::Execute( void )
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
            AdcTransferBase::TaskSetup setup(HsioPinGroup, localHsioRegistry_cal, DcvCalibrationType);
            AdcTransferCal task (setup);
            
            return DcvTask::convertStatus(task.runDcvTask());
        }
    }
} // AdcXferCalWrap2::Execute */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::MakeReady( EVt_MethodStages  )
{
} // AdcXferCalWrap2::MakeReady */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::StartUp( void )
{
} // AdcXferCalWrap2::StartUp */

//------------------------------------------------------------------------------
boolean AdcXferCalWrap2::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // AdcXferCalWrap2::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue AdcXferCalWrap2::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // AdcXferCalWrap2::RTParamCheck */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::Reset( void )
{
} // AdcXferCalWrap2::Reset */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::Release( void )
{
} // AdcXferCalWrap2::Release */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::Help( void )
{
} // AdcXferCalWrap2::Help */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::ProgramLoad( void )
{
} // AdcXferCalWrap2::ProgramLoad */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::ProgramUnLoad( void )
{
} // AdcXferCalWrap2::ProgramUnLoad */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::ProcessStart( void )
{
} // AdcXferCalWrap2::ProcessStart */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::ProcessEnd( void )
{
} // AdcXferCalWrap2::ProcessEnd */

//------------------------------------------------------------------------------
void AdcXferCalWrap2::ResetRecover( void )
{
} // AdcXferCalWrap2::ResetRecover */

//------------------------------------------------------------------------------
const char* AdcXferCalWrap2::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // AdcXferCalWrap2::CompileDate */

