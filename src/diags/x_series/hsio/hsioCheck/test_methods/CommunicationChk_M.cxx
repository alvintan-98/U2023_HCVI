//******************************************************************************
//
//  Module : CommunicationChk_M.cxx
//  Purpose: Source file for CommunicationChk_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CommunicationChk_M.hxx"
#include "CommunicationChk_M.mid"
#include "HSIO_ClockModuleTest.hxx"
#include "HSIO_LapisToLodiTest.hxx"
#include "HSIO_LVDSBUSTest.hxx"
#include "HSIO_OOBTest.hxx"
#include "HSIO_TRIGTest.hxx"
#include "HSIO_JitterTest.hxx"
#include "hsioRegistry_ck.hxx"
//------------------------------------------------------------------------------
tm_rslt CommunicationChk_M::Execute( void )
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
	if ( HsioClockModuleChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:ClockModule"; 
		HSIO_ClockModuleTest clockDiag(&dcvData, pg, FreqStart, FreqStop, FreqStep,  DebugFreqEn, DataLogRaw);
		result = DcvTask::convertStatus( clockDiag.runDcvTask()) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

 
	/********************************************************************/
	if (HsioLVDSBusChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:LVDSBus";
		LvdsSetups LvdsParamDbg(LVDS_DriveEn, LVDS_CompareEn, FreqStart, FreqStop, FreqStep, DebugFreqEn);
		HSIO_LVDSBUSTest LVDSBusDiag(&dcvData, pg, DataLogRaw, LvdsParamDbg);
		result = DcvTask::convertStatus( LVDSBusDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	/********************************************************************/
	if ( HsioLapisToLodiChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:LapisToLodi";
		HSIO_LapisToLodiTest lapisToLodiDiag(&dcvData, pg);
		result = DcvTask::convertStatus( lapisToLodiDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	/********************************************************************/
	if ( HsioOOBChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:OOB"; 
		HSIO_OOBTest OOBDiag(&dcvData, pg);
		result = DcvTask::convertStatus( OOBDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	/********************************************************************/
	if ( HsioTRIGChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Trigger Launch"; 
		HSIO_TRIGTest TRIGDiag(&dcvData, pg);
		result = DcvTask::convertStatus( TRIGDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	/********************************************************************/
	if ( HsioJitterChkEnable == TRUE ) {
		dcvData.title="hsiox_ck:Jitter"; 
		HSIO_JitterTest JitterDiag(&dcvData, pg);
		result = DcvTask::convertStatus( JitterDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	/********************************************************************/
	if ( failCount ) return FAIL ;
	return( PASS ); 
} // CommunicationChk_M::Execute */

//------------------------------------------------------------------------------
void CommunicationChk_M::MakeReady( EVt_MethodStages  )
{
} // CommunicationChk_M::MakeReady */

//------------------------------------------------------------------------------
void CommunicationChk_M::StartUp( void )
{
} // CommunicationChk_M::StartUp */

//------------------------------------------------------------------------------
boolean CommunicationChk_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // CommunicationChk_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue CommunicationChk_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // CommunicationChk_M::RTParamCheck */

//------------------------------------------------------------------------------
void CommunicationChk_M::Reset( void )
{
} // CommunicationChk_M::Reset */

//------------------------------------------------------------------------------
void CommunicationChk_M::Release( void )
{
} // CommunicationChk_M::Release */

//------------------------------------------------------------------------------
void CommunicationChk_M::Help( void )
{
} // CommunicationChk_M::Help */

//------------------------------------------------------------------------------
void CommunicationChk_M::ProgramLoad( void )
{
} // CommunicationChk_M::ProgramLoad */

//------------------------------------------------------------------------------
void CommunicationChk_M::ProgramUnLoad( void )
{
} // CommunicationChk_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void CommunicationChk_M::ProcessStart( void )
{
} // CommunicationChk_M::ProcessStart */

//------------------------------------------------------------------------------
void CommunicationChk_M::ProcessEnd( void )
{
} // CommunicationChk_M::ProcessEnd */

//------------------------------------------------------------------------------
void CommunicationChk_M::ResetRecover( void )
{
} // CommunicationChk_M::ResetRecover */

//------------------------------------------------------------------------------
const char* CommunicationChk_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CommunicationChk_M::CompileDate */

