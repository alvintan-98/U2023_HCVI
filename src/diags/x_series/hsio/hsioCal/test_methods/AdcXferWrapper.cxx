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
// Module: AdcXferWrapper.cxx
//
// Purpose: Source file for AdcXferWrapper
//
// History:
//          2009/04/30 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "AdcXferWrapper.hxx"
#include "AdcXferWrapper.mid"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterface::
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_cal.hxx"
#include "HSIO_Adc_cal.hxx"
#include "AdcTransferCal.hxx"

//------------------------------------------------------------------------------
tm_rslt AdcXferWrapper::Execute( void )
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
} // AdcXferWrapper::Execute */

//------------------------------------------------------------------------------
void AdcXferWrapper::MakeReady( EVt_MethodStages  )
{
} // AdcXferWrapper::MakeReady */

//------------------------------------------------------------------------------
void AdcXferWrapper::StartUp( void )
{
} // AdcXferWrapper::StartUp */

//------------------------------------------------------------------------------
boolean AdcXferWrapper::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // AdcXferWrapper::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue AdcXferWrapper::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // AdcXferWrapper::RTParamCheck */

//------------------------------------------------------------------------------
void AdcXferWrapper::Reset( void )
{
} // AdcXferWrapper::Reset */

//------------------------------------------------------------------------------
void AdcXferWrapper::Release( void )
{
} // AdcXferWrapper::Release */

//------------------------------------------------------------------------------
void AdcXferWrapper::Help( void )
{
} // AdcXferWrapper::Help */

//------------------------------------------------------------------------------
void AdcXferWrapper::ProgramLoad( void )
{
} // AdcXferWrapper::ProgramLoad */

//------------------------------------------------------------------------------
void AdcXferWrapper::ProgramUnLoad( void )
{
} // AdcXferWrapper::ProgramUnLoad */

//------------------------------------------------------------------------------
void AdcXferWrapper::ProcessStart( void )
{
} // AdcXferWrapper::ProcessStart */

//------------------------------------------------------------------------------
void AdcXferWrapper::ProcessEnd( void )
{
} // AdcXferWrapper::ProcessEnd */

//------------------------------------------------------------------------------
void AdcXferWrapper::ResetRecover( void )
{
} // AdcXferWrapper::ResetRecover */

//------------------------------------------------------------------------------
const char* AdcXferWrapper::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // AdcXferWrapper::CompileDate */

