//******************************************************************************
//
//  Module : Memory_M.cxx
//  Purpose: Source file for Memory_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "Memory_M.hxx"
#include "Memory_M.mid"
#include "HSIO_MemoryTest.hxx"

//------------------------------------------------------------------------------
tm_rslt Memory_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); 
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;

	/*********************************************************************/
	if ( HsioSJITTERDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem SJITTERDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SJITTERDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	if ( HsioSTXSLDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem STXSLDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, STXSLDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	
	if ( HsioSRXSLDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem SRXSLDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SRXSLDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if ( HsioSTXSPDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem STXSPDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, STXSPDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if ( HsioSRXSPDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem SRXSPDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SRXSPDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if (HsioSTXSODAChkEnable  == TRUE ) {
		dcvData.title="hsiox_ck:Mem STXSODA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, STXSODA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	
	if ( HsioSRXSODAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem SRXSODA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SRXSODA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if ( HsioSTXSADAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem STXSADA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, STXSADA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if (HsioSRXSADAChkEnable  == TRUE ) {
		dcvData.title="hsiox_ck:Mem SRXSADA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SRXSADA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	
	if ( HsioSTXDSRCDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem STXDSRCDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, STXDSRCDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	
	if ( HsioS10PN10PDAChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Mem S10PN10PDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, S10PN10PDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if (HsioS10P10PNDAChkEnable  == TRUE ) {
		dcvData.title="hsiox_ck:Mem S10P10PNDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, S10P10PNDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	

	if (HsioSRXBRDChkEnable  == TRUE ) {
		dcvData.title="hsiox_ck:Mem SRXBRD"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SRXBRD);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	
	if (HsioSTXBRDChkEnable  == TRUE ) {
		dcvData.title="hsiox_ck:Mem STXBRD"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, STXBRD);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	
	if (HsioSSDRDAChkEnable  == TRUE ) {
		dcvData.title="hsiox_ck:Mem SSDRDA"; 
		HSIO_MemoryTest memoryDiag(&dcvData, pg, SSDRDA);
		result = DcvTask::convertStatus( memoryDiag.runDcvTask() ) ;		
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}	


	if ( failCount ) return FAIL ;
	return( PASS ); 
} // Memory_M::Execute */

//------------------------------------------------------------------------------
void Memory_M::MakeReady( EVt_MethodStages  )
{
} // Memory_M::MakeReady */

//------------------------------------------------------------------------------
void Memory_M::StartUp( void )
{
} // Memory_M::StartUp */

//------------------------------------------------------------------------------
boolean Memory_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Memory_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Memory_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Memory_M::RTParamCheck */

//------------------------------------------------------------------------------
void Memory_M::Reset( void )
{
} // Memory_M::Reset */

//------------------------------------------------------------------------------
void Memory_M::Release( void )
{
} // Memory_M::Release */

//------------------------------------------------------------------------------
void Memory_M::Help( void )
{
} // Memory_M::Help */

//------------------------------------------------------------------------------
void Memory_M::ProgramLoad( void )
{
} // Memory_M::ProgramLoad */

//------------------------------------------------------------------------------
void Memory_M::ProgramUnLoad( void )
{
} // Memory_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void Memory_M::ProcessStart( void )
{
} // Memory_M::ProcessStart */

//------------------------------------------------------------------------------
void Memory_M::ProcessEnd( void )
{
} // Memory_M::ProcessEnd */

//------------------------------------------------------------------------------
void Memory_M::ResetRecover( void )
{
} // Memory_M::ResetRecover */

//------------------------------------------------------------------------------
const char* Memory_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Memory_M::CompileDate */

