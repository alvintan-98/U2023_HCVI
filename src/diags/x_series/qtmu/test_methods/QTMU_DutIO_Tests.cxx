//******************************************************************************
//
//  Module : QTMU_DutIO_Tests.cxx
//  Purpose: Source file for QTMU_DutIO_Tests
//
//******************************************************************************

// Notes:
// 1) 
//
// History
//   07 May 07 Sean Frost     Modified from pin based to slot/chan based datalogging
//   31 Jan 07 Lew Mullen     Initiated
//******************************************************************************

#include "QTMU_DutIO_Tests.hxx"
#include "QTMU_DutIO_Tests.mid"

#include <IDrivers/Qtmu/QtmuBoard.h>
#include "qtmu_ck_externs.h"
#include "QtmuCk.h"
#include <IDrivers/Qtmu/QtmuIDriver.h>
#include "Pca9501.cpp"                 // For Chicklet.cpp
#include "Chicklet.cpp"                // For LbSupport.cpp
#include "LbSupport.cpp"               // For DcvLoadboardInterface
#include "UilbDutSiteChecker.h"        // For trumped_result
#include "QtmuDutIOTest.cpp"

#define RESET_PUSHED        (tr_sp->reset_flag != EVs_RUN_MODE)

StiSba *sba;

//------------------------------------------------------------------------------
tm_rslt QTMU_DutIO_Tests::Execute( void )
{
  int slot = TestSlot;

  trumped_result rslt = Qtmu_connect_ck(slot);

  return (rslt == Fail_result) ? FAIL : PASS;

} // QTMU_DutIO_Tests::Execute */


//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::MakeReady( EVt_MethodStages  )
{
} // QTMU_DutIO_Tests::MakeReady */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::StartUp( void )
{
} // QTMU_DutIO_Tests::StartUp */

//------------------------------------------------------------------------------
boolean QTMU_DutIO_Tests::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // QTMU_DutIO_Tests::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue QTMU_DutIO_Tests::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // QTMU_DutIO_Tests::RTParamCheck */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::Reset( void )
{
} // QTMU_DutIO_Tests::Reset */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::Release( void )
{
} // QTMU_DutIO_Tests::Release */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::Help( void )
{
} // QTMU_DutIO_Tests::Help */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::ProgramLoad( void )
{
} // QTMU_DutIO_Tests::ProgramLoad */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::ProgramUnLoad( void )
{
} // QTMU_DutIO_Tests::ProgramUnLoad */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::ProcessStart( void )
{
} // QTMU_DutIO_Tests::ProcessStart */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::ProcessEnd( void )
{
} // QTMU_DutIO_Tests::ProcessEnd */

//------------------------------------------------------------------------------
void QTMU_DutIO_Tests::ResetRecover( void )
{
} // QTMU_DutIO_Tests::ResetRecover */

//------------------------------------------------------------------------------
const char* QTMU_DutIO_Tests::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // QTMU_DutIO_Tests::CompileDate */


