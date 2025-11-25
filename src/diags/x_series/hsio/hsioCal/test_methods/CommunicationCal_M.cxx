//******************************************************************************
//
//  Module : CommunicationCal_M.cxx
//  Purpose: Source file for CommunicationCal_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CommunicationCal_M.hxx"
#include "CommunicationCal_M.mid"
#include "HSIO_LVDSBUSTest.hxx"
#include "HSIO_LVDSBUSCal.hxx"
#include "hsioRegistry_cal.hxx"
#include "LbSupport.h"

//------------------------------------------------------------------------------
tm_rslt CommunicationCal_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_cal ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins"));
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;
 
	/********************************************************************/
	if (HsioLVDSEyeCalEnable == TRUE ) {
		dcvData.title="hsiox_cal:LVDSEye Cal";
		LvdsSetups LvdsParamDbg(LVDS_DriveEn, LVDS_CompareEn, LVDS_FreqStart, LVDS_FreqStop, LVDS_FreqStep, LVDS_DebugFreqEn);
		HSIO_LVDSBUSCal LVDSEyeCal(&dcvData, pg, DataLogRaw, LvdsParamDbg);
		result = DcvTask::convertStatus( LVDSEyeCal.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	static const char message[] = "Please remove load board and restart flow" ;
	if ( LoadBoardFound == TRUE ) {
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			return FAIL; // no loadBoard
		DcvLoadboardInterface::Initialize();
		LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
		if (lbType == LB_NONE)
			return FAIL; //No loadBoard detected.

		tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (message));
	}

	/********************************************************************/
	if ( failCount ) return FAIL ;
	return( PASS ); 
} // CommunicationCal_M::Execute */

//------------------------------------------------------------------------------
void CommunicationCal_M::MakeReady( EVt_MethodStages  )
{
} // CommunicationCal_M::MakeReady */

//------------------------------------------------------------------------------
void CommunicationCal_M::StartUp( void )
{
} // CommunicationCal_M::StartUp */

//------------------------------------------------------------------------------
boolean CommunicationCal_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // CommunicationCal_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue CommunicationCal_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // CommunicationCal_M::RTParamCheck */

//------------------------------------------------------------------------------
void CommunicationCal_M::Reset( void )
{
} // CommunicationCal_M::Reset */

//------------------------------------------------------------------------------
void CommunicationCal_M::Release( void )
{
} // CommunicationCal_M::Release */

//------------------------------------------------------------------------------
void CommunicationCal_M::Help( void )
{
} // CommunicationCal_M::Help */

//------------------------------------------------------------------------------
void CommunicationCal_M::ProgramLoad( void )
{
} // CommunicationCal_M::ProgramLoad */

//------------------------------------------------------------------------------
void CommunicationCal_M::ProgramUnLoad( void )
{
} // CommunicationCal_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void CommunicationCal_M::ProcessStart( void )
{
} // CommunicationCal_M::ProcessStart */

//------------------------------------------------------------------------------
void CommunicationCal_M::ProcessEnd( void )
{
} // CommunicationCal_M::ProcessEnd */

//------------------------------------------------------------------------------
void CommunicationCal_M::ResetRecover( void )
{
} // CommunicationCal_M::ResetRecover */

//------------------------------------------------------------------------------
const char* CommunicationCal_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CommunicationCal_M::CompileDate */

