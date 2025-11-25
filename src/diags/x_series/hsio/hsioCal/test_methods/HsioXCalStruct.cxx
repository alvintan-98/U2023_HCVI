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
// Module: HsioXCalStruct.cxx
//
// Purpose: Source file for HsioXCalStruct
//
// History:
//          2009/04/30 Ovi  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "HsioXCalStruct.hxx"
#include "HsioXCalStruct.mid"

// #include "Pca9501.cpp"          // Needed by Chicklet.cpp
// #include "Chicklet.cpp"         // Needed by LbSupport.cpp
// #include "LbSupport.cpp"        // For DcvLoadboardInterface::
// #include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "hsioRegistry_cal.hxx"
#include "HSIO_Adc_cal.hxx"
#include "AdcTransferCal.hxx"
// 
#include "HsioDCVcalData.hxx"
#include "TestHsioXMLStructures.hxx" 
#include "PpmuClampCal.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioXCalStruct::Execute( void )
{
    try
    {
        switch (SelectOperation)
        {
        case SetDefaults: 
            HsioDCVcalData::loadFile(HsioPinGroup);
            return PASS ;
        case SaveData   : 
            return HsioDCVcalData::saveFile(HsioPinGroup);
        case TestSave:
            TryStoreXML (HsioPinGroup); 
            return PASS ;
        case TestReadBack:
            TryDumpXML  (HsioPinGroup);
            return PASS ;
        case WriteHardware:
            TryWrHardware (HsioPinGroup);
            return PASS;
        case CalcIClamps :
            EstimateIClamps (HsioPinGroup);
            return PASS;
        }
    }
    catch (std::exception &err)
    {
        std::cout << err.what() << std::endl;
        return FAIL;
    }
} // HsioXCalStruct::Execute */

//------------------------------------------------------------------------------
void HsioXCalStruct::MakeReady( EVt_MethodStages  )
{
} // HsioXCalStruct::MakeReady */

//------------------------------------------------------------------------------
void HsioXCalStruct::StartUp( void )
{
} // HsioXCalStruct::StartUp */

//------------------------------------------------------------------------------
boolean HsioXCalStruct::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioXCalStruct::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioXCalStruct::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioXCalStruct::RTParamCheck */

//------------------------------------------------------------------------------
void HsioXCalStruct::Reset( void )
{
} // HsioXCalStruct::Reset */

//------------------------------------------------------------------------------
void HsioXCalStruct::Release( void )
{
} // HsioXCalStruct::Release */

//------------------------------------------------------------------------------
void HsioXCalStruct::Help( void )
{
} // HsioXCalStruct::Help */

//------------------------------------------------------------------------------
void HsioXCalStruct::ProgramLoad( void )
{
} // HsioXCalStruct::ProgramLoad */

//------------------------------------------------------------------------------
void HsioXCalStruct::ProgramUnLoad( void )
{
} // HsioXCalStruct::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioXCalStruct::ProcessStart( void )
{
} // HsioXCalStruct::ProcessStart */

//------------------------------------------------------------------------------
void HsioXCalStruct::ProcessEnd( void )
{
} // HsioXCalStruct::ProcessEnd */

//------------------------------------------------------------------------------
void HsioXCalStruct::ResetRecover( void )
{
} // HsioXCalStruct::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioXCalStruct::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioXCalStruct::CompileDate */

