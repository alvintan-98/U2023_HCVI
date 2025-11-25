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
// Module: HsioXCheck.cxx
//
// Purpose: Source file for HsioXCheck
//
// History:
//          2009/04/30 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "HsioXCheck.hxx"
#include "HsioXCheck.mid"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterface::
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_ck.hxx"
#include "HSIO_Adc_diag.hxx"
#include "HSIO_PinLeakage.hxx"
#include "AdcTransferCheck.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioXCheck::Execute( void )
{
// 	tm_rslt result ;
// 	int failCount = 0 ;
// 	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType;  dcvData.registry= localHsioRegistry_ck ;
    switch (TaskSelected)
    {
    case OviSample :
        {
            //simple diag example
            dcvData.title="hsiox_ck:ADC Gain";
            HsioXAdcCheck adcDiag(&dcvData);
            return DcvTask::convertStatus( adcDiag.runDcvTask() ) ;
        }
    case OviIterSamp  :
        {
            // iteration example
            iterList Iters ; Iters.push_back(1); Iters.push_back(21); //stuff the vector
            dcvData.title="hsiox_ck:Pin Leakage"; dcvData.ilist = & Iters ;
            pinLeakageGross pinLeakage( &dcvData ) ;
            return DcvTask::convertStatus ( pinLeakage.runDcvTask() ) ;
        }
    case AdcTransfer  :
        {
            AdcTransferBase::TaskSetup setup (HsioChannels, localHsioRegistry_ck);
            AdcTransferCheck chk(setup);
            return DcvTask::convertStatus(chk.runDcvTask());
        }
    }
} // HsioXCheck::Execute */

//------------------------------------------------------------------------------
void HsioXCheck::MakeReady( EVt_MethodStages  )
{
} // HsioXCheck::MakeReady */

//------------------------------------------------------------------------------
void HsioXCheck::StartUp( void )
{
} // HsioXCheck::StartUp */

//------------------------------------------------------------------------------
boolean HsioXCheck::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioXCheck::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioXCheck::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioXCheck::RTParamCheck */

//------------------------------------------------------------------------------
void HsioXCheck::Reset( void )
{
} // HsioXCheck::Reset */

//------------------------------------------------------------------------------
void HsioXCheck::Release( void )
{
} // HsioXCheck::Release */

//------------------------------------------------------------------------------
void HsioXCheck::Help( void )
{
} // HsioXCheck::Help */

//------------------------------------------------------------------------------
void HsioXCheck::ProgramLoad( void )
{
} // HsioXCheck::ProgramLoad */

//------------------------------------------------------------------------------
void HsioXCheck::ProgramUnLoad( void )
{
} // HsioXCheck::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioXCheck::ProcessStart( void )
{
} // HsioXCheck::ProcessStart */

//------------------------------------------------------------------------------
void HsioXCheck::ProcessEnd( void )
{
} // HsioXCheck::ProcessEnd */

//------------------------------------------------------------------------------
void HsioXCheck::ResetRecover( void )
{
} // HsioXCheck::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioXCheck::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioXCheck::CompileDate */

