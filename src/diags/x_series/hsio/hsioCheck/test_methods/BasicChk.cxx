//******************************************************************************
//
//  Module : BasicChk.cxx
//  Purpose: Source file for BasicChk
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "BasicChk.hxx"
#include "BasicChk.mid"
#include "HSIO_RegisterTest.hxx"

#include "LbSupport.h"

//------------------------------------------------------------------------------
tm_rslt BasicChk::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); 
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;

	/********************************************************************/
	if ( HsioRegChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Register"; 
 		HSIO_RegisterTest regDiag(&dcvData, HsioPinGroup);
 		result = DcvTask::convertStatus( regDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	/********************************************************************/
	static const char message[] = "Please remove load board and restart flow" ;
	if ( HsioLbChkEnable == TRUE ) {
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			return FAIL; // no loadBoard
		DcvLoadboardInterface::Initialize();
		LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
		if (lbType == LB_NONE)
			return FAIL; //No loadBoard detected.

		tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (message));
		return PASS; //There is a loadBoard.
	}
	/********************************************************************/

	if ( failCount ) return FAIL ;
	return( PASS ); 
} // BasicChk::Execute */

//------------------------------------------------------------------------------
void BasicChk::MakeReady( EVt_MethodStages  )
{
} // BasicChk::MakeReady */

//------------------------------------------------------------------------------
void BasicChk::StartUp( void )
{
} // BasicChk::StartUp */

//------------------------------------------------------------------------------
boolean BasicChk::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // BasicChk::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue BasicChk::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // BasicChk::RTParamCheck */

//------------------------------------------------------------------------------
void BasicChk::Reset( void )
{
} // BasicChk::Reset */

//------------------------------------------------------------------------------
void BasicChk::Release( void )
{
} // BasicChk::Release */

//------------------------------------------------------------------------------
void BasicChk::Help( void )
{
} // BasicChk::Help */

//------------------------------------------------------------------------------
void BasicChk::ProgramLoad( void )
{
} // BasicChk::ProgramLoad */

//------------------------------------------------------------------------------
void BasicChk::ProgramUnLoad( void )
{
} // BasicChk::ProgramUnLoad */

//------------------------------------------------------------------------------
void BasicChk::ProcessStart( void )
{
} // BasicChk::ProcessStart */

//------------------------------------------------------------------------------
void BasicChk::ProcessEnd( void )
{
} // BasicChk::ProcessEnd */

//------------------------------------------------------------------------------
void BasicChk::ResetRecover( void )
{
} // BasicChk::ResetRecover */

//------------------------------------------------------------------------------
const char* BasicChk::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // BasicChk::CompileDate */

