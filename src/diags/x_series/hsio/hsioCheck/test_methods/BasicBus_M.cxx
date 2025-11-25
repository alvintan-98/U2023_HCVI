//******************************************************************************
//
//  Module : BasicBus_M.cxx
//  Purpose: Source file for BasicBus_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "BasicBus_M.hxx"
#include "BasicBus_M.mid"
#include "HSIO_BasicBusTest.hxx"

//------------------------------------------------------------------------------
tm_rslt BasicBus_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins"));
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;



	/****************************************************************************************************/
	/****************************************************************************************************/
	// Skip the tests if it is on the HW, Remove this section when the codes are integrated on the HW.
	/****************************************************************************************************/		
	/****************************************************************************************************/
	//	if (EVt_CONNECTED_TO_TESTER != FALSE){  // Skip the tests if it is on the HW, Remove this section when the codes are integrated.
	//		tester->DLogTestMessage(1, "\n *#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*");
	//	tester->DLogTestMessage(1, " The Basic Tests have not been integrated in the HSIO Instrument. Skipping the tests ");	
	// 		tester->DLogTestMessage(1, " *#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*");
	//		return FAIL ;
	//	}
	/****************************************************************************************************/
	/****************************************************************************************************/
	/****************************************************************************************************/









	/*********************************************************************/
		if ( HsioBoardIDChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:BoardId"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioBoardIDChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioPwrMonitorChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Power Monitor"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioPwrMonitorChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioTemperatureChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Temperature"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioTemperatureChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioEEpromChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Eeprom"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioEEpromChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioDataBusChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:DataBus"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioDataBusChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioBigDataBusChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:BigDataBus"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioBigDataBusChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioSSDRDABasicChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:SSDRDA Basic"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioSSDRDABasicChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if ( HsioDDSClockRiderChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:ClockRiderReg"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioDDSClockRiderChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if (  HsioBistChkEnable== TRUE ) {
		dcvData.title="hsiox_ck:Sdram Bist"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioBistChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	if (  HsioBurstChkEnable== TRUE ) {
		dcvData.title="hsiox_ck:Burst"; 
		HSIO_BasicBusTest BasicBusDiag(&dcvData, pg, DatalogRaw, HSIO_BasicBusTest::_HsioBurstChkEnable_);
		result = DcvTask::convertStatus( BasicBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( failCount ) return FAIL ;
	return( PASS ); 
} // BasicBus_M::Execute */

//------------------------------------------------------------------------------
void BasicBus_M::MakeReady( EVt_MethodStages  )
{
} // BasicBus_M::MakeReady */

//------------------------------------------------------------------------------
void BasicBus_M::StartUp( void )
{
} // BasicBus_M::StartUp */

//------------------------------------------------------------------------------
boolean BasicBus_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // BasicBus_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue BasicBus_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // BasicBus_M::RTParamCheck */

//------------------------------------------------------------------------------
void BasicBus_M::Reset( void )
{
} // BasicBus_M::Reset */

//------------------------------------------------------------------------------
void BasicBus_M::Release( void )
{
} // BasicBus_M::Release */

//------------------------------------------------------------------------------
void BasicBus_M::Help( void )
{
} // BasicBus_M::Help */

//------------------------------------------------------------------------------
void BasicBus_M::ProgramLoad( void )
{
} // BasicBus_M::ProgramLoad */

//------------------------------------------------------------------------------
void BasicBus_M::ProgramUnLoad( void )
{
} // BasicBus_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void BasicBus_M::ProcessStart( void )
{
} // BasicBus_M::ProcessStart */

//------------------------------------------------------------------------------
void BasicBus_M::ProcessEnd( void )
{
} // BasicBus_M::ProcessEnd */

//------------------------------------------------------------------------------
void BasicBus_M::ResetRecover( void )
{
} // BasicBus_M::ResetRecover */

//------------------------------------------------------------------------------
const char* BasicBus_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // BasicBus_M::CompileDate */

