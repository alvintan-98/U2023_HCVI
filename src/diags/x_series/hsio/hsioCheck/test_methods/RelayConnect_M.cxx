//******************************************************************************
//
//  Module : RelayConnect_M.cxx
//  Purpose: Source file for RelayConnect_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "RelayConnect_M.hxx"
#include "RelayConnect_M.mid"
 
#include "HSIO_RlyConnectTest.hxx"
//------------------------------------------------------------------------------
tm_rslt RelayConnect_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;

	/*********************************************************************/
	if ( HsioDutRlyChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Dut Relay"; 
		HSIO_RlyConnectTest RlyConnectDiag(&dcvData, pg, HSIO_RlyConnectTest::_HsioPPmuToDrvChkEnable_);	
		result = DcvTask::convertStatus( RlyConnectDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
		
	if ( failCount ) return FAIL ;
	return( PASS ); 
} // RelayConnect_M::Execute */

//------------------------------------------------------------------------------
void RelayConnect_M::MakeReady( EVt_MethodStages  )
{
	SetCalMethod();
} // RelayConnect_M::MakeReady */

//------------------------------------------------------------------------------
void RelayConnect_M::StartUp( void )
{
} // RelayConnect_M::StartUp */

//------------------------------------------------------------------------------
boolean RelayConnect_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RelayConnect_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RelayConnect_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RelayConnect_M::RTParamCheck */

//------------------------------------------------------------------------------
void RelayConnect_M::Reset( void )
{
} // RelayConnect_M::Reset */

//------------------------------------------------------------------------------
void RelayConnect_M::Release( void )
{
} // RelayConnect_M::Release */

//------------------------------------------------------------------------------
void RelayConnect_M::Help( void )
{
} // RelayConnect_M::Help */

//------------------------------------------------------------------------------
void RelayConnect_M::ProgramLoad( void )
{
} // RelayConnect_M::ProgramLoad */

//------------------------------------------------------------------------------
void RelayConnect_M::ProgramUnLoad( void )
{
} // RelayConnect_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void RelayConnect_M::ProcessStart( void )
{
} // RelayConnect_M::ProcessStart */

//------------------------------------------------------------------------------
void RelayConnect_M::ProcessEnd( void )
{
} // RelayConnect_M::ProcessEnd */

//------------------------------------------------------------------------------
void RelayConnect_M::ResetRecover( void )
{
} // RelayConnect_M::ResetRecover */

//------------------------------------------------------------------------------
const char* RelayConnect_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RelayConnect_M::CompileDate */

